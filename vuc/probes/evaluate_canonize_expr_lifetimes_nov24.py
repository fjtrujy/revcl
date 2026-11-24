#!/usr/bin/env python3
"""Test real source lifetimes and GCC frequency-sensitive prologue selection."""
from evaluate_canonize_expr_nov24 import VUC, m, config
import itertools
import json
from pathlib import Path
import re
import subprocess
from concurrent.futures import ThreadPoolExecutor
OUT=Path("/tmp/vuc-canonize-expr-lifetimes-nov24"); OUT.mkdir(exist_ok=True)
manifest=OUT/"manifest.json"; manifest.write_text(json.dumps(config,indent=2))
base=(VUC/"probes/CanonizeExprFreshNov24.cpp").read_text()
def run(params):
    copy,loop,channels,pred,ret=params
    code=base
    if copy:
        code=code.replace("ConstExpr_Data(Type_Data *t, Expr_Data *e):Expr_Data(6),type(t),expr(e) {}","ConstExpr_Data(const ConstExpr_Data &c):Expr_Data(6),type(c.type),expr(c.expr) {}")
        code=code.replace("new ConstExpr_Data(c->type,c->expr)","new ConstExpr_Data(*c)")
        code=code.replace("UnOperator_Data *o, Expr_Data *e","UnOperator_Data *const &o, Expr_Data *e")
    if loop:
        code=code.replace("for (int i=0; i<args.length; ++i)\n            args.entries[i]=Canonize_Reduce(args.entries[i]);","for (int i=0; i<args.length;) {\n            int index=i++;\n            args.entries[index]=Canonize_Reduce(args.entries[index]);\n        }")
    if channels:
        code=code.replace("void *channels","unsigned channels").replace("void *const &","const unsigned &")
        code=code.replace("return new Reg_Data(text,channels);","return new Reg_Data(text,r->channels);",2)
    if ret:
        code=code.replace("    } else if (expr->kind == 4) {","        return expr;\n    } else if (expr->kind == 4) {").replace("    } else if (expr->kind == 0) {","        return expr;\n    } else if (expr->kind == 0) {").replace("    } else if (expr->kind == 2) {","        return expr;\n    } else if (expr->kind == 2) {")
    if pred:
        kind,expected=pred
        cond=f"expr->kind == {kind}"
        code=code.replace("if ("+cond+")",f"if (__builtin_expect({cond}, {expected}))")
    key=f"c{copy}-l{loop}-ch{channels}-p{pred}-r{ret}".replace(" ","")
    src=OUT/(key+".cpp");src.write_text(code);obj=OUT/(key+".o")
    flags=["-O2","-frename-registers"]
    cp=subprocess.run(["/tmp/vuc-binutils215/g++-jan25-as215",*flags,"-I",str(VUC/"probes"),"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if cp.returncode:return dict(key=key,error=cp.stderr[-600:])
    nm=subprocess.check_output(["nm","-S",str(obj)],text=True)
    size=int(re.search(r"^\w+ (\w+) T "+config["function"],nm,re.M)[1],16)
    row=dict(key=key,flags=flags,size=size)
    if size==955:
        try:
            score=m.run(obj,manifest);row.update(matched=score["exact_bytes"],relocations=score["relocations"],literal_bytes=score["verified_literal_bytes"])
        except ValueError as e:row["error"]=str(e)
    return row
if __name__=="__main__":
    rows=[]
    with ThreadPoolExecutor(max_workers=4) as pool:
        for row in pool.map(run,itertools.product(range(2),[1],range(2),[None,(0,1),(2,1),(4,0),(5,1),(6,0)],range(2))):
            print(row,flush=True);rows.append(row)
    (OUT/"results.json").write_text(json.dumps(rows,indent=2))
