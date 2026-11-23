#!/usr/bin/env python3
"""Test genuine Translate.cpp neighbor ownership for TranslateCallInfo.

Use the independently byte-exact TranslateFrag(MLGameString const&)
implementation as the only adjacent source. Compiles both genuine orders
and checks the 644-byte candidate plus the exact 87-byte sibling.
"""
from pathlib import Path
import importlib.util
import json
import subprocess
VUC=Path(__file__).resolve().parents[1]
OUT=Path("/tmp/vuc-translate-call-info-neighbor-20261123")
OUT.mkdir(parents=True,exist_ok=True)
call=(VUC/"probes/TranslateCallInfoNestedNov23.cpp").read_text()
fragment=(VUC/"src/TranslateFrag.cpp").read_text()
spec=importlib.util.spec_from_file_location("m",VUC/"scripts/match_probe.py")
m=importlib.util.module_from_spec(spec);spec.loader.exec_module(m)
rows=[]
for order,source in {"call-first":call+"\n"+fragment,
                     "fragment-first":fragment+"\n"+call}.items():
 src=OUT/(order+".cpp");src.write_text(source)
 dest=OUT/order
 p=subprocess.run(["python3",str(VUC/"probes/evaluate_translate_call_info_20261123.py"),
                   str(src),str(dest)],capture_output=True,text=True)
 row={"order":order,"exit":p.returncode}
 f=dest/"results.json"
 if f.exists():
  a=json.loads(f.read_text())
  for test in a:
   key=test["compiler"]+"-"+test["flags"]
   t={"size":test.get("size",test.get("candidate_size")),
      "match":test.get("matched"),
      "rejected":test.get("rejected",test.get("error",""))[:90]}
   obj=dest/(key+".o")
   if obj.is_file():
    try:
     r=m.run(obj,VUC/"config/translate_frag_probe.json")
     t["translate_frag"]={"exact":r["exact"],"matched":r["exact_bytes"],
                           "size":r["length"]}
    except ValueError as e:t["translate_frag"]={"rejected":str(e)[:85]}
   row[key]=t
 rows.append(row)
 print(json.dumps(row,sort_keys=True),flush=True)
(OUT/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
print("FINISHED",len(rows),flush=True)
