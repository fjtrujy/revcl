#!/usr/bin/env python3
"""Test the original kind-7 alternate statement and correctly typed hash nodes."""
import importlib.util
import itertools
import json
from pathlib import Path
import subprocess
import re
VUC=Path(__file__).resolve().parents[1]
OUT=Path("/tmp/vuc-canonize-stmt-control-flow-nov24")
OUT.mkdir(exist_ok=True)
spec=importlib.util.spec_from_file_location("match",VUC/"scripts/match_probe.py")
m=importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
base=(VUC/"probes/CanonizeStmtInitialPartialNov24.cpp").read_text()
config=json.loads((VUC/"config/canonize_stmt_partial_nov24.json").read_text())
manifest=OUT/"manifest.json"; manifest.write_text(json.dumps(config))
rows=[]
for alternative,node,formatting in itertools.product(range(2),range(3),range(3)):
    code=base
    if alternative:
        code=code.replace("struct If_Data : Stmt_Data { Expr_Data *condition; Stmt_Data *body; };",
                          "struct If_Data : Stmt_Data { Expr_Data *condition; Stmt_Data *body, *otherwise; };")
        code=code.replace("Canonize_Reduce(s->body);\n    } else if (stmt->kind == 6)", "Canonize_Reduce(s->body);\n        if (s->otherwise) Canonize_Reduce(s->otherwise);\n    } else if (stmt->kind == 6)")
    if node:
        start=code.index("struct ConstantBinding")
        end=code.index("void Canonize_Reduce(IR::Stmt_Data *stmt)",start)
        code=code[:start]+code[end:]
        code=code.replace("ConstantBinding *node = new ConstantBinding(name, text, MLHashFun<MLGameString>().Hash(name));",
                          "Env::Node *node = new Env::Node(name, MLHashFun<MLGameString>().Hash(name), text);")
        code=code.replace("reinterpret_cast<ConstantBinding *>(localEnv.heads[index])","localEnv.heads[index]").replace("reinterpret_cast<Env::Node *>(node)","node")
    if node==2:
        # Model a const-reference value constructor using the original
        # template name and member types, with no unrelated declarations.
        code=code.replace('#include "../src/MLHashTable.h"','''template<class Key,class Value,class Hasher,int Buckets>
struct MLHashTable {
    struct Node {
        Key key; unsigned hash; Value value; Node *next;
        Node(const Key &k,unsigned h,const Value &v):key(k),hash(h),value(v) {}
    };
    Node *heads[Buckets];
};''')
    if formatting==1:
        code=code.replace("MLGameString text(MLTempString(\"%d\", value));","MLTempString temporary(\"%d\", value);\n                    MLGameString text(temporary);")
    if formatting==2:
        code=code.replace("MLGameString text(MLTempString(\"%d\", value));","const MLGameString text(MLTempString(\"%d\", value));")
    key=f"if{alternative}-node{node}-fmt{formatting}"
    src=OUT/(key+".cpp"); src.write_text(code)
    for extra in ([],["-falign-jumps=1"],["-falign-jumps=2"],["-falign-jumps=4"],["-falign-jumps=8"]):
        flags=["-O2","-frename-registers",*extra]
        obj=OUT/(key+"-"+(extra[0].split("=")[1] if extra else "default")+".o")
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
