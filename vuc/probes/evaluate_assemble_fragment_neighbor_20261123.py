#!/usr/bin/env python3
"""Test true IR2Asm source-unit neighbor around VUC Assemble(Fragment).

The original IR2Asm unit contains AssembleModule before the 457-byte
fragment dispatcher. Joining its accepted 89-byte function may change
GCC 3.3 register allocation. Both functions are compared with authentic
original relocations; no source fillers or binary patching.
"""
from pathlib import Path
import importlib.util
import json
import os
import subprocess

VUC=Path(__file__).resolve().parents[1]
OUT=Path("/tmp/vuc-assemble-fragment-real-owner-20261123")
OUT.mkdir(parents=True,exist_ok=True)
fragment=(VUC/"probes/AssembleFragmentReconstructionNov23.cpp").read_text()
module=(VUC/"src/AssembleModule.cpp").read_text()
spec=importlib.util.spec_from_file_location("match",VUC/"scripts/match_probe.py")
m=importlib.util.module_from_spec(spec);spec.loader.exec_module(m)
sources={
 "module-first":module+"\n"+fragment,
 "fragment-first":fragment+"\n"+module,
}
rows=[]
for order,source in sources.items():
 path=OUT/(order+".cpp");path.write_text(source)
 results=OUT/order
 env=dict(os.environ,VUC_ASSEMBLE_FLAGS="plain,rename,j1,j4")
 p=subprocess.run(["python3",str(VUC/"probes/evaluate_assemble_fragment_20261123.py"),
                   str(path),str(results)],capture_output=True,text=True,env=env)
 row={"order":order,"exit":p.returncode}
 if (results/"results.json").exists():
  a=json.loads((results/"results.json").read_text())
  for cand in a:
   key=cand["compiler"]+"-"+cand["flag"]
   item={"matched":cand.get("matched"),"size":cand.get("size"),
         "rejected":cand.get("rejected",cand.get("error",""))[:80]}
   obj=results/(key+".o")
   if obj.is_file():
    try:
     test=m.run(obj,VUC/"config/assemble_module_probe.json")
     item["module"]={"exact":test["exact"],"matched":test["exact_bytes"],
                     "size":test["length"]}
    except ValueError as e:
     item["module"]={"rejected":str(e)[:80]}
   row[key]=item
 rows.append(row)
 print(json.dumps(row,sort_keys=True),flush=True)
(OUT/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
print("FINISHED",len(rows),flush=True)
