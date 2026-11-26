#!/usr/bin/env python3
"""Compile the provisional semantic grammar without assigning instruction-byte credit."""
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
import match_probe
import verify_script_grammar

GRAMMAR = decomp.ROOT / "vuc/probes/ScriptGrammarSemanticNov26.y"
NODES = GRAMMAR.with_name("ScriptParserSemanticNodesNov26.h")
SYMBOL = "_Z12script_parsev"
FLAGS = ["-O2", "-frename-registers"]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", required=True)
    parser.add_argument("--reduction-owner", action="store_true",
                        help="compile the original-extent reduction ownership probe")
    parser.add_argument("--bison-root", type=Path,
                        default=Path.home()/".cache/vuc-toolchain/bison135/root")
    args = parser.parse_args()
    grammar = GRAMMAR.with_name("ScriptGrammarReductionOwnerNov26.y") if args.reduction_owner else GRAMMAR
    nodes = NODES.with_name("ScriptParserReductionNodesNov26.h") if args.reduction_owner else NODES
    bison = args.bison_root / "usr/bin/bison"
    if subprocess.check_output([str(bison), "--version"], text=True).splitlines()[0] != "bison (GNU Bison) 1.35":
        raise ValueError("expected Bison 1.35")
    env = dict(os.environ, BISON_SIMPLE=str(args.bison_root/"usr/share/bison/bison.simple"),
               BISON_HAIRY=str(args.bison_root/"usr/share/bison/bison.hairy"))
    raw, info = decomp.load()
    original = next(s for s in info["symbols"] if s["name"] == SYMBOL)
    with tempfile.TemporaryDirectory() as td:
        src, obj = Path(td)/"script.cpp", Path(td)/"script.o"
        subprocess.run([str(bison), "-p", "script_", "-d", "-v", "-o", str(src), str(grammar)],
                       env=env, check=True)
        verified = verify_script_grammar.verify(src.read_text(), raw, info)
        subprocess.run([args.compiler, *FLAGS, "-I", str(grammar.parent), "-c", str(src), "-o", str(obj)],
                       check=True)
        nm = subprocess.check_output(["nm", "-S", str(obj)], text=True)
        match = re.search(r"^([0-9a-f]+) ([0-9a-f]+) [Tt] " + SYMBOL + r"$", nm, re.M)
        if not match:
            raise ValueError("missing generated parser symbol")
        # The switch table is a relocated array of 90 code destinations.
        # Compare actual function-relative offsets only, not masked byte credit.
        original_ro = next(s for s in info["sections"] if s["name"] == ".rodata")
        original_table = struct.unpack_from("<90I", raw, original_ro["offset"] + 0x80733e0 - original_ro["address"])
        candidate_raw = obj.read_bytes()
        sections, _ = match_probe.elf_sections(candidate_raw)
        table = match_probe.section_bytes(candidate_raw, sections[".rodata"][1])
        rel_table = match_probe.section_bytes(candidate_raw, sections[".rel.rodata"][1])
        rel_entries = dict(struct.iter_unpack("<II", rel_table))
        if any(rel_entries.get(i * 4, 0) & 0xff != 1 for i in range(90)):
            raise ValueError("missing absolute switch-table relocations")
        candidate_table = struct.unpack_from("<90I", table)
        diffs = [(c - int(match[1], 16)) - (o - original["address"]) for c, o in zip(candidate_table, original_table)]
        relocations = subprocess.check_output(["objdump", "-r", str(obj)], text=True)
        result = {
            "scope": "experimental_parser_extent_not_instruction_match",
            "grammar_sha256": hashlib.sha256(grammar.read_bytes()).hexdigest(),
            "nodes_sha256": hashlib.sha256(nodes.read_bytes()).hexdigest(),
            "compiler": args.compiler, "flags": FLAGS,
            "rules": verified["rules"], "states": verified["states"],
            "verified_numeric_table_bytes": verified["numeric_table_bytes"],
            "verified_symbol_names": verified["named_symbols"],
            "original_size": original["size"],
            "candidate_size": int(match[2], 16),
            "diagnostic_switch_entries_equal": sum(d == 0 for d in diffs),
            "diagnostic_switch_entries_total": len(diffs),
            "diagnostic_switch_offset_differences": diffs,
            "diagnostic_delete_relocations": len(re.findall(r"R_386_PC32\s+_ZdlPv\b", relocations)),
            "diagnostic_ast_allocation_relocations": len(re.findall(r"R_386_PC32\s+_ZN7ASTNodenwEj\b", relocations)),
        }
        print(json.dumps(result, indent=2))


if __name__ == "__main__":
    main()
