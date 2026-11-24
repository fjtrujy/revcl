#!/usr/bin/env python3
"""Test statement-kind frequency and loop layout, not artificial padding."""
import importlib.util
import itertools
import json
from pathlib import Path
import re
import subprocess

VUC = Path(__file__).resolve().parents[1]
OUT = Path('/tmp/vuc-canonize-stmt-branch-nov24')
OUT.mkdir(exist_ok=True)
spec = importlib.util.spec_from_file_location('match', VUC/'scripts/match_probe.py')
m = importlib.util.module_from_spec(spec)
spec.loader.exec_module(m)
base = (VUC/'probes/CanonizeStmtPartialNov24.cpp').read_text()
config = json.loads((VUC/'config/canonize_stmt_partial_nov24.json').read_text())
manifest = OUT/'manifest.json'
manifest.write_text(json.dumps(config))
rows = []
for kind, expected, extra in itertools.product([3, 4, 5], [0, 1], [[], ['-falign-jumps=4'], ['-falign-jumps=8'], ['-falign-jumps=1', '-falign-labels=16']]):
    predicate = f'stmt->kind == {kind}'
    code = base.replace(predicate, f'__builtin_expect({predicate}, {expected})')
    key = f'kind{kind}-expect{expected}-flags{len(rows)}'
    source = OUT/(key+'.cpp')
    source.write_text(code)
    obj = OUT/(key+'.o')
    flags = ['-O2', '-frename-registers', *extra]
    subprocess.run(['/tmp/vuc-binutils215/g++-jan25-as215', *flags, '-I', str(VUC/'probes'), '-c', str(source), '-o', str(obj)], check=True, capture_output=True)
    nm = subprocess.check_output(['nm','-S',str(obj)], text=True)
    size = int(re.search(r'^\w+ (\w+) T '+config['function'], nm, re.M)[1], 16)
    row = dict(key=key, flags=flags, size=size)
    if size == 608:
        try:
            score = m.run(obj, manifest)
            row.update(matched=score['exact_bytes'], relocations=score['relocations'], literal_bytes=score['verified_literal_bytes'])
        except ValueError as e:
            row['error'] = str(e)
    rows.append(row)
    print(row, flush=True)
(OUT/'results.json').write_text(json.dumps(rows, indent=2))
