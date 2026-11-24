#!/usr/bin/env python3
"""Test genuine statement field and hash insertion lifetimes against GCC 3.3."""
import importlib.util
import itertools
import json
from pathlib import Path
import subprocess
import re
VUC=Path(__file__).resolve().parents[1]
OUT=Path("/tmp/vuc-canonize-stmt-nov24")
OUT.mkdir(exist_ok=True)
spec=importlib.util.spec_from_file_location("match",VUC/"scripts/match_probe.py")
m=importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
base=(VUC/"probes/CanonizeStmtFreshNov24.cpp").read_text()
config={"function":"_Z15Canonize_ReducePN2IR9Stmt_DataE","address":"0x08050920","size":608,
 "relocations":{"_Z15Canonize_ReducePN2IR9Stmt_DataE":"0x08050920","_Z15Canonize_ReducePN2IR9Expr_DataE":"0x0804f690",
 "_Z15Canonize_RotatePN2IR9Expr_DataE":"0x0804fa50","_Z22Canonize_TryReduceExprIiEbPN2IR9Expr_DataERT_":"0x08050120",
 "_ZN12MLTempStringC1EPKcz":"0x08071bb0","_ZN12MLGameStringC1ERK12MLTempString":"0x080717c0",
 "_ZN12MLGameStringC1ERKS_":"0x08071770","_Znwj":"0x080499ec","_ZN9MLHashFunI12MLGameStringE4HashERKS0_":"0x08071990",
 "_ZdlPv":"0x0804973c","_Unwind_Resume":"0x0804998c","localEnv":"0x0808b460",".rodata":"0x08072971"},
 "verified_reference_objects":{".bss":{"localEnv":"0x0808b460"}}}
manifest=OUT/"manifest.json"; manifest.write_text(json.dumps(config))
rows=[]
for loop,assign,bucket,tail in itertools.product(range(3),range(2),range(3),range(2)):
    code=base
    if loop:
        old="for (int i=0; i<s->args.length; ++i)\n            s->args.entries[i] = Canonize_Rotate(Canonize_Reduce(s->args.entries[i]));"
        new="FunCallStmt_Data::Arguments &args=s->args;\n        for (int i=0; i<args.length; ++i) {\n            Expr_Data *&entry=args.entries[i];\n            entry=Canonize_Rotate(Canonize_Reduce(entry));\n        }"
        if loop==2:
            new=new.replace("entry=Canonize_Rotate(Canonize_Reduce(entry));","entry=Canonize_Reduce(entry);\n            entry=Canonize_Rotate(entry);")
        code=code.replace(old,new)
    if assign:
        code=code.replace("if (s->lhs->kind == 6)", "Expr_Data *&lhs=s->lhs;\n        Expr_Data *&rhs=s->rhs;\n        if (lhs->kind == 6)")
        start=code.index("if (lhs->kind")
        end=code.index("} else if (stmt->kind == 3)")
        code=code[:start]+code[start:end].replace("s->lhs","lhs").replace("s->rhs","rhs")+code[end:]
    if bucket:
        code=code.replace("Env::Node **bucket = localEnv.heads + node->hash % 513;\n                    node->next = reinterpret_cast<ConstantBinding *>(*bucket);\n                    *bucket = reinterpret_cast<Env::Node *>(node);",
            "unsigned index = node->hash % 513;\n                    node->next = reinterpret_cast<ConstantBinding *>(localEnv.heads[index]);\n                    localEnv.heads[index] = reinterpret_cast<Env::Node *>(node);")
    if bucket==2:
        code=code.replace("unsigned index = node->hash % 513;", "const unsigned index = node->hash % 513;")
    if tail:
        code=code.replace("Canonize_Reduce(s->body);\n        s->condition = Canonize_Rotate(Canonize_Reduce(s->condition));","Canonize_Reduce(s->body);\n        Expr_Data *&condition=s->condition;\n        condition = Canonize_Rotate(Canonize_Reduce(condition));")
    key=f"l{loop}-a{assign}-b{bucket}-t{tail}"
    src=OUT/(key+".cpp"); src.write_text(code)
    for flags in (["-O2","-frename-registers"],["-O2","-frename-registers","-falign-jumps=4"]):
        obj=OUT/(key+"-"+str(len(flags))+".o")
        subprocess.run(["/tmp/vuc-binutils215/g++-jan25-as215",*flags,"-I",str(VUC/"probes"),"-c",str(src),"-o",str(obj)],check=True,capture_output=True)
        nm=subprocess.check_output(["nm","-S",str(obj)],text=True)
        size=int(re.search(r"^\w+ (\w+) T "+config["function"],nm,re.M)[1],16)
        row={"key":key,"flags":flags,"size":size}
        if size==608:
            try:
                score=m.run(obj,manifest)
                row.update(matched=score["exact_bytes"],relocations=score["relocations"],literal_bytes=score["verified_literal_bytes"])
            except ValueError as e: row["error"]=str(e)
        rows.append(row)
        print(row,flush=True)
(OUT/"results.json").write_text(json.dumps(rows,indent=2))
