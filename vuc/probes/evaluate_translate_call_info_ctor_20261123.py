#!/usr/bin/env python3
"""VUC TranslateCallInfo default constructor and local-initializer controls.

GCC 3.3 collapses POD {0,0,0} arrays to rep stos, unlike the original
per-field stores. Test real C++03 inline constructors and assignments while
keeping all allocation, array growth and copy operations identical.
"""
from pathlib import Path
import json
import subprocess

VUC=Path(__file__).resolve().parents[1]
OUT=Path("/tmp/vuc-translate-call-info-init-20261123")
OUT.mkdir(parents=True,exist_ok=True)
base=(VUC/"probes/TranslateCallInfoDirectNov23.cpp").read_text()
structure="""    int size;
    int capacity;
    T *data;
};
"""
assert base.count(structure)==1
start="""    LegacyArray<unsigned char> format = {0, 0, 0};
    LegacyArray<unsigned int> flags = {0, 0, 0};
"""
assert base.count(start)==1
variants={
 "pod-baseline":base,
 "ctor-fields":base.replace(structure,structure.replace("};","    LegacyArray() : size(0), capacity(0), data(0) {}\n};"))
                   .replace(start,"    LegacyArray<unsigned char> format;\n    LegacyArray<unsigned int> flags;\n"),
 "ctor-body":base.replace(structure,structure.replace("};","    LegacyArray() { size=0; capacity=0; data=0; }\n};"))
                   .replace(start,"    LegacyArray<unsigned char> format;\n    LegacyArray<unsigned int> flags;\n"),
 "explicit-fields":base.replace(start,
      "    LegacyArray<unsigned char> format;\n"
      "    format.size=0; format.capacity=0; format.data=0;\n"
      "    LegacyArray<unsigned int> flags;\n"
      "    flags.size=0; flags.capacity=0; flags.data=0;\n"),
 "brace-fields":base.replace(start,
      "    LegacyArray<unsigned char> format={0};\n"
      "    LegacyArray<unsigned int> flags={0};\n"),
}
rows=[]
for name,src in variants.items():
 f=OUT/(name+".cpp");f.write_text(src)
 out=OUT/name
 p=subprocess.run(["python3",str(VUC/"probes/evaluate_translate_call_info_20261123.py"),
                   str(f),str(out)],capture_output=True,text=True)
 row={"case":name,"exit":p.returncode}
 result=out/"results.json"
 if result.is_file():
  a=json.loads(result.read_text())
  valid=[x for x in a if "matched" in x]
  if valid:
   best=max(valid,key=lambda x:x["matched"])
   row.update(size=best["size"],match=best["matched"],
              compiler=best["compiler"],flags=best["flags"],
              prefix=best["prefix"],relocs=best["relocations"],
              differences=best["differences"][:15])
  else:
   row["sizes"]=sorted(set(x.get("candidate_size") for x in a if x.get("candidate_size")))
   row["errors"]=list(dict.fromkeys(x.get("rejected",x.get("error",""))[:100] for x in a))
 rows.append(row)
 print(json.dumps(row,sort_keys=True),flush=True)
 if row.get("match")==644:break
(OUT/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
print("FINISHED",len(rows),flush=True)
