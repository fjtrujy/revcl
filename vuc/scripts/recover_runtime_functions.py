#!/usr/bin/env python3
"""Verify unsized VUC runtime code against archived, independently produced CRT objects.

No changes to original ELF st_size or the ordinary C++ function matcher.
The pinned package objects have zero-sized symbols themselves. Their recorded
extents are independently bounded by terminal instructions and section/symbol
boundaries; trailing alignment bytes are excluded. The anonymous PIC thunk is
identified by both real calls from the already accepted libc CSU functions.
"""
import argparse
import hashlib
import json
from pathlib import Path
import struct
import subprocess
import tempfile

import decomp
import match_probe as match

CONFIG = decomp.CONFIG / "runtime_functions.json"
GCC_OBJECT_DIR = "gcc335/root/usr/lib/gcc-lib/i486-linux/3.3.5"
GLIBC_OBJECT_DIR = "glibc232/root/usr/lib"
OBJECTS = {
    "crtbegin.o": (GCC_OBJECT_DIR, "0e9d6aa234cac182368660ad7b89016e1f4fd60d02a5d92cfc5c93610e0daa17"),
    "crtend.o": (GCC_OBJECT_DIR, "73e5b1c4ad50ba4223ca47da515e2db5d50732475c81e0b46fe8bc51cfcc38eb"),
    "crt1.o": (GLIBC_OBJECT_DIR, "386e6caf5bca965e9d9b3f3fa98c40c3edd996be3554cb471ce35e3c979d4a65"),
    "crti.o": (GLIBC_OBJECT_DIR, "f84304acdc0a7076e2c8708f62e561f82734b0f32037b9ca1b50de121b47ffcf"),
}
PADDING = (b"\x90", b"\x89\xf6")


def symbols(raw, sections, headers, table=".symtab"):
    symsec = sections[table][1]
    names = match.section_bytes(raw, headers[symsec[6]])
    result = []
    for pos in range(symsec[4], symsec[4] + symsec[5], decomp.SYM.size):
        entry = decomp.SYM.unpack_from(raw, pos)
        name = decomp.cstr(names, entry[0])
        if entry[3] & 15 == 3 and entry[5] < len(headers):
            name = next(n for n, (i, _) in sections.items() if i == entry[5])
        result.append((name, entry))
    return result


def unique_named(entries, name, section=None, kind=None):
    found = [e for n, e in entries if n == name
             and (section is None or e[5] == section)
             and (kind is None or e[3] & 15 == kind)]
    if len(found) != 1:
        raise ValueError("expected unique symbol: " + name)
    return found[0]


def padding_only(data):
    while data:
        for pad in PADDING:
            if data.startswith(pad):
                data = data[len(pad):]
                break
        else:
            return False
    return True


def bounded_body(raw, name, size, terminal, linked=False):
    sections, headers = match.elf_sections(raw)
    idx, text = sections[".text"]
    entries = symbols(raw, sections, headers)
    entry = unique_named(entries, name, idx, 2)
    if entry[2] != 0:
        raise ValueError("runtime symbol must retain original zero st_size")
    start = entry[1] - (text[3] if linked else 0)
    next_start = min([text[5]] + [e[1] - (text[3] if linked else 0)
                     for _, e in entries if e[5] == idx and e[3] & 15 == 2
                     and e[1] > entry[1]])
    code = match.section_bytes(raw, text)
    end = start + size
    if not 0 <= start < end <= next_start <= len(code):
        raise ValueError("runtime extent exceeds symbol boundary")
    if code[end-1] != terminal or not padding_only(code[end:next_start]):
        raise ValueError("runtime extent has unexpected terminator or padding")
    return start, code[start:end], next_start - end


def original_symbol(entries, name):
    return unique_named(entries, name)[1]


def gmon_got(raw, sections, headers):
    dyn = symbols(raw, sections, headers, ".dynsym")
    found = []
    for _, (_, sec) in sections.items():
        if sec[1] != 9 or sec[6] != sections[".dynsym"][0]:
            continue
        for off in range(sec[4], sec[4] + sec[5], 8):
            address, info = struct.unpack_from("<II", raw, off)
            if info & 255 == 6 and dyn[info >> 8][0] == "__gmon_start__":
                found.append(address)
    if len(found) != 1:
        raise ValueError("missing unique original __gmon_start__ GLOB_DAT")
    got = sections[".got"][1]
    if not got[3] <= found[0] < got[3] + got[5]:
        raise ValueError("profiling hook is not in original GOT")
    return found[0]


def verify_crt(raw, original, row):
    sec, hdr = match.elf_sections(raw)
    ents = symbols(raw, sec, hdr)
    osec, ohdr = match.elf_sections(original)
    oents = symbols(original, osec, ohdr)
    name, size, addr = row["symbol"], row["size"], int(row["address"], 0)
    terminal = 0xf4 if name == "_start" else 0xc3
    start, body, pad = bounded_body(raw, name, size, terminal)
    orig_start, expected, orig_pad = bounded_body(original, name, size, terminal, True)
    if orig_start + osec[".text"][1][3] != addr:
        raise ValueError("runtime original address mismatch")
    # Map original runtime objects by named symbol, not by the instruction bytes.
    targets = {}
    for label, target in row["targets"].items():
        candidate_name, original_name = target
        cand = unique_named(ents, candidate_name)
        ref = unique_named(oents, original_name)
        if label.startswith("."):
            if cand[5] != sec[label][0]:
                raise ValueError("candidate data symbol is not in mapped section")
            targets[label] = ref[1] - cand[1]
        else:
            if label != candidate_name or cand[5] != 0:
                raise ValueError("unexpected external runtime relocation symbol")
            targets[label] = ref[1]
    got = original_symbol(oents, "_GLOBAL_OFFSET_TABLE_")
    code = bytearray(body)
    n = 0
    for _, (_, rel) in sec.items():
        if rel[1] != 9 or rel[7] != sec[".text"][0]:
            continue
        if rel[6] != sec[".symtab"][0] or rel[9] != 8:
            raise ValueError("unexpected runtime relocation table")
        for off in range(rel[4], rel[4] + rel[5], 8):
            place, info = struct.unpack_from("<II", raw, off)
            if not start <= place < start + size:
                continue
            local = place - start
            label, sym = ents[info >> 8]
            kind = info & 255
            if local + 4 > size or label not in targets:
                raise ValueError("unmapped or out-of-bounds runtime relocation")
            addend = struct.unpack_from("<i", code, local)[0]
            if kind == 3 and label == "__gmon_start__":
                value = gmon_got(original, osec, ohdr) - got + addend
            else:
                value = match.relocate_word(kind, targets[label] + sym[1],
                                            addend, addr + local, got)
            struct.pack_into("<I", code, local, value & 0xffffffff)
            n += 1
    if n != row["relocations"] or bytes(code) != expected:
        raise ValueError("runtime code or relocation count mismatch: " + name)
    return {"symbol": name, "size": size, "exact_bytes": size,
            "relocations": n, "original_padding": orig_pad, "candidate_padding": pad}


def verify_thunk(original, compiler, row, work):
    obj = work / "libc-csu.o"
    subprocess.run([compiler, "-xc", "-O2", "-fPIC", "-c",
                    str(decomp.ROOT / "vuc/src/LibcCsu.c"), "-o", str(obj)], check=True)
    raw = obj.read_bytes()
    sections, headers = match.elf_sections(raw)
    entries = symbols(raw, sections, headers)
    text = match.section_bytes(raw, sections[".text"][1])
    targets = []
    for name, call_offset in (("__libc_csu_init", 11), ("__libc_csu_fini", 9)):
        cfg = decomp.CONFIG / ("libc_csu_" + name.rsplit("_", 1)[1] + "_pic_probe.json")
        if not match.run(obj, cfg)["exact"]:
            raise ValueError("PIC thunk owner is not exact")
        sym = unique_named(entries, name, sections[".text"][0], 2)
        call = sym[1] + call_offset
        if text[call] != 0xe8:
            raise ValueError("expected real PIC thunk call")
        targets.append(call + 5 + struct.unpack_from("<i", text, call+1)[0])
    size = row["size"]
    if targets[0] != targets[1] or targets[0] + size != len(text):
        raise ValueError("PIC calls do not identify unique trailing thunk")
    _, expected, pad = bounded_body(original, row["symbol"], size, 0xc3, True)
    if text[targets[0]:] != expected:
        raise ValueError("compiler-generated thunk differs")
    return {"symbol": row["symbol"], "size": size, "exact_bytes": size,
            "relocations": 0, "original_padding": pad, "candidate_padding": 0}


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--cache", type=Path, default=Path.home()/".cache/vuc-toolchain")
    ap.add_argument("--compiler", required=True)
    ap.add_argument("--out", type=Path)
    args = ap.parse_args()
    original, info = decomp.load()
    rows = json.loads(CONFIG.read_text())
    result = []
    with tempfile.TemporaryDirectory() as td:
        for row in rows:
            if row["object"] == "compiler-generated":
                result.append(verify_thunk(original, args.compiler, row, Path(td)))
            else:
                directory, digest = OBJECTS[row["object"]]
                raw = (args.cache / directory / row["object"]).read_bytes()
                if hashlib.sha256(raw).hexdigest() != digest:
                    raise ValueError("unexpected archived runtime object hash")
                result.append(verify_crt(raw, original, row))
    report = {"scope": "original_zero_st_size_runtime_functions",
              "original_sha256": decomp.CANONICAL_SHA256,
              "results": result, "exact_bytes": sum(r["exact_bytes"] for r in result)}
    print(json.dumps(report, indent=2))
    if args.out:
        args.out.write_text(json.dumps(report, indent=2) + "\n")


if __name__ == "__main__":
    main()
