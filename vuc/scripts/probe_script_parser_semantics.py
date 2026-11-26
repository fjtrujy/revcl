#!/usr/bin/env python3
"""Compile the provisional semantic grammar without assigning instruction-byte credit."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

import decomp
import verify_script_grammar

GRAMMAR = decomp.ROOT / "vuc/probes/ScriptGrammarSemanticNov26.y"
NODES = GRAMMAR.with_name("ScriptParserSemanticNodesNov26.h")
SYMBOL = "_Z12script_parsev"
FLAGS = ["-O2", "-frename-registers"]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", required=True)
    parser.add_argument("--bison-root", type=Path,
                        default=Path.home()/".cache/vuc-toolchain/bison135/root")
    args = parser.parse_args()
    bison = args.bison_root / "usr/bin/bison"
    if subprocess.check_output([str(bison), "--version"], text=True).splitlines()[0] != "bison (GNU Bison) 1.35":
        raise ValueError("expected Bison 1.35")
    env = dict(os.environ, BISON_SIMPLE=str(args.bison_root/"usr/share/bison/bison.simple"),
               BISON_HAIRY=str(args.bison_root/"usr/share/bison/bison.hairy"))
    raw, info = decomp.load()
    original = next(s for s in info["symbols"] if s["name"] == SYMBOL)
    with tempfile.TemporaryDirectory() as td:
        src, obj = Path(td)/"script.cpp", Path(td)/"script.o"
        subprocess.run([str(bison), "-p", "script_", "-d", "-v", "-o", str(src), str(GRAMMAR)],
                       env=env, check=True)
        verified = verify_script_grammar.verify(src.read_text(), raw, info)
        subprocess.run([args.compiler, *FLAGS, "-I", str(GRAMMAR.parent), "-c", str(src), "-o", str(obj)],
                       check=True)
        nm = subprocess.check_output(["nm", "-S", str(obj)], text=True)
        match = re.search(r"^([0-9a-f]+) ([0-9a-f]+) [Tt] " + SYMBOL + r"$", nm, re.M)
        if not match:
            raise ValueError("missing generated parser symbol")
        result = {
            "scope": "experimental_parser_extent_not_instruction_match",
            "grammar_sha256": hashlib.sha256(GRAMMAR.read_bytes()).hexdigest(),
            "nodes_sha256": hashlib.sha256(NODES.read_bytes()).hexdigest(),
            "compiler": args.compiler, "flags": FLAGS,
            "rules": verified["rules"], "states": verified["states"],
            "verified_numeric_table_bytes": verified["numeric_table_bytes"],
            "verified_symbol_names": verified["named_symbols"],
            "original_size": original["size"],
            "candidate_size": int(match[2], 16),
        }
        print(json.dumps(result, indent=2))


if __name__ == "__main__":
    main()
