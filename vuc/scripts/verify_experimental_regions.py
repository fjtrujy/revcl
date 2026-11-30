#!/usr/bin/env python3
"""Verify size-independent experimental instruction regions.

Only complete instructions at the same original offsets count. Every
relocation is resolved against the original or its entire instruction is
excluded (the known unresolved statement dispatch). This verifier never
grants exact or strict partial acceptance.
"""
import argparse
import hashlib
import json
from pathlib import Path
import re
import struct
import subprocess
import sys
import tempfile

import match_data
import match_probe as m
from verify_checker_instruction_regions import (
    compare_instructions, disassemble, instruction_lengths,
)

ROOT = m.decomp.ROOT
TYPE_NAMES = ROOT / "vuc/config/check_ast_lval_type_names_nov26.json"
SCOPE = "experimental_instruction_regions"
INDEX = ROOT / "vuc/config/region_experimental_candidates.json"


def require(condition, message):
    if not condition:
        raise ValueError(message)


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def verify(raw, info, obj, original, config):
    name, address, size = config["function"], int(config["address"], 0), config["size"]
    statement = config["verifier"] == "statement"
    require(any((f["name"], f["address"], f["size"]) == (name, address, size)
                for f in info["functions"]), "unknown original function")
    if statement:
        require((name, address, size) == ("_Z5CheckP7ASTStmt", 0x8062470, 6119),
                "statement verifier identity differs")
    text = next(s for s in info["sections"] if s["name"] == ".text")
    ro = next(s for s in info["sections"] if s["name"] == ".rodata")
    start = text["offset"] + address - text["address"]
    reference = raw[start:start + size]
    ref_dis = disassemble(original, address, address + size)
    refs = {}
    for value in re.findall(r"\b0x([0-9a-f]+)", ref_dis):
        a = int(value, 16)
        if statement and 0x8075e8c <= a < 0x8075eb4:
            continue
        if ro["address"] <= a < ro["address"] + ro["size"]:
            off = ro["offset"] + a - ro["address"]
            end = raw.find(b"\0", off, ro["offset"] + ro["size"])
            if end >= 0:
                refs.setdefault(raw[off:end + 1], set()).add(a)
    targets = {}
    for line in subprocess.check_output(["nm", "-n", str(original)], text=True).splitlines():
        fields = line.split()
        if len(fields) == 3 and re.fullmatch(r"[0-9a-f]+", fields[0]):
            targets.setdefault(fields[2].split("@")[0], set()).add(int(fields[0], 16))
    plt = subprocess.check_output(["objdump", "-d", "-j", ".plt", str(original)], text=True)
    for a, n in re.findall(r"([0-9a-f]+) <([^>]+)@plt>", plt):
        targets[n] = {int(a, 16)}
    candidate = obj.read_bytes()
    sections, headers = m.elf_sections(candidate)
    symtab = sections[".symtab"][1]
    strings = m.section_bytes(candidate, headers[symtab[6]])
    symbols = [m.decomp.SYM.unpack_from(candidate, p)
               for p in range(symtab[4], symtab[4] + symtab[5], symtab[9])]
    funcs = [s for s in symbols if m.decomp.cstr(strings, s[0]) == name and s[3] & 15 == 2]
    require(len(funcs) == 1, "expected exactly one candidate function")
    fn = funcs[0]
    code = bytearray(m.section_bytes(candidate, headers[fn[5]])[fn[1]:fn[1] + fn[2]])
    require(len(code) == fn[2] and len(code) > 0, "invalid candidate extent")
    original_lengths = instruction_lengths(ref_dis, address, size)
    lengths = instruction_lengths(disassemble(obj, symbol=name), fn[1], fn[2])
    boundaries = {p: off for off, n in lengths.items() for p in range(off, off + n)}
    labels = {i: n for n, (i, _) in sections.items()}
    excluded, seen = [], set()
    if statement:
        cfg = json.loads(TYPE_NAMES.read_text())
        require(match_data.compare_named_data(candidate, cfg, raw, info)["exact"],
                "statement Type names differ")
        for r in cfg["relocations"].values():
            refs.setdefault(bytes.fromhex(r["literal_hex"]), set()).add(int(r["address"], 0))
    for h in headers:
        if h[1] != 9 or h[7] != fn[5]:
            continue
        for offset, relocation in struct.iter_unpack("<II", m.section_bytes(candidate, h)):
            if not fn[1] <= offset < fn[1] + fn[2]:
                continue
            off = offset - fn[1]
            fields = set(range(off, off + 4))
            require(off + 4 <= len(code) and not fields & seen and
                    off in boundaries and boundaries.get(off + 3) == boundaries[off],
                    "invalid instruction relocation")
            seen.update(fields)
            symbol = symbols[relocation >> 8]
            kind = relocation & 255
            require(kind in (1, 2), "unsupported instruction relocation")
            addend = struct.unpack_from("<i", code, off)[0]
            if symbol[3] & 15 == 3:
                label = labels[symbol[5]]
                require(kind == 1, "unsupported section-relative relocation")
                if statement and label == ".rodata" and addend == 0:
                    excluded.append(off)
                    continue
                if statement and label == ".data":
                    require(0 <= addend < 28, "unknown Type name table offset")
                    value = 0x8077b60 + addend
                elif label.startswith(".rodata.str1."):
                    data = m.section_bytes(candidate, headers[symbol[5]])
                    pos = addend + symbol[1]
                    require(0 <= pos < len(data), "literal outside section")
                    end = data.index(b"\0", pos)
                    literal = data[pos:end + 1]
                    choices = refs.get(literal, set())
                    require(len(choices) == 1, "unknown/ambiguous literal: " + repr(literal))
                    a = next(iter(choices))
                    value = match_data.verify_literal_relocation(
                        candidate, headers, symbol, raw, info,
                        {"type": 3, "original_section": ".rodata", "address": hex(a),
                         "literal_hex": literal.hex()}, addend)
                else:
                    raise ValueError("unverified section reference " + label)
            else:
                label = m.decomp.cstr(strings, symbol[0])
                choices = targets.get(label, set())
                require(len(choices) == 1, "unknown/ambiguous original symbol " + label)
                value = next(iter(choices)) + addend
                if kind == 2:
                    value -= address + off
            struct.pack_into("<I", code, off, value & 0xffffffff)
    require(len(excluded) == int(statement), "unexpected excluded dispatch count")
    regions = compare_instructions(reference, code, original_lengths, lengths, excluded)
    return dict(scope=SCOPE, original_sha256=m.decomp.CANONICAL_SHA256,
                original_extent=size, candidate_extent=len(code),
                authenticated_instruction_relocations=len(seen)//4-len(excluded),
                excluded_dispatch_relocations=excluded,
                matched_instruction_bytes=sum(b-a for a,b in regions), regions=regions)


def build(config, compiler):
    source = ROOT / config["source"]
    verifier = config["verifier"]
    require(verifier in ("generic", "statement", "checker", "parser"),
            "unknown experimental verifier")
    if verifier == "checker":
        import verify_checker_tables as checker
        expected, _ = checker.source_variant(config["variant"])
        require(source == expected and config["flags"] == list(checker.variant_flags(config["variant"])) and
                (config["function"], int(config["address"], 0), config["size"]) ==
                (checker.FUNCTION, checker.ADDRESS, checker.SIZE),
                "checker recipe differs")
    elif verifier == "parser":
        import verify_script_parser_regions as parser
        expected, nodes = (parser.PROBES / name for name in parser.SOURCES[config["variant"]])
        require(source == expected and config["flags"] == parser.FLAGS and
                (config["function"], int(config["address"], 0), config["size"]) ==
                (parser.FUNCTION, parser.ADDRESS, parser.SIZE) and
                str(nodes.relative_to(ROOT)) in config["dependencies"],
                "parser recipe differs")
    with tempfile.TemporaryDirectory() as td:
        d = Path(td)
        if config["verifier"] in ("checker", "parser"):
            script = ("verify_checker_instruction_regions.py" if config["verifier"] == "checker"
                      else "verify_script_parser_regions.py")
            record = d / "record.json"
            subprocess.run([sys.executable, str(ROOT / "vuc/scripts" / script),
                            "--compiler", str(compiler), "--variant", config["variant"],
                            "--out", str(record)], check=True)
            result = json.loads(record.read_text())
            require(result["flags"] == config["flags"], "specialized verifier flags differ")
            if verifier == "checker":
                require(result["source_sha256"] == sha(source), "checker source differs")
            else:
                require(result["grammar_sha256"] == sha(source) and
                        result["nodes_sha256"] == sha(nodes), "parser sources differ")
        else:
            raw, info = m.decomp.load()
            original, obj = d / "original", d / "candidate.o"
            original.write_bytes(raw)
            subprocess.run([str(compiler), *config["flags"], "-c", str(source),
                            "-o", str(obj)], check=True)
            result = verify(raw, info, obj, original, config)
    require(result["original_extent"] == config["size"], "original extent differs")
    result["scope"] = SCOPE
    result["function"] = config["function"]
    result["source_sha256"] = sha(source)
    result["flags"] = config["flags"]
    result["dependency_sha256"] = {p: sha(ROOT / p) for p in config.get("dependencies", [])}
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", required=True, type=Path)
    parser.add_argument("--manifest", type=Path, default=INDEX)
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--check", action="store_true",
                        help="require the pinned source-bound region record to reproduce exactly")
    args = parser.parse_args()
    args.out.mkdir(parents=True, exist_ok=True)
    for path in json.loads(args.manifest.read_text()):
        config = json.loads((ROOT / path).read_text())
        result = build(config, args.compiler)
        if args.check:
            require(result == config["verification"], "experimental checkpoint differs: " + path)
        (args.out / Path(path).name).write_text(json.dumps(result, indent=2) + "\n")
        print(config["function"], result["matched_instruction_bytes"],
              "/", config["size"], "candidate", result["candidate_extent"], flush=True)


if __name__ == "__main__":
    main()
