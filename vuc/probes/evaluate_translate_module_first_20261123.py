#!/usr/bin/env python3
"""Bounded initial C++03 Translate_Translate owner reconstruction.

Test real list copying/inlining and source lifetime choices in recovered GCC
3.3.3. Only score original-size functions with authentic relocations.
"""
from pathlib import Path
import importlib.util
import json
import subprocess

VUC = Path(__file__).resolve().parents[1]
OUT = Path("/tmp/vuc-translate-module-first-20261123")
OUT.mkdir(parents=True,exist_ok=True)
BASE=(VUC/"probes/TranslateModuleFreshNov23.cpp").read_text()
spec=importlib.util.spec_from_file_location("match",VUC/"scripts/match_probe.py")
m=importlib.util.module_from_spec(spec);spec.loader.exec_module(m)
manifest={
 "function":"_Z19Translate_TranslateP9ASTModule",
 "address":"0x0806dd90","size":673,
 "relocations":{
    "_Z17TranslateFragListI12MLGameStringE11ASTNodeListIPN2IR13Fragment_DataEERS1_IT_E":"0x0806e5b0",
    "_Z17TranslateFragListIP10ASTVarDeclE11ASTNodeListIPN2IR13Fragment_DataEERS2_IT_E":"0x0806e0a0",
    "_Z17TranslateFragListIP7ASTDeclE11ASTNodeListIPN2IR13Fragment_DataEERS2_IT_E":"0x0806e190",
    "_Znaj":"0x080499ac","_Znwj":"0x080499ec",
    "_ZTVN2IR14OrdModule_DataE":"0x08076038",
    "_ZdlPv":"0x0804973c","_Unwind_Resume":"0x0804998c"
 }
}
original_vtable=next(s for s in m.decomp.load()[1]["symbols"] if
    s["name"]=="_ZTVN2IR14OrdModule_DataE")
assert original_vtable["address"]==int(manifest["relocations"]["_ZTVN2IR14OrdModule_DataE"],0)
variants={
    "scoped": BASE,
    "value-add": BASE.replace("void Add(const T &value)", "void Add(T value)"),
    "explicit-copy-zero": BASE.replace(
        "ASTNodeList(const ASTNodeList &other): length(0), capacity(0), entries(0) {",
        "ASTNodeList(const ASTNodeList &other) {\n"
        "        length=0; capacity=0; entries=0;"),
    "if-loop": BASE.replace(
        "for (int i = 0; i < variables.length; ++i)",
        "for (int i = 0; i != variables.length; i++)").replace(
        "for (int i = 0; i < declarations.length; ++i)",
        "for (int i = 0; i != declarations.length; i++)"),
    "unscoped": BASE.replace("    {\n        ASTNodeList<IR::Fragment_Data *> variables",
        "    ASTNodeList<IR::Fragment_Data *> variables")
        .replace("    {\n        ASTNodeList<IR::Fragment_Data *> declarations",
        "    ASTNodeList<IR::Fragment_Data *> declarations")
        .replace("            fragments.Add(variables.entries[i]);\n    }",
                 "            fragments.Add(variables.entries[i]);")
        .replace("            fragments.Add(declarations.entries[i]);\n    }",
                 "            fragments.Add(declarations.entries[i]);"),
}
flags={
 "plain":["-O2"],
 "rename":["-O2","-frename-registers"],
 "j1":["-O2","-frename-registers","-falign-jumps=1"],
 "j4":["-O2","-frename-registers","-falign-jumps=4"],
 "loop4":["-O2","-frename-registers","-falign-loops=4"],
 "loop16":["-O2","-frename-registers","-falign-loops=16"],
}
rows=[]
for variant,source in variants.items():
    path=OUT/(variant+".cpp");path.write_text(source)
    for snapshot in ("jan25","dec06"):
        for tag,options in flags.items():
            obj=OUT/(variant+"-"+snapshot+"-"+tag+".o")
            command=["/tmp/vuc-binutils215/g++-"+snapshot+"-as215",
                     *options,"-I",str(VUC/"src"),"-c",str(path),"-o",str(obj)]
            cp=subprocess.run(command,capture_output=True,text=True)
            row={"variant":variant,"compiler":snapshot,"flags":tag}
            if cp.returncode:
                row["error"]=cp.stderr[-220:]
            else:
                nm=subprocess.run(["nm","-S",str(obj)],capture_output=True,text=True)
                match=[x.split() for x in nm.stdout.splitlines()
                       if x.endswith(manifest["function"])]
                if len(match)!=1:row["error"]="missing original function symbol"
                else:
                    row["candidate_size"]=int(match[0][1],16)
                    if row["candidate_size"]==673:
                        cfg=dict(manifest,source=str(path),flags=options)
                        config=OUT/(variant+"-"+snapshot+"-"+tag+".json")
                        config.write_text(json.dumps(cfg,indent=2)+"\n")
                        try:
                            result=m.run(obj,config)
                            row.update(match=result["exact_bytes"],
                                       exact=result["exact"],
                                       relocations=result["relocations"],
                                       mismatch_offsets=result["different_offsets"][:15])
                        except ValueError as e:row["rejected"]=str(e)
            rows.append(row)
            if row.get("match") or row.get("error"):
                print(json.dumps(row,sort_keys=True),flush=True)
            if row.get("exact"):
                print("NEW_EXACT",row,flush=True)
                break
(OUT/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
from collections import Counter
print("TOTAL",len(rows),"SIZES",dict(Counter(x.get("candidate_size") for x in rows)),flush=True)
