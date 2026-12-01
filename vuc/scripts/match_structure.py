"""Opt-in structural guard for an authenticated historical i386 function.

The strict byte scorer remains unchanged. This check compares the actual
function-local LSDA, frame allocation, protected text ranges, and the same
linear stack-address call audit used during source reconstruction. The
audit is not a general control-flow or runtime correctness proof.
"""
import re
import struct
import subprocess
import tempfile
from pathlib import Path


def lsda_bytes(data):
    """Decode the period compiler's no-LPStart/no-TTYPE ULEB128 call table."""
    if data[:3] != b"\xff\xff\x01":
        raise ValueError("unsupported protected LSDA encoding")

    def read(pos, end):
        value = shift = 0
        while pos < end and shift <= 28:
            byte = data[pos]
            pos += 1
            value |= (byte & 127) << shift
            if byte < 128:
                return value, pos
            shift += 7
        raise ValueError("invalid protected LSDA ULEB128")

    size, pos = read(3, len(data))
    end = pos + size
    if end > len(data):
        raise ValueError("truncated protected LSDA")
    rows = []
    while pos < end:
        row = []
        for _ in range(4):
            value, pos = read(pos, end)
            row.append(value)
        if row[3] != 0:
            raise ValueError("unsupported protected LSDA action")
        rows.append(row)
    if pos != end:
        raise ValueError("invalid protected LSDA call-site extent")
    return data[:end], rows


def object_lsda(raw, name, matcher):
    """Locate a named function's LSDA through its actual FDE relocations."""
    sections, headers = matcher.elf_sections(raw)
    sym = sections[".symtab"][1]
    names = matcher.section_bytes(raw, headers[sym[6]])
    syms = [matcher.decomp.SYM.unpack_from(raw, at)
            for at in range(sym[4], sym[4] + sym[5], matcher.decomp.SYM.size)]
    candidates = [s for s in syms if s[3] & 15 == 2 and s[5] < len(headers)
                  and s[2] and matcher.decomp.cstr(names, s[0]) == name]
    if len(candidates) != 1:
        raise ValueError("protected FDE function symbol not unique")
    function = candidates[0]
    eh_index, eh_sec = sections[".eh_frame"]
    eh = matcher.section_bytes(raw, eh_sec)
    rel = sections[".rel.eh_frame"][1]
    if rel[1] != 9 or rel[7] != eh_index or rel[6] != sections[".symtab"][0] or rel[9] != 8:
        raise ValueError("invalid protected FDE relocation section")
    rels = {}
    for at in range(rel[4], rel[4] + rel[5], 8):
        offset, info = struct.unpack_from("<II", raw, at)
        if offset in rels or info >> 8 >= len(syms) or offset + 4 > len(eh):
            raise ValueError("invalid protected FDE relocation")
        rels[offset] = (info & 255, syms[info >> 8])

    def resolve(offset):
        kind, entry = rels[offset]
        if kind != 1:  # R_386_32
            raise ValueError("unsupported protected FDE relocation kind")
        return entry[5], entry[1] + struct.unpack_from("<I", eh, offset)[0]

    matches = []
    pos = 0
    while pos + 8 <= len(eh):
        size, cie = struct.unpack_from("<II", eh, pos)
        if size == 0:
            break
        end = pos + 4 + size
        if end > len(eh) or size < 4:
            raise ValueError("truncated protected FDE")
        if cie and size >= 17 and pos + 8 in rels:
            section, start = resolve(pos + 8)
            if (section, start) == (function[5], function[1]):
                cie_pos = pos + 4 - cie
                if (cie_pos < 0 or cie_pos >= pos
                        or eh[cie_pos + 8:cie_pos + 13] != b"\x01zPL\0"
                        or struct.unpack_from("<I", eh, pos + 12)[0] != function[2]
                        or eh[pos + 16] != 4 or pos + 17 not in rels):
                    raise ValueError("unsupported protected function FDE")
                section, offset = resolve(pos + 17)
                table_index, table = sections[".gcc_except_table"]
                if section != table_index or not 0 <= offset < table[5]:
                    raise ValueError("protected LSDA relocation outside exception table")
                matches.append(lsda_bytes(matcher.section_bytes(raw, table)[offset:]))
        pos = end
    if len(matches) != 1:
        raise ValueError("protected function FDE LSDA not unique")
    return matches[0]


def verify_frame_ranges(original, candidate, requirements):
    frame = requirements["stack_frame"]
    if (type(frame) is not int or frame < 0
            or original[:5] != b"\x55\x89\xe5\x81\xec"
            or int.from_bytes(original[5:9], "little") != frame):
        raise ValueError("protected original stack frame mismatch")
    if candidate[:9] != original[:9]:
        raise ValueError("protected candidate stack frame changed")
    total = 0
    end = 0
    for item in requirements["exact_ranges"]:
        start, size = item["offset"], item["size"]
        if (type(start) is not int or type(size) is not int or size <= 0
                or start < end or start + size > len(original)):
            raise ValueError("invalid protected text range")
        end = start + size
        if candidate[start:end] != original[start:end]:
            raise ValueError("protected exact text range changed")
        total += size
    return total


def call_slots(code, address, text, calls):
    """Track only known EBP-relative addresses in the established call audit."""
    regs, stack, rows = {}, {}, []
    consumed = 0
    for line in text.splitlines():
        p = line.split("\t")
        if len(p) < 3 or not re.fullmatch(r"\s*[0-9a-f]+:", p[0]):
            continue
        off = int(p[0].strip()[:-1], 16) - address
        bs = bytes.fromhex(p[1])
        if off != consumed or not bs or code[off:off + len(bs)] != bs:
            raise ValueError("protected stack audit disassembly mismatch")
        consumed += len(bs)
        # Match the historical linear audit's established padding handling.
        if bs.hex() in ("90", "89f6", "8d7600", "8d742600",
                        "8db600000000", "8db42600000000"):
            continue
        words = p[2].strip().split(None, 1)
        if len(words) < 2:
            continue
        op, args = words[0], words[1].split(",")
        if op == "lea" and len(args) == 2:
            a, b = args
            regs[a] = b if re.fullmatch(r"\[ebp-0x[0-9a-f]+\]", b) else None
        elif op == "mov" and len(args) == 2:
            a, b = args
            value = regs.get(b)
            arg = re.fullmatch(r"DWORD PTR \[esp(?:\+0x([0-9a-f]+))?\]", a)
            if arg:
                stack[int(arg[1] or "0", 16)] = value
            elif a in ("eax", "ebx", "ecx", "edx", "edi", "esi"):
                regs[a] = value
        elif op == "call":
            if bs[0] == 0xe8 and len(bs) == 5:
                dest = address + off + 5 + int.from_bytes(bs[1:], "little", signed=True)
                if dest in calls:
                    rows.append((dest, *(stack.get(n) for n in calls[dest])))
            for r in ("eax", "ecx", "edx"):
                regs.pop(r, None)
            stack.clear()
        elif op in ("add", "sub", "and", "or", "xor", "shl", "shr", "sar",
                    "imul", "inc", "dec", "pop"):
            regs.pop(args[0], None)
    if consumed != len(code):
        raise ValueError("incomplete protected stack audit disassembly")
    return rows


def disassemble(code, address):
    with tempfile.TemporaryDirectory(prefix="vuc-structure-") as directory:
        path = Path(directory) / "function.bin"
        path.write_bytes(code)
        try:
            return subprocess.check_output(
                ["objdump", "-D", "-z", "-b", "binary", "-m", "i386", "-Mintel",
                 "--insn-width=16", "--adjust-vma=" + hex(address), str(path)],
                text=True, stderr=subprocess.STDOUT)
        except subprocess.CalledProcessError as exc:
            raise ValueError("protected stack audit requires GNU objdump") from exc


def compare_slots(original, candidate, required_count):
    if len(original) != len(candidate) or any(a[0] != b[0] or len(a) != len(b)
                                               for a, b in zip(original, candidate)):
        raise ValueError("protected stack audit call sequence changed")
    known = [(x, y) for a, b in zip(original, candidate)
             for x, y in zip(a[1:], b[1:]) if x is not None]
    if len(known) != required_count or any(x != y for x, y in known):
        raise ValueError("protected stack audit slots changed")
    return len(known)


def verify(raw_object, name, original, candidate, address, original_elf,
           target, requirements, matcher):
    count = verify_frame_ranges(original, candidate, requirements)
    table = next(s for s in target["sections"] if s["name"] == ".gcc_except_table")
    offset = int(requirements["lsda_address"], 0) - table["address"]
    if not 0 <= offset < table["size"]:
        raise ValueError("protected original LSDA outside exception table")
    start = table["offset"] + offset
    canonical, rows = lsda_bytes(original_elf[start:table["offset"] + table["size"]])
    actual, _ = object_lsda(raw_object, name, matcher)
    if len(canonical) != requirements["lsda_size"] or actual != canonical:
        raise ValueError("protected function LSDA changed")
    calls = {int(k, 0): v for k, v in requirements["slot_calls"].items()}
    original_slots = call_slots(original, address, disassemble(original, address), calls)
    candidate_slots = call_slots(candidate, address, disassemble(candidate, address), calls)
    slots = compare_slots(original_slots, candidate_slots, requirements["slot_count"])
    return {"stack_frame": requirements["stack_frame"],
            "lsda_bytes": len(actual), "exception_ranges": len(rows),
            "exact_range_bytes": count, "audited_slots": slots,
            "audited_calls": len(original_slots)}
