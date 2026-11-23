#!/usr/bin/env python3
"""Test authentic inlining boundaries for VUC's two call-metadata arrays.

The historical binary contains both array growth and copy code inside the
644-byte TranslateCallInfo function. All variants preserve the same ordinary
C++03 behavior; no code bytes, assembly, register constraints or dummy calls
are introduced.
"""
from pathlib import Path
import json
import subprocess
import os

VUC=Path(__file__).resolve().parents[1]
OUT=Path("/tmp/vuc-translate-call-info-inline-20261123")
OUT.mkdir(parents=True,exist_ok=True)
base=(VUC/"probes/TranslateCallInfoReconstructionNov23.cpp").read_text()
add="    void Add(const T &value)"
copy="    LegacyArray(const LegacyArray &other)"
assert base.count(add)==1 and base.count(copy)==1
cases={
 "baseline":base,
 "inline-add":base.replace(add,"    __attribute__((always_inline)) void Add(const T &value)"),
}
rows=[]
for name,s in cases.items():
 src=OUT/(name+".cpp");src.write_text(s)
 path=OUT/name
 p=subprocess.run(["python3",str(VUC/"probes/evaluate_translate_call_info_20261123.py"),
                   str(src),str(path)],capture_output=True,text=True)
 row={"case":name,"exit":p.returncode}
 f=path/"results.json"
 if f.exists():
  a=json.loads(f.read_text())
  valid=[x for x in a if "matched" in x]
  if valid:
   best=max(valid,key=lambda x:x["matched"])
   row.update(size=best["size"],matched=best["matched"],
              compiler=best["compiler"],flags=best["flags"],
              relocations=best["relocations"],prefix=best["prefix"])
  else:
   row["sizes"]=sorted(set(x.get("candidate_size") for x in a if x.get("candidate_size")))
   row["failures"]=list(dict.fromkeys(x.get("rejected",x.get("error",""))[:100] for x in a))
 if p.returncode:row["error"]=p.stderr[-350:]
 rows.append(row)
 print(json.dumps(row,sort_keys=True),flush=True)
 if row.get("matched")==644:break
(OUT/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
print("FINISHED",len(rows),flush=True)
