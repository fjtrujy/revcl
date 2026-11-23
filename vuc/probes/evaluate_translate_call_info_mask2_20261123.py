#!/usr/bin/env python3
"""VUC call metadata: recover original 1/15/0 mask selection dependency.

The original sets the tentative mask to 1 before checking kind == 3,
then tests low/high mode bits and selects 15 or zero. These are bounded
ordinary C++03 source forms preserving the same semantics as the first
candidate. Compare only original-sized, relocation-authenticated functions.
"""
from pathlib import Path
import json
import subprocess

VUC=Path(__file__).resolve().parents[1]
OUT=Path("/tmp/vuc-translate-call-info-mask2-20261123")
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
old="""        unsigned int mask = 0;
        if (type.kind == 3)
            mask = 1;
        else if ((type.kind & 0x104) == 0x104)
            mask = 15;"""
assert old in base
bodies={
 "initial-one":"\n".join([
 "        unsigned int mask = 1;",
 "        if (type.kind != 3) {",
 "            mask = 0;",
 "            if ((type.kind & 4) && (type.kind & 256))",
 "                mask = 15;",
 "        }"]),
 "initial-one-ternary":"\n".join([
 "        unsigned int mask = 1;",
 "        if (type.kind != 3)",
 "            mask = ((type.kind & 4) && (type.kind & 256)) ? 15 : 0;"]),
 "initial-one-nested":"\n".join([
 "        unsigned int mask = 1;",
 "        if (type.kind != 3) {",
 "            mask = 15;",
 "            if (!(type.kind & 4) || !(type.kind & 256))",
 "                mask = 0;",
 "        }"]),
 "assign-all":"\n".join([
 "        unsigned int mask;",
 "        if (type.kind == 3)",
 "            mask = 1;",
 "        else if ((type.kind & 4) && (type.kind & 256))",
 "            mask = 15;",
 "        else",
 "            mask = 0;"]),
 "default-fifteen":"\n".join([
 "        unsigned int mask = 15;",
 "        if (type.kind == 3)",
 "            mask = 1;",
 "        else if (!(type.kind & 4) || !(type.kind & 256))",
 "            mask = 0;"]),
 "initial-one-shortcircuit":"\n".join([
 "        unsigned int mask = 1;",
 "        if (type.kind != 3) {",
 "            if (type.kind & 4) {",
 "                mask = (type.kind & 256) ? 15 : 0;",
 "            } else {",
 "                mask = 0;",
 "            }",
 "        }"]),
}
rows=[]
for name,body in bodies.items():
 src=OUT/(name+".cpp");src.write_text(base.replace(old,body))
 dest=OUT/name
 cp=subprocess.run(["python3",str(VUC/"probes/evaluate_translate_call_info_20261123.py"),
                    str(src),str(dest)],capture_output=True,text=True)
 row={"variant":name,"exit":cp.returncode}
 result=dest/"results.json"
 if result.exists():
  a=json.loads(result.read_text());valid=[x for x in a if "matched" in x]
  if valid:
   best=max(valid,key=lambda x:x["matched"])
   row.update(size=best["size"],matched=best["matched"],
              snapshot=best["compiler"],flags=best["flags"],
              prefix=best["prefix"],relocations=best["relocations"],
              differences=best["differences"][:15])
  else:
   row["sizes"]=sorted(set(x.get("candidate_size") for x in a if x.get("candidate_size")))
   row["rejected"]=list(dict.fromkeys(x.get("rejected",x.get("error",""))[:75] for x in a))
 rows.append(row);print(json.dumps(row,sort_keys=True),flush=True)
 if row.get("matched")==644:break
(OUT/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
print("FINISHED",len(rows),flush=True)
