#!/usr/bin/env python3
"""Compile the provisional expression checker and authenticate its local tables.

This is a data-only checkpoint. It does not authenticate the function extent,
instructions, or dispatch destinations.
"""
import argparse
import json
from pathlib import Path
import re
import struct
import subprocess
import tempfile

import match_data
import match_probe

SOURCE = match_data.ROOT / "vuc/probes/CheckASTExprFreshNov26.cpp"
SYMBOL = "_Z5CheckP7ASTExpr"
FLAGS = ["-O2", "-frename-registers"]
NAME_TABLE = 0x08075eb4
CLASS_TABLE = 0x08075eec
TABLE_SIZE = 56


def verify(candidate, original, info):
    sections, headers = match_probe.elf_sections(candidate)
    symbols = match_data.read_named_symbols(candidate, sections, headers)
    ro_index, ro = sections[".rodata"]
    data = match_probe.section_bytes(candidate, ro)
    original_ro = next(s for s in info["sections"] if s["name"] == ".rodata")

    def original_bytes(address, size):
        off = address - original_ro["address"]
        if not 0 <= off <= off + size <= original_ro["size"]:
            raise ValueError("reference outside original read-only data")
        start = original_ro["offset"] + off
        return original[start:start+size]

    expected_classes = original_bytes(CLASS_TABLE, TABLE_SIZE)
    relocations = {}
    for h in headers:
        if h[1] == 9 and h[7] == ro_index:
            for offset, r_info in struct.iter_unpack("<II", match_probe.section_bytes(candidate, h)):
                if offset in relocations or r_info & 255 != 1:
                    raise ValueError("unexpected table relocation")
                relocations[offset] = symbols[r_info >> 8]
    class_offsets = [off for off in range(0, len(data)-TABLE_SIZE+1, 4)
                     if data[off:off+TABLE_SIZE] == expected_classes
                     and not any(off <= r < off+TABLE_SIZE for r in relocations)]
    if len(class_offsets) != 1:
        raise ValueError("expected one exact numeric operator class table")

    expected_names = original_bytes(NAME_TABLE, TABLE_SIZE)
    valid_names = []
    for off in range(0, len(data)-TABLE_SIZE+1, 4):
        relocated = bytearray(data[off:off+TABLE_SIZE])
        try:
            for i, (address,) in enumerate(struct.iter_unpack("<I", expected_names)):
                pos = off+i*4
                if not address:
                    if pos in relocations or relocated[i*4:i*4+4] != b"\0"*4:
                        raise ValueError("non-null reserved operator")
                    continue
                name, sym = relocations[pos]
                if not name.startswith(".rodata.str"):
                    raise ValueError("operator name must be a string-section relocation")
                literal = original_bytes(address, original_ro["address"]+original_ro["size"]-address).split(b"\0",1)[0]+b"\0"
                addend = struct.unpack_from("<I", relocated, i*4)[0]
                target = match_data.verify_literal_relocation(
                    candidate, headers, sym, original, info,
                    {"type":3, "literal_hex":literal.hex(),
                     "original_section":".rodata", "address":hex(address)}, addend)
                struct.pack_into("<I", relocated, i*4, target)
        except (KeyError, ValueError):
            continue
        if relocated == expected_names:
            valid_names.append(off)
    if len(valid_names) != 1:
        raise ValueError("expected one exact relocated operator name table")
    return {
        "scope":"local_operator_data_not_instruction_match",
        "class_table":{"address":hex(CLASS_TABLE),"size":TABLE_SIZE,"candidate_offset":class_offsets[0]},
        "name_table":{"address":hex(NAME_TABLE),"size":TABLE_SIZE,"candidate_offset":valid_names[0],"relocations":12},
        "verified_data_bytes":2*TABLE_SIZE,
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", required=True)
    args = parser.parse_args()
    original, info = match_probe.decomp.load()
    with tempfile.TemporaryDirectory() as directory:
        obj = Path(directory) / "checker.o"
        subprocess.run([args.compiler,*FLAGS,"-c",str(SOURCE),"-o",str(obj)],check=True)
        result = verify(obj.read_bytes(),original,info)
        nm = subprocess.check_output(["nm","-S",str(obj)],text=True)
        match = re.search(r"^[0-9a-f]+ ([0-9a-f]+) T "+SYMBOL+r"$",nm,re.M)
        if not match:
            raise ValueError("missing expression checker symbol")
        result.update(candidate_size=int(match[1],16), original_size=19262, flags=FLAGS)
    print(json.dumps(result,indent=2))


if __name__ == "__main__":
    main()
