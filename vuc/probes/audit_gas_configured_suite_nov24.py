#!/usr/bin/env python3
"""Audit the alternative compiler without modifying selected manifests.

Try existing recipes unchanged, and repeat with constant merging disabled.
Record strict results even when individual functions fail authentication.
"""
import argparse, hashlib, json, subprocess, sys
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "vuc/scripts"))
import match_probe as m

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--compiler", required=True)
    p.add_argument("--out", type=Path, required=True)
    a = p.parse_args()
    a.out.mkdir(parents=True, exist_ok=True)
    exact = set(json.loads((ROOT/"vuc/config/exact_candidates.json").read_text()))
    selected = json.loads((ROOT/"vuc/config/selected_candidates.json").read_text())
    recipes = {}
    for name in selected:
        c = json.loads((ROOT/name).read_text())
        flags = tuple(c.get("flags", ["-O2"]))
        for extra in [(), ("-fno-merge-constants",)]:
            recipe = (c["source"], flags+extra)
            recipes.setdefault(recipe, []).append((name, c, extra))
    def run(item):
        (source, flags), entries = item
        obj = a.out/(Path(source).stem+"-"+hashlib.sha256(repr(item[0]).encode()).hexdigest()[:12]+".o")
        cp = subprocess.run([a.compiler,*flags,"-c",str(ROOT/source),"-o",str(obj)],capture_output=True,text=True)
        rows=[]
        for name,c,extra in entries:
            r=dict(manifest=name,function=c["function"],address=c["address"],size=c["size"],accepted=name in exact,flags=list(flags),extra=list(extra),object=str(obj))
            if cp.returncode:
                r.update(error=cp.stderr[-500:])
            else:
                try:
                    s=m.run(obj,ROOT/name)
                    r.update(matched=s["exact_bytes"],relocations=s["relocations"],literals=s["verified_literal_bytes"],table=s.get("verified_jump_table_bytes",0))
                except (ValueError, KeyError, OSError) as exc:
                    r.update(error=str(exc))
            rows.append(r)
        return rows
    allrows=[]
    with ThreadPoolExecutor(max_workers=2) as pool:
        for rows in pool.map(run,recipes.items()):
            allrows.extend(rows)
            for row in rows:
                print(row["address"],row.get("matched",row.get("error")),row["extra"],flush=True)
            (a.out/"results.json").write_text(json.dumps(allrows,indent=2)+"\n")
    for extra in [[],["-fno-merge-constants"]]:
        rows=[r for r in allrows if r["extra"]==extra and r["accepted"]]
        print(extra,"exact",sum(r.get("matched")==r["size"] for r in rows),"/",len(rows))
if __name__=="__main__": main()
