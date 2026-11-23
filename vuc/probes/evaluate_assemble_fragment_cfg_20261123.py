#!/usr/bin/env python3
"""Compare real Assemble(Fragment) block layout under GCC 3.3 code-motion flags."""
from pathlib import Path
import json,os,subprocess
VUC=Path(__file__).resolve().parents[1]
OUT=Path("/tmp/vuc-assemble-fragment-cfg-20261123")
OUT.mkdir(parents=True,exist_ok=True)
sources={
 "switch":VUC/"probes/AssembleFragmentReconstructionNov23.cpp",
 "if-210":Path("/tmp/vuc-assemble-fragment-dispatch-20261123/if-210.cpp"),
 "if-120":Path("/tmp/vuc-assemble-fragment-dispatch-20261123/if-120.cpp"),
}
rows=[]
for label,source in sources.items():
 env=dict(os.environ,VUC_ASSEMBLE_FLAGS=
          "no-reorder,no-guess,no-crossjump,no-reorder-guess")
 dest=OUT/label
 p=subprocess.run(["python3",str(VUC/"probes/evaluate_assemble_fragment_20261123.py"),
                   str(source),str(dest)],capture_output=True,text=True,env=env)
 row={"source":label,"exit":p.returncode}
 results=dest/"results.json"
 if results.exists():
  a=json.loads(results.read_text())
  for r in a:
   row[r["flag"]+"-"+r["compiler"]]={
    "size":r.get("size"),"match":r.get("matched"),
    "rejected":r.get("rejected",r.get("error",""))[:80]}
   if r.get("exact"):
    print("NEW_EXACT",label,r["flag"],r["compiler"],flush=True)
 rows.append(row)
 print(json.dumps(row,sort_keys=True),flush=True)
(OUT/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
print("FINISHED",len(rows),flush=True)
