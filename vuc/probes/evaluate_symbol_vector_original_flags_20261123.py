#!/usr/bin/env python3
"""Check true SymbolTable method orders under the only 746-byte vector flags.

Previous method-order objects accidentally used extra -falign-labels/-loops
controls that made every vector insertion the wrong size. Use exactly the
accepted original-sized flags and strictly authenticate all relocations.
"""
from pathlib import Path
import importlib.util
import itertools
import json
import subprocess

VUC = Path(__file__).resolve().parents[1]
STAGED = Path("/tmp/vuc-symboltable-real-method-orders-20261123")
OUT = Path("/tmp/vuc-symbol-vector-original-flags-20261123")
OUT.mkdir(parents=True, exist_ok=True)
spec = importlib.util.spec_from_file_location("match_probe", VUC / "scripts/match_probe.py")
m = importlib.util.module_from_spec(spec)
spec.loader.exec_module(m)
tests = {
    "vector": "scope_vector_insert_partial_oct15i.json",
    "begin": "symbol_begin_scope_probe.json",
    "find": "symboltable_find_probe.json",
    "end": "symboltable_end_exact_probe.json",
}
rows = []
options = ["-O2", "-frename-registers", "-falign-jumps=1"]
for order in itertools.permutations("EFBX"):
    # Keep the original position of the weak FindCopy instantiation; moving
    # that template had no supporting evidence in the original ELF.
    label = "".join(order) + "-after"
    cpp = STAGED / (label + ".cpp")
    if not cpp.is_file():
        raise FileNotFoundError(cpp)
    obj = OUT / (label + "-jan25.o")
    command = ["/tmp/vuc-binutils215/g++-jan25-as215", *options,
               "-c", str(cpp), "-o", str(obj)]
    process = subprocess.run(command, capture_output=True, text=True)
    entry = {"order": label, "snapshot": "jan25"}
    if process.returncode:
        entry["error"] = process.stderr[-300:]
    else:
        for key, config in tests.items():
            try:
                result = m.run(obj, VUC / "config" / config)
                entry[key] = {"size": result["length"],
                              "matched": result["exact_bytes"],
                              "exact": result["exact"],
                              "diffs": result["different_offsets"]}
            except ValueError as err:
                entry[key] = {"rejected": str(err)}
    rows.append(entry)
    print(json.dumps(entry, sort_keys=True), flush=True)
    matched = entry.get("vector", {}).get("matched", 0)
    if matched > 733:
        print("IMPROVED", label, matched, flush=True)
    if entry.get("vector", {}).get("exact") and entry.get("begin", {}).get("exact"):
        print("NEW_EXACT", label, flush=True)
        break
(OUT / "results.json").write_text(json.dumps(rows, indent=2) + "\n")
print("FINISHED", len(rows), flush=True)
