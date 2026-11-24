#!/usr/bin/env python3
"""Preserve the genuine standalone call printer; vary consumed child/list lifetimes."""
from evaluate_print_expr_ownership_nov24 import VUC,m,config,map_data,source
from pathlib import Path
import itertools,json,re,subprocess
from concurrent.futures import ThreadPoolExecutor
OUT=Path("/tmp/vuc-print-expr-call-lifetime-nov24");OUT.mkdir(exist_ok=True)
base=source(8,0,0)
body='''    Print(call->callee,output);
    output << "(";
    Print(call->arguments,output,", ");
    output << ")";'''
assert body in base
callee_forms=[
("", "call->callee"),
("ASTLValExpr *target=call->callee;","target"),
("ASTLValExpr *const &target=call->callee;","target"),
("ASTFunCall &target=*call;","target.callee"),
]
list_forms=[
("", "call->arguments"),
("ASTNodeList<ASTExpr *> &args=call->arguments;","args"),
("ASTNodeList<ASTExpr *> *args=&call->arguments;","*args"),
]
def run(params):
    callee,args,pos,out,snap=params
    cdef,cval=callee_forms[callee];adef,aval=list_forms[args]
    before=[cdef]+([adef] if pos==0 else [])
    after=[adef] if pos else []
    if out:
        before.insert(0,"std::ostream &stream=output;")
    stream="stream" if out else "output"
    lines=before+[f"Print({cval},{stream});",f'{stream} << "(";']+after+[f'Print({aval},{stream},", ");',f'{stream} << ")";']
    code=base.replace(body,"\n".join("    "+line for line in lines if line))
    key=f"c{callee}-a{args}-p{pos}-o{out}-{snap}"
    src=OUT/(key+".cpp");src.write_text(code);obj=OUT/(key+".o")
    flags=["-O2","-frename-registers","-finline-functions"]
    cp=subprocess.run(["/tmp/vuc-binutils215/g++-"+snap+"-as215",*flags,"-I",str(VUC/"probes"),"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if cp.returncode:return dict(key=key,error=cp.stderr[-400:])
    nm=subprocess.check_output(["nm","-S",str(obj)],text=True);size=int(re.search(r"^\w+ (\w+) T "+config["function"],nm,re.M)[1],16)
    row=dict(key=key,flags=flags,compiler=snap,size=size)
    if size==config["size"]:
        try:
            c=map_data(obj);path=OUT/(key+".json");path.write_text(json.dumps(c,indent=2))
            score=m.run(obj,path);row.update(matched=score["exact_bytes"],relocations=score["relocations"],literals=score["verified_literal_bytes"],table=score["verified_jump_table_bytes"])
        except ValueError as e:row["error"]=str(e)
    return row
if __name__=="__main__":
    params=list(itertools.product(range(4),range(3),range(2),range(2),["jan25"]))
    rows=[]
    with ThreadPoolExecutor(max_workers=4) as pool:
        for row in pool.map(run,params):
            print(row,flush=True);rows.append(row)
    (OUT/"results.json").write_text(json.dumps(rows,indent=2))
