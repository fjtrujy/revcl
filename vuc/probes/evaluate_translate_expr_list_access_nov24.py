#!/usr/bin/env python3
"""Test real accessors and argument evaluation in expression list lowering."""
import argparse,itertools,json,re,subprocess,sys
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
VUC=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(VUC/"scripts"))
import match_probe as m
cfg=json.loads((VUC/"config/translate_expr_list_gas_configured_partial_nov24.json").read_text())
base=(VUC/"probes/TranslateExprListGasNov24.cpp").read_text()
def source(access,args,grow,append):
    s=base
    if grow==1:s=s.replace("length = previous;\n        capacity = expanded;","capacity = expanded;\n        length = previous;")
    if grow==2:s=s.replace("length = previous;\n        capacity = expanded;","capacity = expanded;\n        length = previous;").replace("int previous = length;","const int previous = length;")
    if append==1:s=s.replace("entries[length++] = item;","T &slot=entries[length]; ++length; slot=item;")
    if append==2:s=s.replace("entries[length++] = item;","int previous=length++; entries[previous]=item;")
    if access:
        methods=["","T &operator[](int i) {return entries[i];}","T operator[](int i) const {return entries[i];}","const T &operator[](int i) const {return entries[i];}","T &Get(int i) {return entries[i];}","T Get(int i) {return entries[i];}"]
        s=s.replace("    void Resize(int expanded)", "    "+methods[access]+"\n    void Resize(int expanded)")
    value="input.entries[i]" if access==0 else ("input[i]" if access<=3 else "input.Get(i)")
    call=f"Translate({value}, 0x3c00, 0)"
    bodies=[
       f"result.Add({call});",
       f"ASTExpr *expr={value}; result.Add(Translate(expr,0x3c00,0));",
       f"ASTExpr *const &expr={value}; result.Add(Translate(expr,0x3c00,0));",
       f"unsigned mask=0x3c00; int mode=0; ASTExpr *expr={value}; result.Add(Translate(expr,mask,mode));",
       f"ASTExpr *expr={value}; unsigned mask=0x3c00; int mode=0; result.Add(Translate(expr,mask,mode));",
       f"IR::Expr_Data *item={call}; result.Add(item);",
       f"ASTExpr *expr={value}; IR::Expr_Data *item=Translate(expr,0x3c00,0); result.Add(item);",
       f"result.Add(Translate({value}));"
    ]
    if args==7:s=s.replace("Translate(ASTExpr *, unsigned, int);","Translate(ASTExpr *, unsigned=0x3c00, int=0);")
    return s.replace("result.Add(Translate(input.entries[i], 0x3c00, 0));","{ "+bodies[args]+" }")
def run(item,compiler,out):
    a,b,g,p,f=item;key="-".join(map(str,item));src=out/(key+".cpp");src.write_text(source(a,b,g,p));obj=out/(key+".o")
    flags=["-O2","-frename-registers"]+([["-fno-sched-interblock"],["-fno-sched-spec"],["-fno-cse-follow-jumps"],["-fno-cse-skip-blocks"]][f-1] if f else [])
    row=dict(key=key,flags=flags)
    cp=subprocess.run([compiler,*flags,"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if cp.returncode:return dict(row,error=cp.stderr[-300:])
    nm=subprocess.check_output(["nm","-S","--defined-only",str(obj)],text=True)
    hit=re.search(r"^\w+ (\w+) \w "+re.escape(cfg["function"])+r"$",nm,re.M)
    if not hit:return dict(row,error="missing symbol")
    row["size"]=int(hit[1],16)
    if row["size"]==cfg["size"]:
        try:
            path=out/(key+".json");path.write_text(json.dumps(dict(cfg,source=str(src),flags=flags),indent=2)+"\n")
            s=m.run(obj,path);row.update(matched=s["exact_bytes"],relocations=s["relocations"],diffs=s["different_offsets"])
        except ValueError as e:row["error"]=str(e)
    return row
def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("--compiler",required=True);p.add_argument("--out",type=Path,required=True);a=p.parse_args()
    a.out.mkdir(parents=True,exist_ok=True);rows=[]
    cases=list(itertools.product(range(6),range(8),range(2),range(3),[0]))
    with ThreadPoolExecutor(max_workers=2) as pool:
        for row in pool.map(lambda x:run(x,a.compiler,a.out),cases):
            print(row,flush=True);rows.append(row)
            (a.out/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
if __name__=="__main__":main()
