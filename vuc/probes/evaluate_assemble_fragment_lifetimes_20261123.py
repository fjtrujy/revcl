#!/usr/bin/env python3
"""VUC fragment assembler: real field-reference lifetime probes for GCC 3.3.

The reference implementation keeps the fragment pointer in EDI across the
macro loop. The original spills pointers to the argument list, statement and
ending label before entering that loop. Test ordinary C++03 subobject
references, alone and combined, and preserve only strict original-length,
literal/relocation-authenticated results.
"""
from pathlib import Path
import itertools
import json
import os
import subprocess

VUC = Path(__file__).resolve().parents[1]
OUT = Path("/tmp/vuc-assemble-fragment-field-lifetimes-20261123")
OUT.mkdir(parents=True,exist_ok=True)
BASE = (VUC/"probes/AssembleFragmentReconstructionNov23.cpp").read_text()
IF210 = Path("/tmp/vuc-assemble-fragment-dispatch-20261123/if-210.cpp").read_text()
needle = "        if (!macro->body)"
assert needle in BASE and needle in IF210
refs = {
    "P": ("const ASTNodeList<MLGameString> &parameters = macro->parameters;",
          "macro->parameters", "parameters"),
    "S": ("IR::Stmt_Data * const &statement = macro->body;",
          "macro->body", "statement"),
    "L": ("const MLGameString &endingLabel = macro->endingLabel;",
          "macro->endingLabel", "endingLabel"),
    "N": ("const MLGameString &macroName = macro->name;",
          "macro->name", "macroName"),
}
rows=[]
for owner,base in (("switch",BASE),("descending-if",IF210)):
    for bits in itertools.product((0,1), repeat=4):
        enabled="".join(k for k,b in zip(refs,bits) if b) or "none"
        s=base
        definitions=[]
        for k in enabled:
            if k not in refs: continue
            declaration,find,replace=refs[k]
            s=s.replace(find,replace)
            definitions.append(declaration)
        if definitions:
            use_needle=(needle.replace("macro->body","statement")
                        if "S" in enabled else needle)
            assert use_needle in s
            s=s.replace(use_needle,
                "\n".join("        "+d for d in definitions)+"\n"+use_needle,1)
        src=OUT/(owner+"-"+enabled+".cpp")
        src.write_text(s)
        output=OUT/(owner+"-"+enabled)
        env=dict(os.environ,VUC_ASSEMBLE_FLAGS="plain,rename")
        p=subprocess.run(["python3",str(VUC/"probes/evaluate_assemble_fragment_20261123.py"),
                          str(src),str(output)],capture_output=True,text=True,env=env)
        row={"owner":owner,"references":enabled,"exit":p.returncode}
        results=output/"results.json"
        if results.is_file():
            a=json.loads(results.read_text())
            valid=[x for x in a if "matched" in x]
            if valid:
                best=max(valid,key=lambda x:x["matched"])
                row.update(size=best["size"],matched=best["matched"],
                           snapshot=best["compiler"],flags=best["flag"],
                           prefix=best["prefix"],relocs=best["relocs"],
                           literals=best["literals"],
                           differences=best["diffs"][:18])
            else:
                row["rejections"]=list(dict.fromkeys(
                    x.get("rejected",x.get("error",""))[:90] for x in a))
        if p.returncode:row["error"]=p.stderr[-250:]
        rows.append(row)
        print(json.dumps(row,sort_keys=True),flush=True)
        if row.get("matched")==457:
            break
(OUT/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
print("FINISHED",len(rows),flush=True)
