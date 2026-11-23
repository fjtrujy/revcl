#!/usr/bin/env python3
"""Bounded original compiler alignment investigation for TranslateCallInfo.

The direct C++03 expansion has 648 bytes at -O2 -frename-registers
versus the original 644. Try genuine GCC branch/loop/label alignment
without filler, rewritten opcodes or instruction injection.
"""
from pathlib import Path
import itertools
import importlib.util
import json
import subprocess

VUC=Path(__file__).resolve().parents[1]
OUT=Path("/tmp/vuc-translate-call-info-align-20261123")
OUT.mkdir(parents=True,exist_ok=True)
SRC=OUT/"explicit-fields.cpp"
source=(VUC/"probes/TranslateCallInfoDirectNov23.cpp").read_text()
initial="""    LegacyArray<unsigned char> format = {0, 0, 0};
    LegacyArray<unsigned int> flags = {0, 0, 0};"""
explicit="""    LegacyArray<unsigned char> format;
    format.size=0; format.capacity=0; format.data=0;
    LegacyArray<unsigned int> flags;
    flags.size=0; flags.capacity=0; flags.data=0;"""
assert source.count(initial)==1
SRC.write_text(source.replace(initial,explicit))
spec=importlib.util.spec_from_file_location("m",VUC/"scripts/match_probe.py")
m=importlib.util.module_from_spec(spec);spec.loader.exec_module(m)
base={
 "function":"_Z17TranslateCallInfoP10ASTFunCall",
 "address":"0x0806ab10","size":644,"source":str(SRC),
 "relocations":{"_Znaj":"0x080499ac","memcpy":"0x080498ac"}
}
rows=[]
for mode in ("rename","plain"):
 for jumps,labels,loops in itertools.product((1,2,4,8,16),(1,2,4,8),(1,2,4)):
  opts=["-O2"]
  if mode=="rename":opts.append("-frename-registers")
  opts.extend((f"-falign-jumps={jumps}",f"-falign-labels={labels}",
               f"-falign-loops={loops}"))
  name=f"{mode}-j{jumps}-l{labels}-loop{loops}"
  obj=OUT/(name+".o")
  cp=subprocess.run(["/tmp/vuc-binutils215/g++-jan25-as215",*opts,
                     "-c",str(SRC),"-o",str(obj)],capture_output=True,text=True)
  row={"case":name}
  if cp.returncode:row["error"]=cp.stderr[-160:]
  else:
   nm=subprocess.run(["nm","-S",str(obj)],capture_output=True,text=True,check=True)
   match=[line.split() for line in nm.stdout.splitlines()
          if line.endswith(base["function"])]
   if len(match)!=1:row["error"]="missing function"
   else:
    size=int(match[0][1],16)
    row["size"]=size
    if size==644:
     cfg=dict(base,flags=opts)
     manifest=OUT/(name+".json")
     manifest.write_text(json.dumps(cfg,indent=2)+"\n")
     try:
      r=m.run(obj,manifest)
      row.update(matched=r["exact_bytes"],exact=r["exact"],
                 prefix=next(iter(r["different_offsets"]),r["length"]),
                 differences=r["different_offsets"][:18],
                 relocations=r["relocations"])
     except ValueError as e:row["rejected"]=str(e)
  rows.append(row)
  if row.get("size")==644 or row.get("error"):
   print(json.dumps(row,sort_keys=True),flush=True)
  if row.get("exact"):
   (OUT/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
   print("NEW_EXACT",name,flush=True)
   raise SystemExit(0)
(OUT/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
print("FINISHED",len(rows),flush=True)
print("SIZES",json.dumps({str(k):sum(x.get("size")==k for x in rows)
    for k in sorted({x.get("size") for x in rows if "size" in x})}),flush=True)
