#!/usr/bin/env python3
"""Verify compiler-emitted operator tables of the unresolved AST expression checker.

This is independent read-only data evidence, not a function/dispatch match.
"""
import argparse
import hashlib
import json
from pathlib import Path
import struct
import subprocess
import tempfile

import match_data
import match_probe as match

ROOT = match.decomp.ROOT
SOURCE = ROOT / "vuc/probes/CheckASTExprCheckedValueNov26.cpp"
CLASS_OWNER_SOURCE = ROOT / "vuc/probes/CheckASTExprOperatorClassOwnerNov28.cpp"
ARRAY_FLAG_SOURCE = ROOT / "vuc/probes/CheckASTExprArrayFlagOwnerNov29.cpp"
CHECKED_MERGE_SOURCE = ROOT / "vuc/probes/CheckASTExprCheckedMergeOwnerNov29.cpp"
CHECKED_MERGE_REFERENCE_SOURCE = ROOT / "vuc/probes/CheckASTExprCheckedMergeReferenceNov29.cpp"
FORMATTER_RETURN_SOURCE = ROOT / "vuc/probes/CheckASTExprFormatterReturnNov29.cpp"
TYPE_SET_KIND_SOURCE = ROOT / "vuc/probes/CheckASTExprTypeSetKindNov29.cpp"
TYPE_RESULT_REFERENCE_SOURCE = ROOT / "vuc/probes/CheckASTExprTypeResultReferenceNov29.cpp"
TYPE_CHECK_REFERENCE_SOURCE = ROOT / "vuc/probes/CheckASTExprTypeCheckReferenceNov29.cpp"
SHARED_TYPE_MERGE_SOURCE = ROOT / "vuc/probes/CheckASTExprSharedTypeMergeNov29.cpp"
MERGE_RETURN_SOURCE = ROOT / "vuc/probes/CheckASTExprMergeReturnNov29.cpp"
FUNCTION = "_Z5CheckP7ASTExpr"
ADDRESS = 0x08063c60
SIZE = 19262
TABLE_SIZE = 56
FLAGS = ("-O2", "-frename-registers")
# Both original arrays are anonymous .rodata aggregates, referenced by mov
# instructions in the original checker. The candidate offsets are independent
# of the original linked addresses.
TABLES = {
    "operator_classes": (0x08075eec, 0, (0x080641d6,)),
    "operator_names": (0x08075eb4, 56, (0x0806425a, 0x08064f8b,
                                         0x080653ab, 0x08065a54)),
}

# Explicit second source owner with the original relative table ordering.
CLASS_OWNER_TABLES = {
    name: (address, TABLE_SIZE - offset, refs)
    for name, (address, offset, refs) in TABLES.items()
}


def variant_flags(variant):
    if variant == "merge-return-loop-aligned":
        return FLAGS + ("-falign-loops=8",)
    return FLAGS


def source_variant(variant):
    if variant == "baseline":
        return SOURCE, TABLES
    if variant == "class-owner":
        return CLASS_OWNER_SOURCE, CLASS_OWNER_TABLES
    if variant == "array-flag-owner":
        return ARRAY_FLAG_SOURCE, CLASS_OWNER_TABLES
    if variant == "checked-merge-owner":
        return CHECKED_MERGE_SOURCE, CLASS_OWNER_TABLES
    if variant == "checked-merge-reference":
        return CHECKED_MERGE_REFERENCE_SOURCE, CLASS_OWNER_TABLES
    if variant == "formatter-return":
        return FORMATTER_RETURN_SOURCE, CLASS_OWNER_TABLES
    if variant == "type-set-kind":
        return TYPE_SET_KIND_SOURCE, CLASS_OWNER_TABLES
    if variant == "type-result-reference":
        return TYPE_RESULT_REFERENCE_SOURCE, CLASS_OWNER_TABLES
    if variant == "type-check-reference":
        return TYPE_CHECK_REFERENCE_SOURCE, CLASS_OWNER_TABLES
    if variant == "shared-type-merge":
        return SHARED_TYPE_MERGE_SOURCE, CLASS_OWNER_TABLES
    if variant in ("merge-return", "merge-return-loop-aligned"):
        return MERGE_RETURN_SOURCE, CLASS_OWNER_TABLES
    raise ValueError("unknown checker source variant")


def original_bytes(raw, info, section, address, size):
    sec = next(s for s in info["sections"] if s["name"] == section)
    off = address - sec["address"]
    if off < 0 or off + size > sec["size"]:
        raise ValueError("original range outside " + section)
    return raw[sec["offset"] + off:sec["offset"] + off + size]


def verify(raw, info, candidate, variant="baseline"):
    source, tables = source_variant(variant)
    match_data.original_symbol(raw, info, FUNCTION, hex(ADDRESS), SIZE, 2)
    sections, headers = match.elf_sections(candidate)
    if match.decomp.ELF_HEADER.unpack_from(candidate)[1] != 1:
        raise ValueError("candidate must be a relocatable ELF32 object")
    ro_index, ro_header = sections[".rodata"]
    ro = match.section_bytes(candidate, ro_header)
    symtab = sections[".symtab"][1]
    names = match.section_bytes(candidate, headers[symtab[6]])
    symbols = [match.decomp.SYM.unpack_from(candidate, p)
               for p in range(symtab[4], symtab[4] + symtab[5], symtab[9])]
    funcs = [s for s in symbols if match.decomp.cstr(names, s[0]) == FUNCTION
             and s[3] & 15 == 2]
    if len(funcs) != 1:
        raise ValueError("expected one candidate checker")
    fn = funcs[0]
    if not 0 < fn[5] < len(headers) or not fn[2]:
        raise ValueError("invalid candidate checker symbol")
    code = match.section_bytes(candidate, headers[fn[5]])
    if fn[1] + fn[2] > len(code):
        raise ValueError("candidate checker outside section")
    refs = {0: [], 56: []}
    data_relocs = {}
    for h in headers:
        if h[1] != 9:
            continue
        for off, rel in struct.iter_unpack("<II", match.section_bytes(candidate, h)):
            symbol = symbols[rel >> 8]
            if h[7] == fn[5] and fn[1] <= off < fn[1] + fn[2]:
                if symbol[3] & 15 == 3 and symbol[5] == ro_index:
                    if rel & 255 != 1:
                        raise ValueError("unexpected checker table reference type")
                    addend = struct.unpack_from("<I", code, off)[0]
                    if addend in refs:
                        refs[addend].append(off - fn[1])
            if h[7] == ro_index and off < 2 * TABLE_SIZE:
                if off in data_relocs or off % 4:
                    raise ValueError("invalid operator table relocation")
                data_relocs[off] = (rel & 255, symbol)
    name_offset = tables["operator_names"][1]
    expected_offsets = set(range(name_offset, name_offset + 12 * 4, 4))
    if set(data_relocs) != expected_offsets:
        raise ValueError("operator pointer table relocation coverage differs")
    results = []
    for name, (address, offset, original_refs) in tables.items():
        expected = original_bytes(raw, info, ".rodata", address, TABLE_SIZE)
        # Authenticate the original code references and corresponding candidate
        # reference counts. Neither the dispatch table nor unrelated data is scored.
        for p in original_refs:
            if not ADDRESS <= p < ADDRESS + SIZE:
                raise ValueError("original reference outside checker")
            if original_bytes(raw, info, ".text", p, 5) != b"\xbe" + struct.pack("<I", address):
                raise ValueError("original checker table reference changed")
        if len(refs[offset]) != len(original_refs):
            raise ValueError("candidate checker table reference count differs: " + name)
        data = bytearray(ro[offset:offset + TABLE_SIZE])
        if len(data) != TABLE_SIZE:
            raise ValueError("truncated candidate table")
        count = 0
        for local in range(0, TABLE_SIZE, 4):
            p = offset + local
            if p not in data_relocs:
                continue
            kind, sym = data_relocs[p]
            if kind != 1:
                raise ValueError("expected absolute i386 pointer relocation")
            target = struct.unpack_from("<I", expected, local)[0]
            original_ro = next(s for s in info["sections"] if s["name"] == ".rodata")
            if not original_ro["address"] <= target < original_ro["address"] + original_ro["size"]:
                raise ValueError("original operator name outside .rodata")
            start = original_ro["offset"] + target - original_ro["address"]
            end = raw.index(b"\0", start, original_ro["offset"] + original_ro["size"])
            literal = raw[start:end + 1]
            addend = struct.unpack_from("<I", data, local)[0]
            resolved = match_data.verify_literal_relocation(candidate, headers, sym, raw, info,
                {"type": 3, "original_section": ".rodata", "address": hex(target),
                 "literal_hex": literal.hex()}, addend)
            struct.pack_into("<I", data, local, resolved)
            count += 1
        if data != expected:
            raise ValueError("operator table differs: " + name)
        results.append({"name": name, "address": hex(address), "size": TABLE_SIZE,
                        "sha256": hashlib.sha256(data).hexdigest(),
                        "resolved_relocations": count,
                        "original_references": [hex(p) for p in original_refs],
                        "candidate_reference_offsets": refs[offset]})
    return {"scope": "checker_operator_data_not_function_match",
            "original_sha256": match.decomp.CANONICAL_SHA256,
            "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
            "function": FUNCTION, "flags": list(variant_flags(variant)), "original_extent": SIZE,
            "candidate_extent": fn[2], "verified_bytes": sum(t["size"] for t in results),
            "tables": results}


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    group = ap.add_mutually_exclusive_group(required=True)
    group.add_argument("--object", type=Path)
    group.add_argument("--compiler", type=Path, help="compile the tracked C++ probe")
    ap.add_argument("--out", type=Path)
    ap.add_argument("--variant", choices=("baseline", "class-owner", "array-flag-owner", "checked-merge-owner", "checked-merge-reference", "formatter-return", "type-set-kind", "type-result-reference", "type-check-reference", "shared-type-merge", "merge-return", "merge-return-loop-aligned"), default="baseline")
    args = ap.parse_args()
    raw, info = match.decomp.load()
    source, _ = source_variant(args.variant)
    if args.compiler:
        with tempfile.TemporaryDirectory() as td:
            obj = Path(td) / "checker.o"
            subprocess.run([str(args.compiler), *variant_flags(args.variant), "-c", str(source),
                            "-o", str(obj)], check=True)
            record = verify(raw, info, obj.read_bytes(), args.variant)
    else:
        record = verify(raw, info, args.object.read_bytes(), args.variant)
    text = json.dumps(record, indent=2) + "\n"
    print(text, end="")
    if args.out:
        args.out.write_text(text)


if __name__ == "__main__":
    main()
