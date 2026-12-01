#!/usr/bin/env python3
"""Authenticate a structural-only call-sequence checkpoint, without strict credit.

This deliberately supports the simple named-function/literal-range manifests
used by the general expression assembler diagnostics. A different extent is
allowed here, never in the strict partial comparator or its selected suite.
"""
import argparse
import hashlib
import json
from pathlib import Path
import re
import sys

import match_probe as matcher
import match_structure as structure


def direct_calls(code, address, text):
    """Return ordered (offset, destination) pairs from complete disassembly."""
    calls = []
    consumed = 0
    for line in text.splitlines():
        parts = line.split("\t")
        if len(parts) < 3 or not re.fullmatch(r"\s*[0-9a-f]+:", parts[0]):
            continue
        offset = int(parts[0].strip()[:-1], 16) - address
        insn = bytes.fromhex(parts[1])
        if offset != consumed or not insn or code[offset:offset + len(insn)] != insn:
            raise ValueError("call diagnostic disassembly mismatch")
        consumed += len(insn)
        if insn[0] == 0xe8:
            if len(insn) != 5 or parts[2].split()[0] != "call":
                raise ValueError("invalid direct-call instruction")
            destination = address + offset + 5 + int.from_bytes(insn[1:], "little", signed=True)
            calls.append((offset, destination))
    if consumed != len(code):
        raise ValueError("incomplete call diagnostic disassembly")
    return calls


def run(object_path, config_path):
    config = json.loads(Path(config_path).read_text())
    expected = config["call_sequence_diagnostic"]
    if any(key in config for key in ("pic_got", "compiler_generated_unit", "relocation_objects",
                                     "relocation_jump_tables", "relocation_shared_jump_tables",
                                     "protected_structure", "referenced_data_manifests")):
        raise ValueError("unsupported call diagnostic relocation contract")
    original_elf, target = matcher.decomp.load()
    name, address, size = config["function"], int(config["address"], 0), config["size"]
    symbols = [s for s in target["functions"] if (s["name"], s["address"], s["size"]) == (name, address, size)]
    if len(symbols) != 1:
        raise ValueError("call diagnostic symbol does not match canonical VUC")
    section = next(s for s in target["sections"] if s["name"] == ".text")
    offset = address - section["address"]
    if offset < 0 or offset + size > section["size"]:
        raise ValueError("original function outside .text")
    start = section["offset"] + offset
    original = original_elf[start:start + size]
    raw = Path(object_path).read_bytes()
    references = config["verified_reference_objects"]
    relocations = config["relocations"]
    for objects in references.values():
        for symbol, location in objects.items():
            if relocations.get(symbol) != location:
                raise ValueError("verified original object relocation mismatch")
    matcher.verify_original_objects(original_elf, target, references)
    ranges = config["relocation_literals"]
    if set(ranges) & set(relocations):
        raise ValueError("ambiguous literal mapping")
    literals = matcher.compare_string_sections(raw, relocations, original_elf, target)
    literals += matcher.verify_literal_ranges(raw, original_elf, target, ranges)
    candidate, relocated = matcher.prepare_named_function(raw, name, relocations, address,
                                                          literal_ranges=ranges)
    # This function saves EDI/ESI/EBX before allocating its local frame.
    prologue = bytes.fromhex("5589e557565381ec")
    if original[:8] != prologue or candidate[:12] != original[:12]:
        raise ValueError("call diagnostic stack frame changed")
    calls_original = direct_calls(original, address, structure.disassemble(original, address))
    calls_candidate = direct_calls(candidate, address, structure.disassemble(candidate, address))
    if [d for _, d in calls_candidate] != [d for _, d in calls_original]:
        raise ValueError("ordered direct call sequence changed")
    table = next(s for s in target["sections"] if s["name"] == ".gcc_except_table")
    offset = int(expected["original_lsda_address"], 0) - table["address"]
    if not 0 <= offset < table["size"]:
        raise ValueError("original LSDA outside exception table")
    canonical, original_rows = structure.lsda_bytes(original_elf[table["offset"] + offset:table["offset"] + table["size"]])
    actual, rows = structure.object_lsda(raw, name, matcher)
    result = {
        "candidate_extent": len(candidate),
        "equal_offset_bytes": sum(a == b for a, b in zip(original, candidate)),
        "frame": int.from_bytes(candidate[8:12], "little"),
        "direct_calls": len(calls_candidate),
        "lsda_rows": rows,
        "lsda_equal_bytes": sum(a == b for a, b in zip(canonical, actual)),
        "relocations": relocated,
        "verified_literal_bytes": literals,
        "relocated_sha256": hashlib.sha256(candidate).hexdigest(),
    }
    for key, value in result.items():
        if expected[key] != value:
            raise ValueError("call diagnostic checkpoint changed: " + key)
    return dict(result, original_extent=size, original_lsda_rows=original_rows,
                ordered_calls_equal=True, strict_partial_credit=False,
                equal_call_offsets=sum(a == b for a, b in zip(calls_original, calls_candidate)))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--object", required=True)
    parser.add_argument("--config", required=True)
    args = parser.parse_args()
    print(json.dumps(run(args.object, args.config), indent=2))


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, KeyError) as exc:
        print("call-sequence-diagnostic:", exc, file=sys.stderr)
        sys.exit(1)
