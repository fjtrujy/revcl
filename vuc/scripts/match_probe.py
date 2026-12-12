#!/usr/bin/env python3
"""Strict relocation-resolved code comparison for a single VUC probe function.

This is an experimental exact-byte comparator, not the project-wide scorer.
Only i386 R_386_32 and R_386_PC32 are supported; unknown relocations fail.
"""
import argparse
import importlib.util
import json
from pathlib import Path
import re
import struct
import sys

ROOT = Path(__file__).resolve().parents[2]
spec = importlib.util.spec_from_file_location("vuc_decomp", ROOT / "vuc/scripts/decomp.py")
decomp = importlib.util.module_from_spec(spec)
spec.loader.exec_module(decomp)
CONFIG = ROOT / "vuc/config/asm_output_probe.json"


def elf_sections(raw):
    h = decomp.ELF_HEADER.unpack_from(raw)
    if raw[:6] != b"\x7fELF\x01\x01" or h[2] != 3:
        raise ValueError("expected ELF32 i386")
    off, count, entsize, names_index = h[6], h[12], h[11], h[13]
    if entsize != decomp.SHDR.size:
        raise ValueError("unsupported ELF section header format")
    sh = [decomp.SHDR.unpack_from(raw, off + i * entsize) for i in range(count)]
    stringtab = raw[sh[names_index][4]:sh[names_index][4] + sh[names_index][5]]
    return {decomp.cstr(stringtab, item[0]): (index, item) for index, item in enumerate(sh)}, sh


def section_bytes(raw, sec):
    if sec[1] == 8:  # SHT_NOBITS
        return b""
    return raw[sec[4]:sec[4] + sec[5]]


def prepare_object(raw, reloc_targets, original_address):
    sections, headers = elf_sections(raw)
    if ".rel.text" not in sections or ".symtab" not in sections:
        raise ValueError("candidate must contain .rel.text and .symtab")
    text = bytearray(section_bytes(raw, sections[".text"][1]))
    symsec = sections[".symtab"][1]
    symnames = section_bytes(raw, headers[symsec[6]])
    symbols = []
    for pos in range(symsec[4], symsec[4] + symsec[5], decomp.SYM.size):
        item = decomp.SYM.unpack_from(raw, pos)
        symname = decomp.cstr(symnames, item[0])
        if item[5] < len(headers) and item[3] & 15 == 3:  # STT_SECTION
            for name, (index, _) in sections.items():
                if index == item[5]:
                    symname = name
                    break
        symbols.append((symname, item[1]))

    relsec = sections[".rel.text"][1]
    count = 0
    for pos in range(relsec[4], relsec[4] + relsec[5], 8):
        offset, info = struct.unpack_from("<II", raw, pos)
        symidx, kind = info >> 8, info & 0xff
        if symidx >= len(symbols) or offset + 4 > len(text):
            raise ValueError("bad text relocation")
        symbol, value = symbols[symidx]
        if symbol not in reloc_targets:
            raise ValueError("unmapped relocation target: " + symbol)
        address = int(reloc_targets[symbol], 0) + value
        addend = struct.unpack_from("<i", text, offset)[0]
        new_value = relocate_word(kind, address, addend, original_address + offset)
        struct.pack_into("<I", text, offset, new_value & 0xffffffff)
        count += 1
    return bytes(text), count


def resolve_object_target(symbols, section_index, addend, mapped_objects):
    """Rebase a section relocation through a concrete, named object symbol.

    The compiler's .bss section-relative addends are not the final linked
    offsets: startup objects and linker order may move independent objects.
    Only a uniquely containing STT_OBJECT with an explicit original address
    may resolve a relocation. Never infer or fabricate bytes from a mismatch.
    """
    candidates = [(label, entry) for label, entry in symbols
                  if entry[5] == section_index and entry[3] & 15 == 1
                  and entry[2] and entry[1] <= addend < entry[1] + entry[2]]
    if len(candidates) != 1:
        raise ValueError("section relocation is not inside one named object")
    label, entry = candidates[0]
    if label not in mapped_objects:
        raise ValueError("unmapped original object address: " + label)
    return int(mapped_objects[label], 0) + addend - entry[1]


def linked_symbol_offset(entry, section_count):
    """Return an object-relative addend only for section/undefined symbols.

    Defined STT_FUNC and STT_OBJECT symbols already denote their named
    bases. Their st_value fields are candidate-section offsets, *not*
    additions to explicitly configured original linked addresses.
    STT_SECTION relocations still use the section-local addend to resolve
    the particular symbol or literal inside the original section.
    """
    if (entry[3] & 15) in (1, 2) and 0 < entry[5] < section_count:
        return 0
    return entry[1]


def verify_original_objects(raw, target, object_map):
    """Authenticate every rebased object's original name/address/section."""
    sections = target["sections"]
    by_name = {s["name"]: (i, s) for i, s in enumerate(sections)}
    symtab = by_name[".symtab"][1]
    strings = sections[symtab["link"]]
    names = raw[strings["offset"]:strings["offset"] + strings["size"]]
    records = {}
    for off in range(symtab["offset"], symtab["offset"] + symtab["size"], decomp.SYM.size):
        name, address, size, info, _, shndx = decomp.SYM.unpack_from(raw, off)
        if info & 15 != 1 or not size:
            continue
        records.setdefault(decomp.cstr(names, name), []).append((address, size, shndx))
    for section, objects in object_map.items():
        orig_section = ".data" if section.startswith(".gnu.linkonce.d.") else section
        if orig_section not in by_name or not isinstance(objects, dict):
            raise ValueError("invalid original relocation section")
        secindex, metadata = by_name[orig_section]
        for label, original_address in objects.items():
            address = int(original_address, 0)
            if not metadata["address"] <= address < metadata["address"] + metadata["size"]:
                raise ValueError("relocation object outside original section")
            matches = [r for r in records.get(label, []) if r[0] == address and r[2] == secindex]
            if len(matches) != 1:
                raise ValueError("original relocation object symbol mismatch: " + label)


def verify_original_pic_symbols(raw, target, pic_got, relocations):
    """Authenticate all explicitly mapped original PIC targets by ELF symbol.

    The GOT base and init/fini array boundaries have distinct ELF symbol
    types, including zero-sized SHN_ABS symbols, so a normal STT_OBJECT-only
    verifier is insufficient. Do not infer addresses from desired output.
    """
    if pic_got is None:
        return
    sections = target["sections"]
    symtab = next(sec for sec in sections if sec["name"] == ".symtab")
    names_section = sections[symtab["link"]]
    names = raw[names_section["offset"]:names_section["offset"] + names_section["size"]]
    recorded = {}
    for off in range(symtab["offset"], symtab["offset"] + symtab["size"], decomp.SYM.size):
        label_offset, address, size, info, _, shindex = decomp.SYM.unpack_from(raw, off)
        recorded.setdefault(decomp.cstr(names, label_offset), []).append(
            (address, size, info & 15, shindex)
        )
    got = int(pic_got, 0)
    mapped_got = relocations.get("_GLOBAL_OFFSET_TABLE_")
    if mapped_got is None or int(mapped_got, 0) != got:
        raise ValueError("PIC GOT does not match explicit original relocation")
    for label, address in relocations.items():
        # Only named original symbols participate in PIC relocation mapping;
        # text section / literal-relative offsets belong to the other gates.
        if label.startswith("."):
            continue
        matches = [r for r in recorded.get(label, [])
                   if r[0] == int(address, 0)]
        if len(matches) != 1:
            raise ValueError("unverified original PIC relocation symbol: " + label)
    got_entries = [r for r in recorded.get("_GLOBAL_OFFSET_TABLE_", [])
                   if r[0] == got and r[2] == 1]
    if len(got_entries) != 1:
        raise ValueError("original PIC GOT symbol is missing or malformed")


def identify_compiler_generated_constructor(symbols, original_name, source_filename):
    """Match GCC 3.3's source-file-keyed _GLOBAL__I_ with a random suffix.

    GCC generates a new six-character temporary suffix on every compile.
    This exception is restricted to exactly one local STT_FUNC matching
    the authenticated original compilation-unit basename.
    """
    if (not isinstance(source_filename, str)
            or not re.fullmatch(r"[A-Za-z0-9_.-]+\.cpp", source_filename)
            or not re.fullmatch(r"_GLOBAL__I_" + re.escape(source_filename)
                                + r"[A-Za-z0-9]{6}", original_name)):
        raise ValueError("invalid compiler-generated constructor provenance")
    pattern = re.compile(r"_GLOBAL__I_.*" + re.escape(source_filename)
                         + r"[A-Za-z0-9]{6}")
    candidates = [(label, entry) for label, entry in symbols
                  if pattern.fullmatch(label) and entry[3] & 15 == 2
                  and entry[3] >> 4 == 0 and entry[4] == 0]
    if len(candidates) != 1:
        raise ValueError("expected one source-file-keyed compiler constructor")
    return candidates[0]


def prepare_named_function(raw, name, reloc_targets, original_address,
                           relocation_objects=None, literal_ranges=None,
                           compiler_generated_unit=None, pic_got=None):
    """Resolve relocations only inside a named function in an ELF32 object."""
    sections, headers = elf_sections(raw)
    symsec = sections[".symtab"][1]
    names = section_bytes(raw, headers[symsec[6]])
    symbols = []
    for pos in range(symsec[4], symsec[4] + symsec[5], decomp.SYM.size):
        entry = decomp.SYM.unpack_from(raw, pos)
        label = decomp.cstr(names, entry[0])
        if entry[5] < len(headers) and entry[3] & 15 == 3:
            label = next((key for key, (index, _) in sections.items()
                          if index == entry[5]), label)
        symbols.append((label, entry))
    if compiler_generated_unit is not None:
        _, entry = identify_compiler_generated_constructor(
            symbols, name, compiler_generated_unit)
    else:
        candidates = [(label, entry) for label, entry in symbols
                      if label == name and entry[3] & 15 == 2 and entry[4] == 0]
        if len(candidates) != 1:
            raise ValueError("expected exactly one defined function symbol: " + name)
        _, entry = candidates[0]
    section_index = entry[5]
    if section_index >= len(headers):
        raise ValueError("function section index out of range")
    section = headers[section_index]
    start, size = entry[1], entry[2]
    if not size or start + size > section[5]:
        raise ValueError("invalid function size or offset")
    code = bytearray(section_bytes(raw, section)[start:start + size])
    count = 0
    relocation_objects = {} if relocation_objects is None else relocation_objects
    literal_ranges = {} if literal_ranges is None else literal_ranges
    for sec in headers:
        if sec[1] != 9 or sec[7] != section_index:  # SHT_REL for this section
            continue
        if sec[9] != 8:
            raise ValueError("unexpected relocation entry size")
        for pos in range(sec[4], sec[4] + sec[5], 8):
            offset, info = struct.unpack_from("<II", raw, pos)
            if not start <= offset < start + size:
                continue
            local = offset - start
            if local + 4 > size:
                raise ValueError("relocation crosses function boundary")
            index, kind = info >> 8, info & 255
            if index >= len(symbols):
                raise ValueError("invalid relocation symbol index")
            label, referenced = symbols[index]
            addend = struct.unpack_from("<i", code, local)[0]
            if kind in (9, 10) and pic_got is None:
                raise ValueError("PIC GOT relocation requires original GOT base")
            if referenced[3] & 15 == 1:
                # Inline methods may emit their static objects as SHN_COMMON
                # instead of ordinary .bss symbols. Such symbols carry an
                # alignment in st_value, not a section-relative address.
                object_mappings = [(key, objects[label]) for key, objects in
                                   relocation_objects.items() if label in objects]
                if len(object_mappings) > 1:
                    raise ValueError("ambiguous mapped original object: " + label)
                if object_mappings:
                    object_section, mapped_address = object_mappings[0]
                    if referenced[5] < len(headers):
                        candidate_section = next((key for key, (number, _) in sections.items()
                                                  if number == referenced[5]), None)
                        if candidate_section != object_section:
                            raise ValueError("candidate object section differs from original")
                    # A direct STT_OBJECT relocation already denotes this
                    # object's base, unlike STT_SECTION + section addend.
                    address = int(mapped_address, 0)
                    value = relocate_word(kind, address, addend, original_address + local, pic_got)
                else:
                    if label not in reloc_targets:
                        raise ValueError("unmapped relocation target: " + label)
                    address = int(reloc_targets[label], 0) + linked_symbol_offset(referenced, len(headers))
                    value = relocate_word(kind, address, addend, original_address + local, pic_got)
            elif label in literal_ranges:
                if kind != 1 or referenced[3] & 15 != 3:
                    raise ValueError("literal range mapping requires absolute section relocation")
                address = resolve_literal_range(literal_ranges[label], addend + referenced[1])
                value = relocate_word(kind, address, 0, original_address + local, pic_got)
            elif label in relocation_objects:
                if kind != 1 or referenced[3] & 15 != 3:
                    raise ValueError("named object rebasing requires an absolute section relocation")
                address = resolve_object_target(symbols, referenced[5],
                                                addend + referenced[1],
                                                relocation_objects[label])
                value = relocate_word(kind, address, 0, original_address + local, pic_got)
            else:
                if label not in reloc_targets:
                    raise ValueError("unmapped relocation target: " + label)
                address = int(reloc_targets[label], 0) + linked_symbol_offset(referenced, len(headers))
                value = relocate_word(kind, address, addend, original_address + local, pic_got)
            struct.pack_into("<I", code, local, value)
            count += 1
    return bytes(code), count


def relocate_word(kind, address, addend, place, pic_got=None):
    if kind == 1:  # R_386_32
        return (address + addend) & 0xffffffff
    if kind in (2, 4, 10):  # R_386_PC32, R_386_PLT32, R_386_GOTPC
        return (address + addend - place) & 0xffffffff
    if kind == 9:  # R_386_GOTOFF
        if pic_got is None:
            raise ValueError("PIC GOTOFF requires original GOT base")
        return (address + addend - pic_got) & 0xffffffff
    raise ValueError("unsupported relocation type %d" % kind)


def compare_string_sections(raw, mapping, target_data, target):
    """Verify the entire emitted literal section at its mapped original address."""
    obj_sections, _ = elf_sections(raw)
    target_rodata = next(s for s in target["sections"] if s["name"] == ".rodata")
    count = 0
    for name, address in mapping.items():
        if not name.startswith(".rodata") or name not in obj_sections:
            continue
        candidate = section_bytes(raw, obj_sections[name][1])
        start = target_rodata["offset"] + int(address, 0) - target_rodata["address"]
        if start < target_rodata["offset"] or start + len(candidate) > target_rodata["offset"] + target_rodata["size"]:
            raise ValueError("mapped literal section outside original .rodata")
        if candidate != target_data[start:start + len(candidate)]:
            raise ValueError("literal section bytes differ at " + address)
        count += len(candidate)
    return count


def resolve_literal_range(ranges, offset):
    """Resolve only through one explicitly authenticated literal range."""
    matches = [item for item in ranges
               if item["offset"] <= offset < item["offset"] + item["size"]]
    if len(matches) != 1:
        raise ValueError("literal relocation is not inside one mapped range")
    item = matches[0]
    return int(item["address"], 0) + offset - item["offset"]


def verify_literal_ranges(object_bytes, target_data, target, mapping, jump_tables=None):
    """Require exact byte coverage of candidate literals, with no guessed layout."""
    if not mapping:
        return 0
    sections, _ = elf_sections(object_bytes)
    target_rodata = next(s for s in target["sections"] if s["name"] == ".rodata")
    count = 0
    for section_name, ranges in mapping.items():
        if (not section_name.startswith(".rodata") or section_name not in sections
                or not isinstance(ranges, list) or not ranges):
            raise ValueError("invalid literal section range mapping")
        candidate = section_bytes(object_bytes, sections[section_name][1])
        table = (jump_tables or {}).get(section_name)
        excluded = [] if table is None else [(table["offset"], table["entries"] * 4)]
        count += validate_literal_ranges(candidate, target_data, target_rodata, ranges,
                                         excluded)
    return count


def validate_literal_ranges(candidate, target_data, target_rodata, ranges, excluded=()):
    """Prove disjoint original-byte coverage outside authenticated table ranges.

    Exclusions are only passed by run() after relocated table verification.
    A section with no exclusions retains the original full-coverage contract.
    """
    covered = bytearray(len(candidate))
    for offset, length in excluded:
        if (type(offset) is not int or type(length) is not int
                or offset < 0 or length <= 0 or offset + length > len(candidate)
                or any(covered[offset:offset + length])):
            raise ValueError("invalid or overlapping jump table range")
        covered[offset:offset + length] = b"\x01" * length
    for item in ranges:
        offset, length = item["offset"], item["size"]
        address = int(item["address"], 0)
        if (not isinstance(offset, int) or not isinstance(length, int)
                or offset < 0 or length <= 0 or offset + length > len(candidate)
                or any(covered[offset:offset + length])):
            raise ValueError("invalid or overlapping literal range")
        start = target_rodata["offset"] + address - target_rodata["address"]
        if (address < target_rodata["address"]
                or start + length > target_rodata["offset"] + target_rodata["size"]):
            raise ValueError("mapped literal range outside original .rodata")
        if candidate[offset:offset + length] != target_data[start:start + length]:
            raise ValueError("mapped literal range bytes differ at " + item["address"])
        covered[offset:offset + length] = b"\x01" * length
    if not all(covered):
        raise ValueError("candidate literal section contains unmapped bytes")
    return len(candidate) - sum(length for _, length in excluded)


def verify_relocated_jump_tables(object_bytes, target_data, target, tables,
                                 function_name, function_address, function_size,
                                 relocated_targets, literal_ranges=None):
    """Authenticate original function-local absolute i386 switch tables.

    GNU as stores section-relative offsets in .rodata and relocates them to
    .text on linking. The raw candidate bytes must not be mistaken for string
    literals or directly compared to the original linked addresses. Resolve
    every table entry from a genuine R_386_32 section relocation, then compare
    all entries to the original ELF. A mixed section explicitly names the
    table offset and leaves the complement to full literal-range verification;
    otherwise the table must occupy the entire section.
    """
    if not tables:
        return 0
    sections, headers = elf_sections(object_bytes)
    symtab = sections.get(".symtab")
    if symtab is None:
        raise ValueError("jump table requires ELF symbol table")
    symbols = []
    symsec = symtab[1]
    names = section_bytes(object_bytes, headers[symsec[6]])
    for position in range(symsec[4], symsec[4] + symsec[5], decomp.SYM.size):
        entry = decomp.SYM.unpack_from(object_bytes, position)
        symbols.append((decomp.cstr(names, entry[0]), entry))
    functions = [entry for label, entry in symbols if
                 label == function_name and (entry[3] & 15) == 2 and entry[4] == 0]
    if len(functions) != 1 or functions[0][2] != function_size:
        raise ValueError("jump table function ownership mismatch")
    function = functions[0]
    original_rodata = next(s for s in target["sections"] if s["name"] == ".rodata")
    total = 0
    for section_name, table in tables.items():
        if (not section_name.startswith(".rodata") or not isinstance(table, dict)
                or section_name not in sections):
            raise ValueError("invalid jump table section/mapping")
        entries = table.get("entries")
        address_text = table.get("address")
        mixed = section_name in (literal_ranges or {})
        table_offset = table.get("offset", 0)
        if (type(entries) is not int or entries < 1 or not isinstance(address_text, str)
                or type(table_offset) is not int or table_offset < 0
                or table_offset % 4 or int(address_text, 0) % 4
                or (mixed and section_name in relocated_targets)
                or (not mixed and (table_offset != 0 or section_name not in relocated_targets
                    or int(address_text, 0) != int(relocated_targets[section_name], 0)))):
            raise ValueError("invalid jump table entry count, offset or original address")
        section_index, sec = sections[section_name]
        section_data = section_bytes(object_bytes, sec)
        end = table_offset + entries * 4
        if end > len(section_data) or (not mixed and end != len(section_data)):
            raise ValueError("jump table has extra or missing candidate data")
        candidate = section_data[table_offset:end]
        relocation_section = sections.get(".rel" + section_name)
        if (relocation_section is None or relocation_section[1][1] != 9
                or relocation_section[1][7] != section_index
                or relocation_section[1][9] != 8):
            raise ValueError("missing or invalid jump table relocation section")
        rel = section_bytes(object_bytes, relocation_section[1])
        original_address = int(address_text, 0)
        original_offset = (original_rodata["offset"] +
                           original_address - original_rodata["address"])
        if (original_address < original_rodata["address"] or
                original_address + len(candidate) >
                original_rodata["address"] + original_rodata["size"]):
            raise ValueError("jump table outside original ELF .rodata")
        if table.get("allow_relocated_literals"):
            rel_by_offset = {}
            for pos in range(0, len(rel), 8):
                offset, info = struct.unpack_from("<II", rel, pos)
                symbol_index, kind = info >> 8, info & 255
                if (offset in rel_by_offset or kind != 1 or symbol_index >= len(symbols)
                        or not (table_offset <= offset < end) or (offset - table_offset) % 4):
                    raise ValueError("invalid relocated literal table entry")
                rel_by_offset[offset] = symbols[symbol_index]
            sec_index_to_name = {idx: name for name, (idx, _) in sections.items()}
            for i in range(entries):
                entry_offset = table_offset + i * 4
                actual = struct.unpack_from("<I", target_data, original_offset + i * 4)[0]
                if entry_offset in rel_by_offset:
                    _, reference = rel_by_offset[entry_offset]
                    addend = struct.unpack_from("<i", candidate, i * 4)[0]
                    if (reference[3] & 15) == 3 and reference[5] == function[5]:
                        offset_from_function = addend + reference[1] - function[1]
                        if not 0 <= offset_from_function < function_size:
                            raise ValueError("jump table destination outside original function")
                        relocated = function_address + offset_from_function
                    elif (reference[3] & 15) == 3 and sec_index_to_name.get(reference[5]) in (literal_ranges or {}):
                        target_sec = sec_index_to_name[reference[5]]
                        relocated = resolve_literal_range(literal_ranges[target_sec], addend + reference[1])
                    else:
                        raise ValueError("unsupported relocation in rodata table")
                    if relocated != actual:
                        raise ValueError("rodata table relocated word mismatch at entry " + str(i))
                else:
                    raw_word = struct.unpack_from("<I", candidate, i * 4)[0]
                    if raw_word != actual:
                        raise ValueError("rodata table raw word mismatch at entry " + str(i))
            total += len(candidate)
            continue
        if len(rel) != 8 * entries:
            raise ValueError("jump table relocation coverage is incomplete")
        for i in range(entries):
            offset, info = struct.unpack_from("<II", rel, i * 8)
            symbol_index, kind = info >> 8, info & 255
            if offset != table_offset + i * 4 or kind != 1 or symbol_index >= len(symbols):
                raise ValueError("jump table relocation is not one R_386_32 per entry")
            _, reference = symbols[symbol_index]
            if (reference[3] & 15) != 3 or reference[5] != function[5]:
                raise ValueError("jump table target is not in function text section")
            addend = struct.unpack_from("<i", candidate, i * 4)[0]
            offset_from_function = addend + reference[1] - function[1]
            if not 0 <= offset_from_function < function_size:
                raise ValueError("jump table destination outside original function")
            relocated = function_address + offset_from_function
            actual = struct.unpack_from("<I", target_data, original_offset + i * 4)[0]
            if relocated != actual:
                raise ValueError("jump table original destination mismatch at entry " +
                                 str(i))
        total += len(candidate)
    return total



def verify_shared_jump_tables(object_bytes, target_data, target, groups,
                              function_name, function_address, literal_ranges=None):
    """Authenticate multiple complete switch tables sharing one ELF section.

    Each table has a canonical original function owner. Require full byte
    coverage and exactly one real R_386_32 relocation per word, including
    tables belonging to neighboring functions rather than the selected one.
    Return range mappings only after all destinations have been verified.
    """
    if not isinstance(groups, dict):
        raise ValueError("invalid shared jump table mappings")
    if not groups:
        return 0, {}
    sections, headers = elf_sections(object_bytes)
    symsec = sections[".symtab"][1]
    names = section_bytes(object_bytes, headers[symsec[6]])
    symbols = []
    for pos in range(symsec[4], symsec[4] + symsec[5], decomp.SYM.size):
        entry = decomp.SYM.unpack_from(object_bytes, pos)
        symbols.append((decomp.cstr(names, entry[0]), entry))
    rodata = next(s for s in target["sections"] if s["name"] == ".rodata")
    ranges = {}
    total = 0
    for name, tables in groups.items():
        if (not name.startswith(".rodata") or name not in sections
                or not isinstance(tables, list) or len(tables) < 2):
            raise ValueError("invalid shared jump table section")
        index, header = sections[name]
        candidate = section_bytes(object_bytes, header)
        relsec = sections.get(".rel" + name)
        if (relsec is None or relsec[1][1] != 9 or relsec[1][7] != index
                or relsec[1][9] != 8 or relsec[1][6] != sections[".symtab"][0]):
            raise ValueError("invalid shared jump table relocation section")
        relocations = section_bytes(object_bytes, relsec[1])
        if len(relocations) % 8:
            raise ValueError("invalid shared jump table relocation size")
        rel = {}
        for offset, info in struct.iter_unpack("<II", relocations):
            if offset in rel:
                raise ValueError("duplicate shared jump table relocation")
            rel[offset] = info
        covered = bytearray(len(candidate))
        mapped = []
        original_spans = []
        selected = False
        for table in tables:
            if not isinstance(table, dict):
                raise ValueError("invalid shared jump table record")
            offset, count = table.get("offset"), table.get("entries")
            owner = table.get("function")
            if (type(offset) is not int or type(count) is not int
                    or offset < 0 or offset % 4 or count < 1
                    or not isinstance(owner, str)
                    or not isinstance(table.get("function_address"), str)
                    or not isinstance(table.get("address"), str)):
                raise ValueError("invalid shared jump table record")
            address = int(table["address"], 0)
            owner_address = int(table["function_address"], 0)
            end = offset + count * 4
            if end > len(candidate) or any(covered[offset:end]):
                raise ValueError("invalid or overlapping shared jump table range")
            if (address % 4 or address < rodata["address"]
                    or address + count * 4 > rodata["address"] + rodata["size"]
                    or any(address < hi and lo < address + count * 4
                           for lo, hi in original_spans)):
                raise ValueError("invalid or overlapping original shared jump table")
            original_spans.append((address, address + count * 4))
            originals = [f for f in target["functions"]
                         if f["name"] == owner and f["address"] == owner_address]
            actuals = [e for n, e in symbols
                       if n == owner and e[3] & 15 == 2 and e[4] == 0
                       and 0 < e[5] < len(headers)]
            if (len(originals) != 1 or len(actuals) != 1
                    or actuals[0][2] != originals[0]["size"]):
                raise ValueError("shared jump table function ownership mismatch")
            function = actuals[0]
            if owner == function_name and owner_address == function_address:
                selected = True
            original_offset = rodata["offset"] + address - rodata["address"]
            sec_index_to_name = {idx: sname for sname, (idx, _) in sections.items()}
            allow_literals = bool(table.get("allow_relocated_literals"))
            for i in range(count):
                pos = offset + i * 4
                expected = struct.unpack_from("<I", target_data, original_offset + i * 4)[0]
                info = rel.pop(pos, None)
                if allow_literals:
                    if info is None:
                        raw_word = struct.unpack_from("<I", candidate, pos)[0]
                        if raw_word != expected:
                            raise ValueError("shared rodata table raw word mismatch")
                        continue
                    if info & 255 != 1 or info >> 8 >= len(symbols):
                        raise ValueError("shared jump table requires one R_386_32 per entry")
                    reference = symbols[info >> 8][1]
                    addend = struct.unpack_from("<i", candidate, pos)[0]
                    if reference[3] & 15 == 3 and reference[5] == function[5]:
                        relative = addend + reference[1] - function[1]
                        if not 0 <= relative < function[2]:
                            raise ValueError("shared jump table destination outside function")
                        if owner_address + relative != expected:
                            raise ValueError("shared jump table original destination mismatch")
                    elif (reference[3] & 15 == 3
                          and sec_index_to_name.get(reference[5]) in (literal_ranges or {})):
                        target_sec = sec_index_to_name[reference[5]]
                        relocated = resolve_literal_range(literal_ranges[target_sec], addend + reference[1])
                        if relocated != expected:
                            raise ValueError("shared rodata table relocated word mismatch")
                    else:
                        raise ValueError("unsupported relocation in shared rodata table")
                    continue
                if info is None or info & 255 != 1 or info >> 8 >= len(symbols):
                    raise ValueError("shared jump table requires one R_386_32 per entry")
                reference = symbols[info >> 8][1]
                if reference[3] & 15 != 3 or reference[5] != function[5]:
                    raise ValueError("shared jump table target has wrong function owner")
                relative = struct.unpack_from("<i", candidate, pos)[0] + reference[1] - function[1]
                if not 0 <= relative < function[2]:
                    raise ValueError("shared jump table destination outside function")
                if owner_address + relative != expected:
                    raise ValueError("shared jump table original destination mismatch")
            covered[offset:end] = b"\x01" * (end - offset)
            mapped.append({"offset": offset, "size": end - offset, "address": table["address"]})
        if rel or not all(covered):
            raise ValueError("shared jump table section coverage is incomplete")
        if not selected:
            raise ValueError("shared jump table has no selected function owner")
        ranges[name] = mapped
        total += len(candidate)
    return total, ranges


def compare(candidate, original):
    if len(candidate) != len(original):
        raise ValueError("function lengths differ: %d vs %d" % (len(candidate), len(original)))
    positions = [i for i, (a, b) in enumerate(zip(candidate, original)) if a != b]
    return {"length": len(original), "exact_bytes": len(original) - len(positions),
            "exact": not positions, "different_offsets": positions}


def run(object_path, config_path=CONFIG):
    config = json.loads(Path(config_path).read_text())
    data, target = decomp.load()
    original_address = int(config["address"], 0)
    original_size = config["size"]
    named = [s for s in target["functions"] if s["name"] == config["function"]
             and s["address"] == original_address and s["size"] == original_size]
    if len(named) != 1:
        raise ValueError("configured function does not match canonical VUC symbols")
    src = next(x for x in target["sections"] if x["name"] == ".text")
    start = src["offset"] + original_address - src["address"]
    if original_address < src["address"] or start + original_size > src["offset"] + src["size"]:
        raise ValueError("original function outside .text")
    original = data[start:start + original_size]
    if ("compiler_generated_unit" in config
            and Path(config["source"]).name != config["compiler_generated_unit"]):
        raise ValueError("compiler-generated constructor source file mismatch")
    object_bytes = Path(object_path).read_bytes()
    literal_ranges = config.get("relocation_literals", {})
    jump_tables = config.get("relocation_jump_tables", {})
    if not isinstance(jump_tables, dict):
        raise ValueError("invalid jump table mappings")
    mixed_tables = {section: table for section, table in jump_tables.items()
                    if section in literal_ranges}
    for table in mixed_tables.values():
        if (not isinstance(table, dict) or type(table.get("offset")) is not int
                or type(table.get("entries")) is not int):
            raise ValueError("mixed jump table requires explicit offset and entry count")
    if any(section in config["relocations"] for section in literal_ranges):
        raise ValueError("ambiguous whole-section and range literal mappings")
    literal_relocations = {key: value for key, value in config["relocations"].items()
                           if key not in jump_tables}
    literal_count = compare_string_sections(object_bytes, literal_relocations, data, target)
    jump_count = verify_relocated_jump_tables(
        object_bytes, data, target, jump_tables, config["function"],
        original_address, original_size, config["relocations"], literal_ranges)
    literal_count += verify_literal_ranges(object_bytes, data, target, literal_ranges,
                                           mixed_tables)
    # Resolve mixed section references only after both the relocated table and
    # every remaining byte of the section have independently been checked.
    resolved_ranges = dict(literal_ranges)
    for section, table in mixed_tables.items():
        resolved_ranges[section] = [*literal_ranges[section],
                                    {"offset": table["offset"],
                                     "size": table["entries"] * 4,
                                     "address": table["address"]}]
    shared_tables = config.get("relocation_shared_jump_tables", {})
    if not isinstance(shared_tables, dict):
        raise ValueError("invalid shared jump table mappings")
    if set(shared_tables) & (set(config["relocations"]) | set(resolved_ranges) | set(jump_tables)):
        raise ValueError("ambiguous shared jump table mapping")
    shared_count, shared_ranges = verify_shared_jump_tables(
        object_bytes, data, target, shared_tables, config["function"], original_address, resolved_ranges)
    jump_count += shared_count
    resolved_ranges.update(shared_ranges)
    verified_reference_objects = config.get("verified_reference_objects", {})
    verify_original_objects(data, target, verified_reference_objects)
    for objects in verified_reference_objects.values():
        for symbol, address in objects.items():
            if config["relocations"].get(symbol) != address:
                raise ValueError("verified original object relocation mismatch: " + symbol)
    object_map = config.get("relocation_objects", {})
    verify_original_objects(data, target, object_map)
    got = config.get("pic_got")
    verify_original_pic_symbols(data, target, got, config["relocations"])
    candidate, reloc_count = prepare_named_function(object_bytes, config["function"],
                                                    config["relocations"], original_address,
                                                    object_map, resolved_ranges,
                                                    config.get("compiler_generated_unit"),
                                                    None if got is None else int(got, 0))
    result = compare(candidate, original)
    if "protected_structure" in config:
        structure_spec = importlib.util.spec_from_file_location(
            "vuc_match_structure", ROOT / "vuc/scripts/match_structure.py")
        structure = importlib.util.module_from_spec(structure_spec)
        structure_spec.loader.exec_module(structure)
        # Importing this module by file location is supported by the other
        # comparison tools, so pass the ELF helpers explicitly.
        class ELFHelpers:
            elf_sections = staticmethod(elf_sections)
            section_bytes = staticmethod(section_bytes)
        ELFHelpers.decomp = decomp
        result["verified_structure"] = structure.verify(
            object_bytes, config["function"], original, candidate,
            original_address, data, target, config["protected_structure"], ELFHelpers)
    result["relocations"] = reloc_count
    result["verified_literal_bytes"] = literal_count
    result["verified_jump_table_bytes"] = jump_count
    result["compiler_object"] = str(object_path)
    result["function"] = config["function"]
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--object", required=True)
    parser.add_argument("--config", default=str(CONFIG), help="function/relocation manifest")
    args = parser.parse_args()
    result = run(args.object, args.config)
    print(json.dumps(result, indent=2))
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, ValueError, KeyError, struct.error) as exc:
        print("match-probe:", exc, file=sys.stderr)
        sys.exit(1)
