#!/usr/bin/env python3
"""Audit actual period CRT, versioned library imports and independent link fixture.

This never credits a fixture as reconstructed VUC. The existing per-function
matcher is reused for the independently recovered glibc CSU object.
"""
import argparse
import json
from pathlib import Path
import re
import subprocess
import tempfile

import decomp
import match_probe as match
import recover_period_link_inputs as inputs
import recover_runtime_functions as runtime


def dynamic_symbols(path):
    output = subprocess.check_output(['readelf', '-W', '--dyn-syms', str(path)], text=True)
    for line in output.splitlines():
        entry = re.match(r'\s*\d+:\s+[0-9a-f]+\s+(\d+)\s+(\w+)\s+\w+\s+\w+\s+(\w+)\s+(\S+)', line)
        if entry:
            yield (entry[4].replace('@@', '@'), int(entry[1]), entry[2], entry[3])


def import_sizes(reference, libraries):
    index = {}
    for library in libraries:
        for name, size, kind, section in dynamic_symbols(library):
            if section != 'UND':
                index.setdefault(name, set()).add((size, kind))
    rows = []
    for name, size, kind, _ in dynamic_symbols(reference):
        if '@' in name:
            rows.append(dict(symbol=name, size=size, type=kind,
                             exact=(size, kind) in index.get(name, set())))
    return rows


def needed(path):
    output = subprocess.check_output(['readelf', '-d', str(path)], text=True)
    return re.findall(r'\(NEEDED\).*?\[([^]]+)\]', output)


def audit(root, smoke):
    inputs.recover(root, json.loads(inputs.CONFIG.read_text()))
    original, info = decomp.load()
    runtime_rows = []
    gcc = root / 'usr/lib/gcc-lib/i486-linux/3.3.3'
    with tempfile.TemporaryDirectory() as td:
        work = Path(td)
        reference = work / 'reference.elf'
        reference.write_bytes(original)
        for row in json.loads(runtime.CONFIG.read_text()):
            name = row['object']
            if name == 'compiler-generated':
                continue
            directory = gcc if name.startswith(('crtbegin', 'crtend')) else root / 'usr/lib'
            runtime_rows.append(runtime.verify_crt((directory / name).read_bytes(), original, row))
        csu = work / 'elf-init.oS'
        csu.write_bytes(subprocess.check_output(['ar', 'p', str(root / 'usr/lib/libc_nonshared.a'), 'elf-init.oS']))
        for name in ('init', 'fini'):
            config = json.loads((decomp.CONFIG / f'libc_csu_{name}_pic_probe.json').read_text())
            config['relocations']['__i686.get_pc_thunk.bx'] = '0x08072020'
            cfg = work / f'{name}.json'
            cfg.write_text(json.dumps(config))
            result = match.run(csu, cfg)
            if not result['exact']:
                raise ValueError('archived CSU function differs: ' + name)
            runtime_rows.append(dict(symbol=config['function'], size=result['length'],
                                     exact_bytes=result['exact_bytes'], relocations=result['relocations']))
        thunk_row = next(row for row in json.loads(runtime.CONFIG.read_text())
                         if row['symbol'] == '__i686.get_pc_thunk.bx')
        sections, _ = match.elf_sections(csu.read_bytes())
        thunk = match.section_bytes(csu.read_bytes(), sections['.gnu.linkonce.t.__i686.get_pc_thunk.bx'][1])
        _, expected, _ = runtime.bounded_body(original, thunk_row['symbol'], thunk_row['size'], 0xc3, True)
        if thunk != expected:
            raise ValueError('archived CSU thunk differs')
        runtime_rows.append(dict(symbol=thunk_row['symbol'], size=len(thunk), exact_bytes=len(thunk), relocations=0))
        libraries = [root / name for name in ('usr/lib/libstdc++.so.5.0.5', 'lib/libc-2.3.2.so',
                                              'lib/libm-2.3.2.so', 'lib/libgcc_s.so.1')]
        imports = import_sizes(reference, libraries)
        if len(imports) != 81 or not all(row['exact'] for row in imports):
            raise ValueError('period libraries do not reproduce all versioned import sizes/types')
        dependencies = needed(smoke)
        if dependencies != needed(reference):
            raise ValueError('smoke dependency order differs')
        data = smoke.read_bytes()
        sections, _ = match.elf_sections(data)
        debug = []
        for section in info['sections']:
            name = section['name']
            if not name.startswith('.debug_'):
                continue
            expected = original[section['offset']:section['offset']+section['size']]
            actual = match.section_bytes(data, sections[name][1])
            debug.append(dict(section=name, original_size=len(expected), fixture_size=len(actual),
                              same_offset_bytes=sum(a == b for a, b in zip(expected, actual)),
                              exact=expected == actual))
        if any(row['original_size'] != row['fixture_size'] for row in debug):
            raise ValueError('CRT DWARF section extent differs')
    return dict(scope='period_link_inputs_and_independent_fixture_not_vuc_rebuild',
                runtime=runtime_rows, runtime_exact_bytes=sum(r['exact_bytes'] for r in runtime_rows),
                versioned_imports=imports, dependencies=dependencies,
                fixture_debug_sections=debug, whole_binary_score=None)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--root', required=True, type=Path)
    ap.add_argument('--fixture', required=True, type=Path)
    ap.add_argument('--out', type=Path)
    args = ap.parse_args()
    result = audit(args.root, args.fixture)
    report = json.dumps(result, indent=2) + '\n'
    if args.out:
        args.out.write_text(report)
    print('Archived runtime:', result['runtime_exact_bytes'], 'verified instruction bytes')
    print('Versioned imports:', len(result['versioned_imports']), 'sizes/types/versions verified')
    print('Fixture debug:', result['fixture_debug_sections'])
    print('Whole VUC ELF score: UNAVAILABLE')


if __name__ == '__main__':
    main()
