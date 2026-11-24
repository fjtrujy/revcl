#!/usr/bin/env python3
"""Test genuine inlined member printing and consumed child lifetimes."""
from pathlib import Path
import itertools,json,re,subprocess,sys
from concurrent.futures import ThreadPoolExecutor
VUC=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(VUC/"scripts"))
import match_probe as m
OUT=Path("/tmp/vuc-print-lval-member-owner-nov24");OUT.mkdir(exist_ok=True)
base=(VUC/"probes/PrintASTLValPartialNov24.cpp").read_text()
config=VUC/"config/print_ast_lval_partial_nov24.json"
body='''        Print(member->base, output);
        output << ".";
        Print(member->member, output);'''
assert body in base
def run(params):
    owner,child,flags=params
    code=base
    newbody=body
    if child==1:newbody=newbody.replace("Print(member->base, output);","ASTLValExpr *base=member->base; Print(base, output);")
    elif child==2:newbody=newbody.replace("Print(member->member, output);","ASTLValExpr *name=member->member; Print(name, output);")
    elif child==3:newbody=newbody.replace("Print(member->member, output);","ASTLValExpr *const &name=member->member; Print(name, output);")
    if owner:
        fn="static inline void PrintMember(ASTLValMemExpr *member, std::ostream &output) {\n"+newbody+"\n}\n"
        if owner==2:fn=fn.replace("static inline","static")
        at=code.index("void Print(ASTLValExpr *node,")
        code=code.replace(body,"        PrintMember(member,output);")
        code=code[:at]+fn+code[at:]
    else:code=code.replace(body,newbody)
    key=f"o{owner}-c{child}-"+"-".join(flags)
    src=OUT/(key+".cpp");src.write_text(code);obj=OUT/(key+".o")
    opts=["-O2","-frename-registers",*flags]
    cp=subprocess.run(["/tmp/vuc-binutils215/g++-jan25-as215",*opts,"-I",str(VUC/"probes"),"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if cp.returncode:return dict(key=key,error=cp.stderr[-400:])
    nm=subprocess.check_output(["nm","-S",str(obj)],text=True);size=int(re.search(r"^\w+ (\w+) T _Z5PrintP11ASTLValExprRSo$",nm,re.M)[1],16)
    row=dict(key=key,flags=opts,size=size)
    if size==765:
        try:
            score=m.run(obj,config);row.update(matched=score["exact_bytes"],relocations=score["relocations"],literals=score["verified_literal_bytes"])
        except ValueError as e:row["error"]=str(e)
    return row
if __name__=="__main__":
    rows=[]
    with ThreadPoolExecutor(max_workers=4) as pool:
        for row in pool.map(run,itertools.product(range(3),range(4),[[],["-finline-functions"]])):
            print(row,flush=True);rows.append(row)
    (OUT/"results.json").write_text(json.dumps(rows,indent=2))
