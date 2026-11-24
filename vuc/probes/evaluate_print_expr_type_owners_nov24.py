#!/usr/bin/env python3
"""Reconstruct the real ASTFunCall inheritance and callable owner boundary."""
from evaluate_print_expr_ownership_nov24 import VUC,m,config,map_data,source
from pathlib import Path
import itertools,json,re,subprocess
from concurrent.futures import ThreadPoolExecutor
OUT=Path("/tmp/vuc-print-expr-type-owners-nov24");OUT.mkdir(exist_ok=True)
base=source(8,0,0)
def run(params):
    inherited,accessor,placement,scope=params
    code=base
    if inherited:code=code.replace("struct ASTFunCall { unsigned header[2];","struct ASTFunCall : ASTNode {")
    if accessor==1:
        code=code.replace("ASTNodeList<ASTExpr *> arguments; };","ASTNodeList<ASTExpr *> arguments; ASTLValExpr *GetCallee() const { return callee; } };").replace("call->callee,output","call->GetCallee(),output")
    elif accessor==2:
        code=code.replace("ASTNodeList<ASTExpr *> arguments; };","ASTNodeList<ASTExpr *> arguments; ASTNodeList<ASTExpr *> &GetArguments() { return arguments; } };").replace("call->arguments,output","call->GetArguments(),output")
    if placement:
        a=code.index("void Print(ASTFunCall *call,")
        b=code.index("void Print(ASTExpr *node,",a)
        fun=code[a:b]
        code=code[:a]+"void Print(ASTFunCall *,std::ostream &);\n"+code[b:]+fun
    if scope==1:
        code=code.replace("ScopedNode scope(node);\n            ASTFunCall *call=static_cast<ASTFunCallExpr *>(node)->call;","ASTFunCallExpr *expr=static_cast<ASTFunCallExpr *>(node);\n            ScopedNode scope(expr);\n            ASTFunCall *call=expr->call;")
    elif scope==2:
        code=code.replace("ASTFunCall *call=static_cast<ASTFunCallExpr *>(node)->call;\n            Print(call,output);","Print(static_cast<ASTFunCallExpr *>(node)->call,output);")
    key=f"i{inherited}-a{accessor}-p{placement}-s{scope}"
    src=OUT/(key+".cpp");src.write_text(code);obj=OUT/(key+".o")
    flags=["-O2","-frename-registers","-finline-functions"]
    cp=subprocess.run(["/tmp/vuc-binutils215/g++-jan25-as215",*flags,"-I",str(VUC/"probes"),"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if cp.returncode:return dict(key=key,error=cp.stderr[-400:])
    nm=subprocess.check_output(["nm","-S",str(obj)],text=True);size=int(re.search(r"^\w+ (\w+) T "+config["function"],nm,re.M)[1],16)
    row=dict(key=key,flags=flags,size=size)
    if size==config["size"]:
        try:
            c=map_data(obj);path=OUT/(key+".json");path.write_text(json.dumps(c,indent=2))
            score=m.run(obj,path);row.update(matched=score["exact_bytes"],relocations=score["relocations"],literals=score["verified_literal_bytes"],table=score["verified_jump_table_bytes"])
        except ValueError as e:row["error"]=str(e)
    return row
if __name__=="__main__":
    rows=[]
    with ThreadPoolExecutor(max_workers=4) as pool:
        for row in pool.map(run,itertools.product(range(2),range(3),range(2),range(3))):
            print(row,flush=True);rows.append(row)
    (OUT/"results.json").write_text(json.dumps(rows,indent=2))
