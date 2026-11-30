#!/usr/bin/env python3
"""Verify complete instruction regions of the provisional expression checker.

Unlike match_probe.run, this diagnostic does NOT accept a function. It reports
only identical complete instructions at the same function-relative offsets,
excluding the two unresolved dispatch instructions. No inventory credit.
"""
import argparse
import hashlib
import json
from pathlib import Path
import re
import struct
import subprocess
import tempfile

import match_data
import verify_checker_tables as checker

m = checker.match
ROOT = checker.ROOT
SOURCE = checker.SOURCE
FUNCTION = checker.FUNCTION
ADDRESS = checker.ADDRESS
SIZE = checker.SIZE
# The two recovered data arrays and two still-unresolved switch tables occupy
# this original .rodata interval. A zero at an array start is not a string.
DATA_START = 0x08075eb4
DATA_END = 0x08075f50
DISPATCH_OFFSETS = {112, 136}
TYPE_NAMES = ROOT / "vuc/config/check_ast_lval_type_names_nov26.json"


def disassemble(path, start=None, end=None, symbol=None):
    command = ["objdump", "-d", "-Mintel", "--insn-width=16"]
    if symbol:
        command.append("--disassemble=" + symbol)
    else:
        command += ["--start-address=" + hex(start), "--stop-address=" + hex(end)]
    return subprocess.check_output([*command, str(path)], text=True)


def instruction_lengths(disassembly, start, size):
    return {int(a, 16) - start: len(b.split())
            for a, b in re.findall(r"^\s*([0-9a-f]+):\s+((?:[0-9a-f]{2} )+)",
                                   disassembly, re.M)
            if start <= int(a, 16) < start + size}


def literal_references(raw, info, disassembly):
    ro = next(s for s in info["sections"] if s["name"] == ".rodata")
    refs = {}
    for value in re.findall(r"\b0x([0-9a-f]+)", disassembly):
        address = int(value, 16)
        if DATA_START <= address < DATA_END:
            continue
        if ro["address"] <= address < ro["address"] + ro["size"]:
            off = ro["offset"] + address - ro["address"]
            end = raw.find(b"\0", off, ro["offset"] + ro["size"])
            if end >= 0:
                refs.setdefault(raw[off:end + 1], set()).add(address)
    return refs


def compare_instructions(original, candidate, original_lengths, candidate_lengths,
                         excluded):
    regions = []
    for off, length in sorted(original_lengths.items()):
        if (candidate_lengths.get(off) != length or
                original[off:off + length] != candidate[off:off + length] or
                any(off <= p < off + length for p in excluded)):
            continue
        if regions and regions[-1][1] == off:
            regions[-1][1] += length
        else:
            regions.append([off, off + length])
    return regions


def verify(raw, info, candidate_path, original_path, variant="baseline"):
    source, table_layout = checker.source_variant(variant)
    candidate = Path(candidate_path).read_bytes()
    tables = checker.verify(raw, info, candidate, variant)
    type_names = match_data.compare_named_data(candidate, json.loads(TYPE_NAMES.read_text()), raw, info)
    if not type_names["exact"]:
        raise ValueError("Type name pointer table differs")
    ref = checker.original_bytes(raw, info, ".text", ADDRESS, SIZE)
    ref_dis = disassemble(original_path, ADDRESS, ADDRESS + SIZE)
    refs = literal_references(raw, info, ref_dis)
    for record in json.loads(TYPE_NAMES.read_text())["relocations"].values():
        refs.setdefault(bytes.fromhex(record["literal_hex"]), set()).add(int(record["address"], 0))
    targets = {}
    for line in subprocess.check_output(["nm", "-n", str(original_path)], text=True).splitlines():
        fields = line.split()
        if len(fields) == 3 and re.fullmatch(r"[0-9a-f]+", fields[0]):
            targets[fields[2].split("@")[0]] = int(fields[0], 16)
    plt = subprocess.check_output(["objdump", "-d", "-j", ".plt", str(original_path)], text=True)
    targets.update({name: int(a, 16) for a, name in re.findall(r"([0-9a-f]+) <([^>]+)@plt>", plt)})
    sections, headers = m.elf_sections(candidate)
    symtab = sections[".symtab"][1]
    strings = m.section_bytes(candidate, headers[symtab[6]])
    symbols = [m.decomp.SYM.unpack_from(candidate, p)
               for p in range(symtab[4], symtab[4] + symtab[5], symtab[9])]
    funcs = [s for s in symbols if m.decomp.cstr(strings, s[0]) == FUNCTION and s[3] & 15 == 2]
    if len(funcs) != 1:
        raise ValueError("expected one candidate checker")
    fn = funcs[0]
    code = bytearray(m.section_bytes(candidate, headers[fn[5]])[fn[1]:fn[1] + fn[2]])
    original_lengths = instruction_lengths(ref_dis, ADDRESS, SIZE)
    candidate_lengths = instruction_lengths(disassemble(candidate_path, symbol=FUNCTION), fn[1], fn[2])
    boundaries = {}
    for off, length in candidate_lengths.items():
        for p in range(off, off + length):
            boundaries[p] = off
    names = {index: name for name, (index, _) in sections.items()}
    excluded = []
    seen = set()
    for header in headers:
        if header[1] != 9 or header[7] != fn[5]:
            continue
        for offset, relocation in struct.iter_unpack("<II", m.section_bytes(candidate, header)):
            if not fn[1] <= offset < fn[1] + fn[2]:
                continue
            local = offset - fn[1]
            fields = set(range(local, local + 4))
            if (local + 4 > len(code) or fields & seen or local not in boundaries or
                    boundaries.get(local + 3) != boundaries[local]):
                raise ValueError("invalid or overlapping instruction relocation")
            seen.update(fields)
            symbol = symbols[relocation >> 8]
            kind = relocation & 255
            if kind not in (1, 2):
                raise ValueError("unsupported checker relocation")
            addend = struct.unpack_from("<i", code, local)[0]
            name = m.decomp.cstr(strings, symbol[0])
            if symbol[3] & 15 == 3:
                name = names[symbol[5]]
                if kind != 1:
                    raise ValueError("unexpected section relocation kind")
                if name == ".rodata":
                    if addend in DISPATCH_OFFSETS:
                        # Keep the original raw relocation field, never score
                        # this instruction or pretend the switch is verified.
                        excluded.append(local)
                        continue
                    mapping = {offset: address for address, offset, _ in table_layout.values()}
                    if addend not in mapping:
                        raise ValueError("unknown checker data reference")
                    value = mapping[addend]
                elif name == ".data":
                    if not 0 <= addend < type_names["size"]:
                        raise ValueError("unknown Type name table reference")
                    value = int(type_names["original_address"], 0) + addend
                elif name.startswith(".rodata"):
                    data = m.section_bytes(candidate, headers[symbol[5]])
                    if not 0 <= addend < len(data):
                        raise ValueError("literal reference outside candidate section")
                    end = data.index(b"\0", addend)
                    literal = data[addend:end + 1]
                    options = refs.get(literal, set())
                    if len(options) != 1:
                        raise ValueError("missing or ambiguous referenced literal: " + repr(literal))
                    address = next(iter(options))
                    value = match_data.verify_literal_relocation(candidate, headers, symbol, raw, info,
                        {"type": 3, "original_section": ".rodata", "address": hex(address),
                         "literal_hex": literal.hex()}, addend)
                else:
                    raise ValueError("unknown checker section reference " + name)
            else:
                if name not in targets:
                    raise ValueError("unknown original symbol " + name)
                value = targets[name] + addend
                if kind == 2:
                    value -= ADDRESS + local
            struct.pack_into("<I", code, local, value & 0xffffffff)
    if len(excluded) != 2:
        raise ValueError("expected exactly two excluded dispatch references")
    regions = compare_instructions(ref, code, original_lengths, candidate_lengths, excluded)
    return {
        "scope": "checker_instruction_regions_not_function_match",
        "original_sha256": m.decomp.CANONICAL_SHA256,
        "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
        "function": FUNCTION,
        "flags": list(checker.variant_flags(variant)),
        "original_extent": SIZE,
        "candidate_extent": len(code),
        "authenticated_instruction_relocations": len(seen) // 4 - len(excluded),
        "excluded_dispatch_relocations": excluded,
        "matched_instruction_bytes": sum(b - a for a, b in regions),
        "regions": regions,
        "verified_operator_data_bytes": tables["verified_bytes"],
        "verified_type_name_data_bytes": type_names["size"],
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    group = parser.add_mutually_exclusive_group(required=True)
    group.add_argument("--object", type=Path)
    group.add_argument("--compiler", type=Path)
    parser.add_argument("--out", type=Path)
    parser.add_argument("--variant", choices=("baseline", "class-owner", "array-flag-owner", "checked-merge-owner", "checked-merge-reference", "formatter-return", "type-set-kind", "type-result-reference", "type-check-reference", "shared-type-merge", "merge-return", "merge-return-loop-aligned"), default="baseline")
    args = parser.parse_args()
    raw, info = m.decomp.load()
    source, _ = checker.source_variant(args.variant)
    with tempfile.TemporaryDirectory() as directory:
        original = Path(directory) / "original"
        original.write_bytes(raw)
        obj = args.object
        if args.compiler:
            obj = Path(directory) / "checker.o"
            subprocess.run([str(args.compiler), *checker.variant_flags(args.variant), "-c", str(source),
                            "-o", str(obj)], check=True)
        record = verify(raw, info, obj, original, args.variant)
    result = json.dumps(record, indent=2) + "\n"
    if args.out:
        args.out.write_text(result)
    else:
        print(result, end="")


if __name__ == "__main__":
    main()
