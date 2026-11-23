#!/usr/bin/env python3
"""Authentic original-size/relocation comparison for VUC TranslateCallInfo.

Only the original named function and the two original external APIs are
rebased. Wrong-sized code is reported diagnostically and never counted.
"""
from pathlib import Path
import importlib.util
import json
import subprocess
import sys

VUC=Path(__file__).resolve().parents[1]
OUT=(Path(sys.argv[2]) if len(sys.argv)>2
     else Path("/tmp/vuc-translate-call-info-20261123"))
OUT.mkdir(parents=True,exist_ok=True)
SOURCE=(Path(sys.argv[1]) if len(sys.argv)>1
        else VUC/"probes/TranslateCallInfoReconstructionNov23.cpp")
spec=importlib.util.spec_from_file_location("matcher",VUC/"scripts/match_probe.py")
m=importlib.util.module_from_spec(spec);spec.loader.exec_module(m)
base={
 "function":"_Z17TranslateCallInfoP10ASTFunCall",
 "address":"0x0806ab10",
 "size":644,
 "source":str(SOURCE),
 "relocations":{"_Znaj":"0x080499ac","memcpy":"0x080498ac"}
}
flags={
 "plain":["-O2"],
 "rename":["-O2","-frename-registers"],
 "j1":["-O2","-frename-registers","-falign-jumps=1"],
 "j4":["-O2","-frename-registers","-falign-jumps=4"],
 "j8":["-O2","-frename-registers","-falign-jumps=8"],
}
rows=[]
for snap in ("jan25","dec06"):
 for label,opts in flags.items():
  tag=snap+"-"+label
  obj=OUT/(tag+".o")
  p=subprocess.run(["/tmp/vuc-binutils215/g++-"+snap+"-as215",
                    *opts,"-I",str(VUC/"src"),"-c",str(SOURCE),"-o",str(obj)],
                    capture_output=True,text=True)
  row={"compiler":snap,"flags":label}
  if p.returncode:
   row["error"]=p.stderr[-700:]
  else:
   cfg=dict(base)
   cfg["flags"]=opts
   manifest=OUT/(tag+".json")
   manifest.write_text(json.dumps(cfg,indent=2)+"\n")
   try:
    r=m.run(obj,manifest)
    row.update(size=r["length"],matched=r["exact_bytes"],
               differences=r["different_offsets"][:30],
               prefix=next(iter(r["different_offsets"]),r["length"]),
               relocations=r["relocations"],exact=r["exact"])
   except ValueError as exc:
    row["rejected"]=str(exc)
    nm=subprocess.run(["nm","-S",str(obj)],capture_output=True,text=True)
    matches=[x.split() for x in nm.stdout.splitlines()
             if x.endswith(base["function"])]
    if matches:
     row["candidate_size"]=int(matches[0][1],16)
  rows.append(row)
  print(json.dumps(row,sort_keys=True),flush=True)
  if row.get("exact"):break
 else:continue
 break
(OUT/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
print("FINISHED",len(rows),flush=True)
