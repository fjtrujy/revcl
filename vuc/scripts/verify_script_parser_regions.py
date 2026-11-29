#!/usr/bin/env python3
"""Authenticate provisional Bison parser instruction regions without accepting a function.

The complete switch table and original function extent remain mandatory for the
ordinary match_probe acceptance path. This independent diagnostic excludes the
dispatch instruction, resolves every other instruction relocation, and compares
only complete instructions at the same function-relative offsets.
"""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import struct
import subprocess
import tempfile

import match_data
import match_probe as m
import verify_script_grammar as grammar
from verify_checker_instruction_regions import (
    compare_instructions, disassemble, instruction_lengths,
)

ROOT = m.decomp.ROOT
PROBES = ROOT / "vuc/probes"
SOURCES = {
    "reduction-owner": ("ScriptGrammarReductionOwnerNov26.y",
                        "ScriptParserReductionNodesNov26.h"),
    "early-owner": ("ScriptGrammarEarlyReductionOwnerNov28.y",
                    "ScriptParserEarlyReductionNodesNov28.h"),
    "declaration-owner": ("ScriptGrammarDeclarationOwnerNov28.y",
                          "ScriptParserDeclarationOwnerNov28.h"),
    "typed-list-owner": ("ScriptGrammarTypedListOwnerNov28.y",
                         "ScriptParserTypedListOwnerNov28.h"),
    "statement-list-result": ("ScriptGrammarStatementListResultNov29.y",
                              "ScriptParserTypedListOwnerNov28.h"),
    "formal-list-result": ("ScriptGrammarFormalListResultNov29.y",
                           "ScriptParserTypedListOwnerNov28.h"),
}
FUNCTION = "_Z12script_parsev"
ADDRESS = 0x0805cd30
SIZE = 14922
DISPATCH = 0x080733e0
DISPATCH_ENTRIES = 90
FLAGS = ["-O2", "-frename-registers"]


def require(condition, message):
    if not condition:
        raise ValueError(message)


def original_range(raw, info, section, address, size):
    s = next(s for s in info["sections"] if s["name"] == section)
    off = address - s["address"]
    require(0 <= off <= off + size <= s["size"], "original range outside " + section)
    return raw[s["offset"] + off:s["offset"] + off + size]


def original_literal(raw, info, address):
    s = next(s for s in info["sections"] if s["name"] == ".rodata")
    off = address - s["address"]
    require(0 <= off < s["size"], "original string outside .rodata")
    start = s["offset"] + off
    end = raw.index(b"\0", start, s["offset"] + s["size"])
    return raw[start:end + 1]


def resolve_literal(candidate, headers, symbol, raw, info, address, addend):
    literal = original_literal(raw, info, address)
    return match_data.verify_literal_relocation(
        candidate, headers, symbol, raw, info,
        {"type": 3, "original_section": ".rodata", "address": hex(address),
         "literal_hex": literal.hex()}, addend)


def relocation_records(candidate, headers, section_index):
    records = {}
    for h in headers:
        if h[1] != 9 or h[7] != section_index:
            continue
        for offset, rel in struct.iter_unpack("<II", m.section_bytes(candidate, h)):
            require(offset not in records, "duplicate relocation offset")
            records[offset] = rel
    return records


def verify_tables(raw, info, candidate, sections, headers, symbols, named, fn):
    ro_index, ro_header = sections[".rodata"]
    data = m.section_bytes(candidate, ro_header)
    relocations = relocation_records(candidate, headers, ro_index)
    mapping = []
    numeric = 0
    expected_relocations = set(range(0, DISPATCH_ENTRIES * 4, 4))
    for name in grammar.TABLES:
        original, expected = grammar.original_symbol_bytes(raw, info, name)
        symbol = named[name]
        start, length = symbol[1:3]
        require(symbol[5] == ro_index and length == len(expected) and
                data[start:start + length] == expected, "numeric parser table differs: " + name)
        require(not any(start <= off < start + length for off in relocations),
                "unexpected numeric parser table relocation")
        mapping.append((start, start + length, original["address"]))
        numeric += length

    original, expected = grammar.original_symbol_bytes(raw, info, "yytname")
    symbol = named["yytname"]
    start, length = symbol[1:3]
    require(symbol[5] == ro_index and length == len(expected),
            "parser name pointer table extent differs")
    token_pointers = 0
    for j, (address,) in enumerate(struct.iter_unpack("<I", expected)):
        off = start + j * 4
        addend = struct.unpack_from("<I", data, off)[0]
        if not address:
            require(off not in relocations and addend == 0, "non-null token name terminator")
            continue
        rel = relocations[off]
        require(rel & 255 == 1, "token name is not an absolute relocation")
        target = symbols[rel >> 8]
        require(target[3] & 15 == 3, "token name does not reference a section")
        require(resolve_literal(candidate, headers, target, raw, info, address, addend) == address,
                "token name differs")
        expected_relocations.add(off)
        token_pointers += 1
    mapping.append((start, start + length, original["address"]))
    require(set(relocations) == expected_relocations, "unexpected parser table relocation")
    original_table = struct.unpack("<90I", original_range(
        raw, info, ".rodata", DISPATCH, DISPATCH_ENTRIES * 4))
    differences = []
    for j, (addend,) in enumerate(struct.iter_unpack("<I", data[:DISPATCH_ENTRIES * 4])):
        rel = relocations[4 * j]
        target = symbols[rel >> 8]
        destination = addend + target[1]
        require(rel & 255 == 1 and target[3] & 15 == 3 and
                target[5] == fn[5] and fn[1] <= destination < fn[1] + fn[2],
                "invalid parser dispatch target")
        differences.append(destination - fn[1] - (original_table[j] - ADDRESS))
    return mapping, numeric, token_pointers, differences


def verify(raw, info, candidate_path, original_path):
    match_data.original_symbol(raw, info, FUNCTION, hex(ADDRESS), SIZE, 2)
    require(hashlib.sha256(Path(original_path).read_bytes()).digest() ==
            hashlib.sha256(raw).digest(), "original disassembly input differs")
    candidate = Path(candidate_path).read_bytes()
    require(m.decomp.ELF_HEADER.unpack_from(candidate)[1] == 1, "candidate is not relocatable")
    sections, headers = m.elf_sections(candidate)
    symtab = sections[".symtab"][1]
    strings = m.section_bytes(candidate, headers[symtab[6]])
    symbols = [m.decomp.SYM.unpack_from(candidate, p)
               for p in range(symtab[4], symtab[4] + symtab[5], symtab[9])]
    names = [m.decomp.cstr(strings, s[0]) for s in symbols]
    named = {n: s for n, s in zip(names, symbols) if n}
    fn = named[FUNCTION]
    require(fn[3] & 15 == 2 and fn[2] > 0, "invalid parser function symbol")
    mapping, numeric, pointers, differences = verify_tables(
        raw, info, candidate, sections, headers, symbols, named, fn)

    reference = original_range(raw, info, ".text", ADDRESS, SIZE)
    reference_dis = disassemble(original_path, ADDRESS, ADDRESS + SIZE)
    original_lengths = instruction_lengths(reference_dis, ADDRESS, SIZE)
    original_data_ranges = [(DISPATCH, DISPATCH + DISPATCH_ENTRIES * 4)]
    for _, _, address in mapping:
        symbol = next(s for s in info["symbols"] if s["address"] == address and
                      s["name"] in {*grammar.TABLES, "yytname"})
        original_data_ranges.append((address, address + symbol["size"]))
    ro = next(s for s in info["sections"] if s["name"] == ".rodata")
    literal_refs = {}
    for value in re.findall(r"\b0x([0-9a-f]+)", reference_dis):
        address = int(value, 16)
        if (ro["address"] <= address < ro["address"] + ro["size"] and
                not any(a <= address < b for a, b in original_data_ranges)):
            literal_refs.setdefault(original_literal(raw, info, address), set()).add(address)
    targets = {}
    for line in subprocess.check_output(["nm", "-n", str(original_path)], text=True).splitlines():
        fields = line.split()
        if len(fields) == 3 and re.fullmatch(r"[0-9a-f]+", fields[0]):
            targets[fields[2].split("@")[0]] = int(fields[0], 16)
    plt = subprocess.check_output(["objdump", "-d", "-j", ".plt", str(original_path)], text=True)
    targets.update({name: int(a, 16)
                    for a, name in re.findall(r"([0-9a-f]+) <([^>]+)@plt>", plt)})

    code = bytearray(m.section_bytes(candidate, headers[fn[5]])[fn[1]:fn[1] + fn[2]])
    require(len(code) == fn[2], "parser symbol outside code section")
    lengths = instruction_lengths(disassemble(candidate_path, symbol=FUNCTION), fn[1], fn[2])
    boundaries = {p: off for off, length in lengths.items() for p in range(off, off + length)}
    section_names = {i: name for name, (i, _) in sections.items()}
    excluded = []
    seen = set()
    literal_count = named_count = 0
    for offset, relocation in relocation_records(candidate, headers, fn[5]).items():
        if not fn[1] <= offset < fn[1] + fn[2]:
            continue
        off = offset - fn[1]
        fields = set(range(off, off + 4))
        require(off + 4 <= len(code) and not fields & seen and off in boundaries and
                boundaries.get(off + 3) == boundaries[off], "invalid parser instruction relocation")
        seen.update(fields)
        symbol = symbols[relocation >> 8]
        kind = relocation & 255
        addend = struct.unpack_from("<i", code, off)[0]
        require(kind in (1, 2), "unsupported parser relocation")
        if symbol[3] & 15 == 3:
            name = section_names[symbol[5]]
            require(kind == 1, "unexpected section relocation type")
            addend += symbol[1]
            if name == ".rodata":
                if addend == 0:
                    excluded.append(off)
                    continue
                choices = [address + addend - a for a, b, address in mapping if a <= addend < b]
                require(len(choices) == 1, "unknown parser data reference")
                value = choices[0]
            elif name.startswith(".rodata.str"):
                data = m.section_bytes(candidate, headers[symbol[5]])
                require(0 <= addend < len(data), "parser string outside section")
                literal = data[addend:data.index(b"\0", addend) + 1]
                choices = literal_refs.get(literal, set())
                require(len(choices) == 1, "missing or ambiguous parser literal: " + repr(literal))
                value = resolve_literal(candidate, headers, symbol, raw, info,
                                        next(iter(choices)), addend - symbol[1])
                literal_count += 1
            else:
                raise ValueError("unknown parser section reference " + name)
        else:
            name = names[relocation >> 8]
            require(name in targets, "unknown original parser symbol " + name)
            value = targets[name] + addend
            if kind == 2:
                value -= ADDRESS + off
            named_count += 1
        struct.pack_into("<I", code, off, value & 0xffffffff)
    require(len(excluded) == 1, "expected exactly one unverified dispatch instruction")
    regions = compare_instructions(reference, code, original_lengths, lengths, excluded)
    return {
        "scope": "parser_instruction_regions_not_function_match",
        "original_sha256": m.decomp.CANONICAL_SHA256,
        "original_extent": SIZE,
        "candidate_extent": len(code),
        "verified_numeric_bytes": numeric,
        "verified_token_name_pointers": pointers,
        "authenticated_instruction_relocations": len(seen) // 4 - len(excluded),
        "authenticated_literal_relocations": literal_count,
        "named_relocations": named_count,
        "excluded_dispatch_relocations": excluded,
        "matching_dispatch_destinations": sum(d == 0 for d in differences),
        "dispatch_deltas": differences,
        "matched_instruction_bytes": sum(b - a for a, b in regions),
        "regions": regions,
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", required=True)
    parser.add_argument("--variant", choices=SOURCES, default="early-owner")
    parser.add_argument("--bison-root", type=Path,
                        default=Path.home()/".cache/vuc-toolchain/bison135/root")
    parser.add_argument("--out", type=Path)
    args = parser.parse_args()
    source, nodes = (PROBES / name for name in SOURCES[args.variant])
    bison = args.bison_root / "usr/bin/bison"
    version = subprocess.check_output([str(bison), "--version"], text=True).splitlines()[0]
    require(version == "bison (GNU Bison) 1.35", "expected Bison 1.35")
    env = dict(os.environ, BISON_SIMPLE=str(args.bison_root/"usr/share/bison/bison.simple"),
               BISON_HAIRY=str(args.bison_root/"usr/share/bison/bison.hairy"))
    raw, info = m.decomp.load()
    with tempfile.TemporaryDirectory() as td:
        d = Path(td)
        generated, obj, original = d/"script.cpp", d/"script.o", d/"original"
        original.write_bytes(raw)
        subprocess.run([str(bison), "-p", "script_", "-o", str(generated), str(source)],
                       env=env, check=True)
        grammar.verify(generated.read_text(), raw, info)
        subprocess.run([args.compiler, *FLAGS, "-I", str(PROBES),
                        "-c", str(generated), "-o", str(obj)], check=True)
        result = verify(raw, info, obj, original)
    result.update(variant=args.variant, flags=FLAGS, generator=version,
                  grammar_sha256=hashlib.sha256(source.read_bytes()).hexdigest(),
                  nodes_sha256=hashlib.sha256(nodes.read_bytes()).hexdigest())
    record = json.dumps(result, indent=2) + "\n"
    if args.out:
        args.out.write_text(record)
    else:
        print(record, end="")


if __name__ == "__main__":
    main()
