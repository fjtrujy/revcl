#!/usr/bin/env python3
"""Test actual expression AST context lifetimes and authenticated dispatch table."""
from evaluate_bind_lval_nov24 import VUC,m
import itertools,json,re,subprocess
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
OUT=Path("/tmp/vuc-bind-expr-nov24");OUT.mkdir(exist_ok=True)
base=(VUC/"probes/BindASTExprFreshNov24.cpp").read_text()
config={"function":"_Z4BindP7ASTExprR11SymbolTable","address":"0x0804b830","size":959,
"relocations":{".rodata":"0x080723a0","_Z4BindP7ASTExprR11SymbolTable":"0x0804b830","_Z4BindP11ASTLValExprR11SymbolTable":"0x0804bbf0","_Z4BindP10ASTFunCallR11SymbolTable":"0x0804aad0","_Znaj":"0x080499ac","_Unwind_Resume":"0x0804998c","matchStack":"0x0808abe4"},
"verified_reference_objects":{".bss":{"matchStack":"0x0808abe4"}},
"relocation_jump_tables":{".rodata":{"address":"0x080723a0","entries":6}}}
manifest=OUT/"manifest.json";manifest.write_text(json.dumps(config,indent=2))
def run(params):
    add,scope,case,align=params
    code=base
    if add==1:code=code.replace("entries[previous]=node;\n        ++length;","entries[length++]=node;")
    if add==2:code=code.replace("entries[previous]=node;\n        ++length;","ASTNode *&slot=entries[length]; slot=node;\n        ++length;")
    if add==3:code=code.replace("int previous=length;\n        if (previous>=capacity) {","if (length>=capacity) {\n            int previous=length;").replace("entries[previous]=node;\n        ++length;","entries[length++]=node;")
    if scope==1:code=code.replace("Add(ASTNode *const &node)","Add(ASTNode *node)")
    if scope==2:code=code.replace("explicit ScopedNode(ASTNode *node)","explicit ScopedNode(ASTExpr *node)")
    if case:
        code=code.replace("        break;","        return;")
    key="-".join(map(str,params));src=OUT/(key+".cpp");src.write_text(code);obj=OUT/(key+".o")
    flags=["-O2","-frename-registers"]+([] if not align else ["-falign-jumps="+str(align)])
    cp=subprocess.run(["/tmp/vuc-binutils215/g++-jan25-as215",*flags,"-I",str(VUC/"probes"),"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if cp.returncode:return dict(key=key,error=cp.stderr[-400:])
    nm=subprocess.check_output(["nm","-S",str(obj)],text=True);size=int(re.search(r"^\w+ (\w+) T "+config["function"],nm,re.M)[1],16)
    row=dict(key=key,flags=flags,size=size)
    if size==959:
        try:
            score=m.run(obj,manifest);row.update(matched=score["exact_bytes"],relocations=score["relocations"],jump_table_bytes=score["verified_jump_table_bytes"])
        except ValueError as e:row["error"]=str(e)
    return row
if __name__=="__main__":
    rows=[]
    with ThreadPoolExecutor(max_workers=4) as pool:
        for row in pool.map(run,itertools.product(range(4),range(3),range(2),[0,4,8])):
            print(row,flush=True);rows.append(row)
    (OUT/"results.json").write_text(json.dumps(rows,indent=2))
