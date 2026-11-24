#!/usr/bin/env python3
"""Investigate original expression constructor and control-flow ownership."""
import importlib.util
import itertools
import json
from pathlib import Path
import re
import subprocess
from concurrent.futures import ThreadPoolExecutor

VUC=Path(__file__).resolve().parents[1]
OUT=Path("/tmp/vuc-canonize-expr-nov24"); OUT.mkdir(exist_ok=True)
spec=importlib.util.spec_from_file_location("match",VUC/"scripts/match_probe.py")
m=importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
base=(VUC/"probes/CanonizeExprFreshNov24.cpp").read_text()
config={"function":"_Z15Canonize_ReducePN2IR9Expr_DataE","address":"0x0804f690","size":955,
"relocations":{"_Z15Canonize_ReducePN2IR9Expr_DataE":"0x0804f690","_Z17Canonize_FoldExprPN2IR9Expr_DataE":"0x080502c0","_Z22Canonize_TryReduceExprIiEbPN2IR9Expr_DataERT_":"0x08050120","_Z22Canonize_TryReduceExprIjEbPN2IR9Expr_DataERT_":"0x0804ffb0","_Z13IsCommutativePN2IR13Operator_DataE":"0x08050c50","_ZN12MLGameStringC1ERK12MLTempString":"0x080717c0","_ZN12MLGameStringC1ERKS_":"0x08071770","_ZN12MLTempStringC1EPKcz":"0x08071bb0","_ZNK12MLGameString5c_strEv":"0x08071800","_ZSt4cout":"0x0808a7a0","_ZStlsISt11char_traitsIcEERSt13basic_ostreamIcT_ES5_PKc":"0x080497bc","_Znwj":"0x080499ec","_ZdlPv":"0x0804973c","_Unwind_Resume":"0x0804998c","error":"0x0808bccc","_ZTVN2IR14ConstExpr_DataE":"0x080724b8","_ZTVN2IR8Reg_DataE":"0x080724e8","_ZTVN2IR9UnOp_DataE":"0x080724d8"},
"verified_reference_objects":{".rodata":{"_ZTVN2IR14ConstExpr_DataE":"0x080724b8","_ZTVN2IR8Reg_DataE":"0x080724e8","_ZTVN2IR9UnOp_DataE":"0x080724d8"},".bss":{"error":"0x0808bccc"}},
"relocation_literals":{".rodata":[{"offset":0,"size":118,"address":"0x080723e0"},{"offset":118,"size":15,"address":"0x0807247f"}]}}
manifest=OUT/"manifest.json"; manifest.write_text(json.dumps(config,indent=2))
def run(params):
    ctor,channels,loop,pred,alignment=params
    code=base
    if ctor:
        code=code.replace("ConstExpr_Data(Type_Data *t, Expr_Data *e):Expr_Data(6),type(t),expr(e) {}","ConstExpr_Data(const ConstExpr_Data &c):Expr_Data(6),type(c.type),expr(c.expr) {}")
        code=code.replace("new ConstExpr_Data(c->type,c->expr)","new ConstExpr_Data(*c)")
        code=code.replace("UnOperator_Data *o, Expr_Data *e","UnOperator_Data *const &o, Expr_Data *e")
    if channels:
        code=code.replace("return new Reg_Data(text,channels);","return new Reg_Data(text,r->channels);",2)
    if loop:
        code=code.replace("args.entries[i]=Canonize_Reduce(args.entries[i]);","{ Expr_Data *reduced=Canonize_Reduce(args.entries[i]);\n            args.entries[i]=reduced; }")
    if pred:
        cond="expr->kind == "+str(pred)
        code=code.replace("if ("+cond+")","if (__builtin_expect("+cond+", 0))")
    flags=["-O2","-frename-registers"]+([] if not alignment else ["-falign-jumps="+str(alignment)])
    key=f"c{ctor}-r{channels}-l{loop}-p{pred}-a{alignment}"
    src=OUT/(key+".cpp"); src.write_text(code)
    obj=OUT/(key+".o")
    result=subprocess.run(["/tmp/vuc-binutils215/g++-jan25-as215",*flags,"-I",str(VUC/"probes"),"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if result.returncode: return dict(key=key,error=result.stderr[-600:])
    nm=subprocess.check_output(["nm","-S",str(obj)],text=True)
    size=int(re.search(r"^\w+ (\w+) T "+config["function"],nm,re.M)[1],16)
    row=dict(key=key,flags=flags,size=size)
    if size==955:
        try:
            score=m.run(obj,manifest); row.update(matched=score["exact_bytes"],relocations=score["relocations"],literal_bytes=score["verified_literal_bytes"])
        except ValueError as e: row["error"]=str(e)
    return row
if __name__=="__main__":
    rows=[]
    with ThreadPoolExecutor(max_workers=4) as pool:
        for row in pool.map(run,itertools.product(range(2),range(2),range(2),[0,2,4,5,6],[0,8])):
            print(row,flush=True); rows.append(row)
    (OUT/"results.json").write_text(json.dumps(rows,indent=2))
