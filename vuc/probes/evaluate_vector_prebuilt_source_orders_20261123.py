#!/usr/bin/env python3
"""Strictly rescore genuine SymbolTable method-order objects for vector insertion.

Reuses the authenticated Jan25/Dec06 GCC 3.3.3 objects from the bounded
real-method-order experiment. Any score is original-size, original-relocation
checked; the byte-exact BeginScope sibling must survive for promotion.
"""
from pathlib import Path
import collections
import importlib.util
import json

VUC = Path(__file__).resolve().parents[1]
OUT = Path("/tmp/vuc-symboltable-real-method-orders-20261123")
rows = json.loads((OUT / "results.json").read_text())
spec = importlib.util.spec_from_file_location("vuc_match", VUC / "scripts/match_probe.py")
m = importlib.util.module_from_spec(spec)
spec.loader.exec_module(m)

ranked = []
stats = collections.Counter()
for row in rows:
    label = row["owner"] + "-" + row["flags"] + "-" + row["snapshot"]
    obj = OUT / (label + ".o")
    if not obj.exists():
        stats["missing-object"] += 1
        continue
    entry = {k: row[k] for k in ("owner", "flags", "snapshot")}
    try:
        result = m.run(obj, VUC / "config/scope_vector_insert_partial_oct15i.json")
        entry["vector"] = {
            "size": result["length"],
            "matched": result["exact_bytes"],
            "exact": result["exact"],
            "relocations": result["relocations"],
            "diffs": result["different_offsets"],
        }
        stats["verified-vector"] += 1
    except ValueError as err:
        entry["rejected"] = str(err)
        stats["rejected-vector"] += 1
        ranked.append(entry)
        continue
    for key, manifest in (
        ("begin", "symbol_begin_scope_probe.json"),
        ("find", "symboltable_find_probe.json"),
        ("end", "symboltable_end_exact_probe.json"),
    ):
        try:
            entry[key] = m.run(obj, VUC / "config" / manifest)["exact"]
        except ValueError as err:
            entry[key] = str(err)
    ranked.append(entry)
    if result["exact_bytes"] > 733 or result["exact"]:
        print("IMPROVEMENT", json.dumps(entry, sort_keys=True), flush=True)
    if result["exact"] and entry["begin"] is True:
        (OUT / "vector-method-order-results.json").write_text(
            json.dumps(ranked, indent=2) + "\n")
        print("NEW_EXACT", label, flush=True)
        break

(OUT / "vector-method-order-results.json").write_text(
    json.dumps(ranked, indent=2) + "\n")
print("STATS", dict(stats), flush=True)
for r in sorted(
    (x for x in ranked if "vector" in x),
    key=lambda x: (x["vector"]["matched"], x["begin"] is True),
    reverse=True,
)[:12]:
    print("TOP", json.dumps(r, sort_keys=True), flush=True)
