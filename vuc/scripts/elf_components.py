#!/usr/bin/env python3
"""Disjoint reference ELF byte inventory; no reconstructed-binary claims.

Named .text extents, generated initialization, data, unwind, linker
structures and non-section bytes are deliberately separate. BSS is virtual
storage, not file bytes. Templates and other compiler-emitted named bodies
remain in the named-function group unless explicitly classified.
"""
import argparse
import csv
import json
from pathlib import Path

import decomp
from original_link_layout import subtract_intervals

ROOT = decomp.ROOT
UNWIND = {'.eh_frame', '.eh_frame_hdr', '.gcc_except_table'}
DATA = {'.rodata', '.data'}
INIT = {'.ctors', '.dtors', '.jcr'}
METADATA = {'.comment', '.symtab', '.strtab', '.shstrtab'}


def inventory(raw, info, functions):
    groups = {}
    def add(name, size):
        groups[name] = groups.get(name, 0) + size
    text = next(s for s in info['sections'] if s['name'] == '.text')
    original = {(s['name'], s['address']): s['size'] for s in info['functions']}
    seen = set()
    covered = []
    counts = {}
    for row in functions:
        address = int(row['address'], 0)
        size = int(row['size'])
        key = (row['symbol'], address)
        if key in seen or original.get(key) != int(row['elf_size']):
            raise ValueError('noncanonical or duplicate function: ' + str(key))
        if original[key] and size != original[key]:
            raise ValueError('changed named function extent: ' + str(key))
        if not original[key] and row['status'] != 'RUNTIME_EXACT':
            raise ValueError('unverified zero-size extent: ' + str(key))
        seen.add(key)
        if not text['address'] <= address < address + size <= text['address'] + text['size']:
            raise ValueError('function extent outside .text')
        covered.append((address, address + size))
        symbol = row['symbol']
        if row['status'] == 'RUNTIME_EXACT' or symbol in ('__libc_csu_init', '__libc_csu_fini'):
            group = 'runtime_text'
        elif symbol.startswith(('_GLOBAL__I', '__tcf_', '_Z41__static_initialization')):
            group = 'generated_init_cleanup_text'
        else:
            group = 'other_named_text'
        counts[group] = counts.get(group, 0) + 1
        add(group, size)
    if seen != set(original):
        raise ValueError('incomplete named text inventory')
    for left, right in zip(sorted(covered), sorted(covered)[1:]):
        if left[1] > right[0]:
            raise ValueError('overlapping named text extents')
    gaps = subtract_intervals(text['address'], text['address'] + text['size'], covered)
    add('text_outside_named_extents', sum(g['size'] for g in gaps))
    sections = []
    file_ranges = []
    bss = 0
    for s in info['sections']:
        name, size = s['name'], s['size']
        if s['type'] == 8:  # SHT_NOBITS
            bss += size
            continue
        if not size:
            continue
        start = s['offset']
        if start < 0 or start + size > len(raw):
            raise ValueError('section outside original file: ' + name)
        file_ranges.append((start, start + size))
        if name == '.text':
            group = 'text (split into named extents and gaps above)'
        elif name in UNWIND:
            group = 'unwind_exception_tables'
        elif name in DATA:
            group = 'initialized_readonly_data'
        elif name in INIT:
            group = 'constructor_destructor_tables'
        elif name in METADATA or name.startswith('.debug_'):
            group = 'symbol_debug_comment_metadata'
        else:
            group = 'linker_dynamic_runtime_sections'
        if name != '.text':
            add(group, size)
        sections.append(dict(name=name, file_bytes=size, category=group))
    for left, right in zip(sorted(file_ranges), sorted(file_ranges)[1:]):
        if left[1] > right[0]:
            raise ValueError('overlapping file-backed sections')
    holes = subtract_intervals(0, len(raw), file_ranges)
    add('headers_and_nonsection_bytes', sum(g['size'] for g in holes))
    if sum(groups.values()) != len(raw):
        raise ValueError('component totals do not account for the original file')
    return dict(scope='original_file_components_only', original_sha256=info['sha256'],
                file_bytes=len(raw), file_byte_categories=groups,
                named_text_counts=counts, nobits_virtual_bytes=bss,
                sections=sections, nonsection_ranges=holes,
                whole_binary_score=None)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--summary', action='store_true')
    args = parser.parse_args()
    raw, info = decomp.load()
    with (ROOT / 'vuc/config/function_status.tsv').open() as source:
        result = inventory(raw, info, csv.DictReader(source, delimiter='\t'))
    if args.summary:
        result.pop('sections')
        result.pop('nonsection_ranges')
    print(json.dumps(result, indent=2))


if __name__ == '__main__':
    main()
