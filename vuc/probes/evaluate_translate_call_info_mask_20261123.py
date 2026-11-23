#!/usr/bin/env python3
"""Recover original VUC TranslateCallInfo Type-mask predicate code generation.

The original i386 tests low-bit 4 and high-bit 0x100 separately. The first
C++ source used one fused kind mask. Compare semantically identical ordinary
C++03 forms, requiring exact original size and all relocated call targets.
"""
from pathlib import Path
import json
import subprocess

VUC=Path(__file__).resolve().parents[1]
OUT=Path("/tmp/vuc-translate-call-info-mask-20261123")
OUT.mkdir(parents=True,exist_ok=True)
base=(VUC/"probes/TranslateCallInfoDirectNov23.cpp").read_text()
initial="""    LegacyArray<unsigned char> format = {0, 0, 0};
    LegacyArray<unsigned int> flags = {0, 0, 0};"""
explicit="""    LegacyArray<unsigned char> format;
    format.size=0; format.capacity=0; format.data=0;
    LegacyArray<unsigned int> flags;
    flags.size=0; flags.capacity=0; flags.data=0;"""
assert base.count(initial)==1
base=base.replace(initial,explicit)
needle="""        unsigned int mask = 0;
        if (type.kind == 3)
            mask = 1;
        else if ((type.kind & 0x104) == 0x104)
            mask = 15;"""
assert base.count(needle)==1
bodies={
 "fused":needle,
 "split-and":needle.replace("(type.kind & 0x104) == 0x104",
                            "(type.kind & 4) && (type.kind & 256)"),
 "split-ne":needle.replace("(type.kind & 0x104) == 0x104",
                           "(type.kind & 4) != 0 && (type.kind & 256) != 0"),
 "nested":"""        unsigned int mask = 0;
        if (type.kind == 3)
            mask = 1;
        else if (type.kind & 4) {
            if (type.kind & 256)
                mask = 15;
        }""",
 "conditional":"""        unsigned int mask;
        if (type.kind == 3)
            mask = 1;
        else if (type.kind & 4)
            mask = (type.kind & 256) ? 15 : 0;
        else
            mask = 0;""",
 "ternary":"""        unsigned int mask =
            (type.kind == 3) ? 1 :
            ((type.kind & 4) && (type.kind & 256)) ? 15 : 0;""",
}
rows=[]
for name,body in bodies.items():
 src=OUT/(name+".cpp")
 src.write_text(base.replace(needle,body))
 dest=OUT/name
 p=subprocess.run(["python3",str(VUC/"probes/evaluate_translate_call_info_20261123.py"),
                   str(src),str(dest)],capture_output=True,text=True)
 row={"case":name,"exit":p.returncode}
 if (dest/"results.json").is_file():
  a=json.loads((dest/"results.json").read_text())
  valid=[x for x in a if "matched" in x]
  if valid:
   best=max(valid,key=lambda x:x["matched"])
   row.update(size=best["size"],match=best["matched"],
              compiler=best["compiler"],flags=best["flags"],
              prefix=best["prefix"],relocs=best["relocations"],
              differences=best["differences"][:20])
  else:
   row["sizes"]=sorted(set(x.get("candidate_size") for x in a if x.get("candidate_size")))
   row["errors"]=list(dict.fromkeys(x.get("rejected",x.get("error",""))[:70] for x in a))
 rows.append(row)
 print(json.dumps(row,sort_keys=True),flush=True)
 if row.get("match")==644:break
(OUT/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
print("FINISHED",len(rows),flush=True)
