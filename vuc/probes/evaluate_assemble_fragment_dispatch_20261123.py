#!/usr/bin/env python3
"""Test real C++03 fragment-dispatch structures before changing the production source.

Only genuine reconstructed calls and concrete fragment cases are permuted.
Each output is independently checked by the strict relocation/literal matcher,
and wrong-size bodies never count as byte matches.
"""
from pathlib import Path
import itertools
import json
import os
import subprocess

VUC = Path(__file__).resolve().parents[1]
ROOT = Path("/tmp/vuc-assemble-fragment-dispatch-20261123")
ROOT.mkdir(parents=True,exist_ok=True)
source = (VUC/"probes/AssembleFragmentReconstructionNov23.cpp").read_text()
start = source.index("void Assemble(IR::Fragment_Data *fragment, InstructionList &instructions)\n{")
function_prefix = source[:start]
open_brace = source.index("switch (fragment->kind) {",start)
segments = {}
for key,next_key in (("0","1"),("1","2")):
    p=source.index("case "+key+":",open_brace)
    q=source.index("case "+next_key+":",p+5)
    segments[key] = source[p+len("case "+key+":"):q].rstrip()+"\n"
p=source.index("case 2:",open_brace)
q=source.rindex("\n    }\n}")
segments["2"] = source[p+len("case 2:"):q].rstrip()+"\n"
assert "instructions.Add" in segments["0"]
assert "instructions.Add" in segments["1"]
assert "MLTempString" in segments["2"]
variants={}
for order in itertools.permutations("012"):
    k="".join(order)
    variants["switch-"+k] = (
        "    switch (fragment->kind) {\n"+
        "".join("    case "+key+":"+segments[key] for key in order)+
        "    }\n"
    )
    for chained in (False,True):
        # In a function returning void, a real case's break and return
        # have identical effect. This tests the more typical direct guards
        # and the alternative else-if control-flow graph.
        guard = []
        for i,key in enumerate(order):
            condition=("    else " if chained and i else "    ")
            guard.append(condition+"if (fragment->kind == "+key+") {\n"
                         +segments[key].replace("break;","return;")+"    }\n")
        variants[("else-" if chained else "if-")+k] = "".join(guard)
rows=[]
for name,body in variants.items():
    cpp=ROOT/(name+".cpp")
    cpp.write_text(function_prefix+
      "void Assemble(IR::Fragment_Data *fragment, InstructionList &instructions)\n{\n"
      +body+"}\n")
    out=ROOT/name
    env=dict(os.environ)
    env["VUC_ASSEMBLE_FLAGS"]="plain,rename"
    p=subprocess.run(["python3",str(VUC/"probes/evaluate_assemble_fragment_20261123.py"),
                      str(cpp),str(out)],capture_output=True,text=True,env=env)
    row={"variant":name,"exit":p.returncode}
    results=out/"results.json"
    if results.is_file():
        a=json.loads(results.read_text())
        valid=[x for x in a if "matched" in x]
        if valid:
            best=max(valid,key=lambda x:x["matched"])
            row.update(size=best["size"],matched=best["matched"],
                       prefix=best["prefix"],snapshot=best["compiler"],
                       flags=best["flag"],relocs=best["relocs"],
                       literals=best["literals"],
                       differences=best["diffs"][:20])
        else:
            row["rejections"]=list(dict.fromkeys(
                x.get("rejected",x.get("error",""))[:90] for x in a))
    if p.returncode:
        row["error"]=p.stderr[-500:]
    rows.append(row)
    print(json.dumps(row,sort_keys=True),flush=True)
    if row.get("matched",0)==457:
        break
(ROOT/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
print("FINISHED",len(rows),flush=True)
