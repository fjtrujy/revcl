#!/usr/bin/env python3
"""Regenerate the original parser's numeric grammar tables using Bison 1.35.

This authenticates parser data, not the semantic actions or function body.
The reconstructed grammar contains no copied numeric table arrays.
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

import decomp

GRAMMAR = decomp.ROOT / "vuc/probes/ScriptGrammarRecoveredNov26.y"
TABLES = {
    "yytranslate": "b", "yyprhs": "h", "yyrhs": "h", "yyrline": "h",
    "yyr1": "h", "yyr2": "h", "yydefact": "h", "yydefgoto": "h",
    "yypact": "h", "yypgoto": "h", "yytable": "h", "yycheck": "h",
}


def original_symbol_bytes(raw, info, name):
    matches = [s for s in info["symbols"] if s["name"] == name and
               s["section"] == ".rodata" and s["type"] == 1]
    if len(matches) != 1:
        raise ValueError("expected one original table: " + name)
    sym = matches[0]
    ro = next(s for s in info["sections"] if s["name"] == ".rodata")
    offset = sym["address"] - ro["address"]
    if not 0 <= offset <= offset + sym["size"] <= ro["size"]:
        raise ValueError("table outside original read-only section")
    start = ro["offset"] + offset
    return sym, raw[start:start + sym["size"]]


def generated_values(source, name):
    match = re.search(r"\b" + re.escape(name) + r"\[\]\s*=\s*\{(.*?)\}", source, re.S)
    if not match:
        raise ValueError("missing generated table: " + name)
    return [int(v) for v in re.findall(r"-?\d+", match[1])]


def verify(source, raw, info):
    results = []
    for name, kind in TABLES.items():
        symbol, expected = original_symbol_bytes(raw, info, name)
        vals = generated_values(source, name)
        candidate = struct.pack("<" + kind * len(vals), *vals)
        if candidate != expected:
            raise ValueError("generated parser table differs: " + name)
        results.append({"symbol": name, "address": hex(symbol["address"]),
                        "size": len(candidate), "sha256": hashlib.sha256(candidate).hexdigest()})
    # yytname is a linked pointer table. Authenticate the actual strings rather
    # than comparing host addresses or treating pointer values as literal bytes.
    symbol, pointers = original_symbol_bytes(raw, info, "yytname")
    ro = next(s for s in info["sections"] if s["name"] == ".rodata")
    expected_names = []
    for (address,) in struct.iter_unpack("<I", pointers):
        if not address:
            continue
        offset = address - ro["address"]
        if not 0 <= offset < ro["size"]:
            raise ValueError("yytname points outside original .rodata")
        expected_names.append(decomp.cstr(raw, ro["offset"] + offset))
    names_match = re.search(r"\byytname\[\]\s*=\s*\{(.*?)\}", source, re.S)
    if not names_match:
        raise ValueError("missing generated symbol name table")
    names = [json.loads(s) for s in re.findall(r'"(?:[^"\\]|\\.)*"', names_match[1])]
    if names != expected_names:
        raise ValueError("generated symbol names differ from original")
    return {"scope": "parser_grammar_data_not_function_match",
            "original_sha256": decomp.CANONICAL_SHA256,
            "grammar_sha256": hashlib.sha256(GRAMMAR.read_bytes()).hexdigest(),
            "generator": "GNU Bison 1.35", "rules": len(generated_values(source, "yyr1")) - 1,
            "states": len(generated_values(source, "yypact")),
            "user_tokens": sum(1 for n in set(generated_values(source, "yytranslate")) if n > 2),
            "named_symbols": len(names), "numeric_table_bytes": sum(r["size"] for r in results),
            "verified_tables": results}


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--bison-root", type=Path, default=Path.home()/".cache/vuc-toolchain/bison135/root")
    ap.add_argument("--out", type=Path)
    args = ap.parse_args()
    bison = args.bison_root / "usr/bin/bison"
    version = subprocess.check_output([str(bison), "--version"], text=True)
    if version.splitlines()[0] != "bison (GNU Bison) 1.35":
        raise ValueError("expected Bison 1.35")
    env = dict(os.environ, BISON_SIMPLE=str(args.bison_root / "usr/share/bison/bison.simple"),
               BISON_HAIRY=str(args.bison_root / "usr/share/bison/bison.hairy"))
    with tempfile.TemporaryDirectory() as td:
        output = Path(td)/"script.c"
        subprocess.run([str(bison), "-d", "-v", "-p", "script_", "-o", str(output), str(GRAMMAR)],
                       env=env, check=True)
        raw, info = decomp.load()
        result = verify(output.read_text(), raw, info)
    print(json.dumps(result, indent=2))
    if args.out:
        args.out.write_text(json.dumps(result, indent=2)+"\n")


if __name__ == "__main__":
    main()
