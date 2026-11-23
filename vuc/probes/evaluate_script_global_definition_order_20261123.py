#!/usr/bin/env python3
"""Reorder the authentic currFileName definition around real VUC compiler methods.

The prior script-unit permutation test always defined currFileName first.
A genuine global definition may instead come later after its declaration;
this tests its impact on GCC 3.3 register allocation in script_error.
Original string literals remain authenticated independently by ELF address.
"""
from pathlib import Path
import importlib.util
import json
import subprocess

VUC = Path(__file__).resolve().parents[1]
OUT = Path("/tmp/vuc-script-global-definition-order-20261123")
OUT.mkdir(exist_ok=True)
init = (VUC / "src/CurrFileInitialization.cpp").read_text()
lexer = (VUC / "src/ScriptLexer.cpp").read_text()
main = (VUC / "src/Main.cpp").read_text()
compiler = (VUC / "src/VucCompilerUnit.cpp").read_text()
error = compiler[compiler.index("// This diagnostic"):compiler.index('#include "Main.cpp"')]
methods = [lexer, error, main]
header = ("#include <iostream>\n"
          "extern char *currFileName;\n"
          "extern bool error;\n"
          "extern int script_line;\n")
spec = importlib.util.spec_from_file_location("probe", VUC / "scripts/match_probe.py")
m = importlib.util.module_from_spec(spec)
spec.loader.exec_module(m)
original = json.loads((VUC / "config/script_error_probe.json").read_text())
literals = original["relocation_literals"][".rodata"]
assert [(x["offset"], x["size"]) for x in literals] == [(0,1),(1,2),(3,3)]
flags = {
    "baseline": ["-O2", "-frename-registers", "-falign-jumps=1"],
    "plain": ["-O2", "-falign-jumps=1"],
    "cxa": ["-O2", "-frename-registers", "-falign-jumps=1", "-fuse-cxa-atexit"],
}
rows = []
for pos in range(4):
    sequence = methods[:pos] + [init] + methods[pos:]
    source = OUT / ("init-" + str(pos) + ".cpp")
    source.write_text(header + "\n".join(sequence))
    cfg = dict(original)
    cfg["relocation_literals"] = dict(original["relocation_literals"])
    # When the initializer follows only script_lex, the NUL literal still
    # precedes the diagnostics. It moves after them at positions 2 and 3.
    if pos >= 2:
        cfg["relocation_literals"][".rodata"] = [
            {"offset":0,"size":2,"address":literals[1]["address"]},
            {"offset":2,"size":3,"address":literals[2]["address"]},
            {"offset":5,"size":1,"address":literals[0]["address"]},
        ]
    config = OUT / ("init-" + str(pos) + "-config.json")
    config.write_text(json.dumps(cfg, indent=2) + "\n")
    for name, options in flags.items():
        for snapshot in ("jan25", "dec06"):
            obj = OUT / ("init-" + str(pos) + "-" + name + "-" + snapshot + ".o")
            command = ["/tmp/vuc-binutils215/g++-" + snapshot + "-as215",
                       *options, "-c", str(source), "-o", str(obj)]
            cp = subprocess.run(command, capture_output=True, text=True)
            row = {"position":pos,"flag":name,"compiler":snapshot}
            if cp.returncode:
                row["error"] = cp.stderr[-280:]
            else:
                for key, candidate in (
                    ("error", config),
                    ("lexer", VUC/"config/script_lex_probe.json"),
                    ("main", VUC/"config/main_probe.json"),
                ):
                    try:
                        r = m.run(obj, candidate)
                        row[key] = {"size":r["length"],"matched":r["exact_bytes"],
                                    "exact":r["exact"],"relocs":r["relocations"],
                                    "literals":r["verified_literal_bytes"],
                                    "diffs":r["different_offsets"]}
                    except ValueError as e:
                        row[key] = {"rejected":str(e)}
            rows.append(row)
            print(json.dumps(row,sort_keys=True),flush=True)
            if row.get("error",{}).get("exact"):
                print("NEW_EXACT",json.dumps(row,sort_keys=True),flush=True)
                (OUT/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
                raise SystemExit(0)
(OUT/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
print("FINISHED",len(rows),flush=True)
