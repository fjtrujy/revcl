#!/usr/bin/env python3
"""Real Resize locals, reference access, and inlining ownership controls."""
import argparse,itertools,json,re,subprocess,sys
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
VUC=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(VUC/"scripts"))
import match_probe as m
cfg=json.loads((VUC/"config/translate_expr_list_gas_configured_partial_nov24.json").read_text())
base=(VUC/"probes/TranslateExprListGasNov24.cpp").read_text()
def source(locals_,growth,ref,loop):
    s=base
    old="""        int previous = length;
        T *old = entries;
        entries = new T[expanded];
        if (old)
            __builtin_memcpy(entries, old, previous * sizeof(T));
        length = previous;
        capacity = expanded;"""
    assert old in s
    forms=[
      old,
      old.replace("int previous = length;\n        T *old = entries;","T *old = entries;\n        int previous = length;"),
      old.replace("T *old = entries;","const T *old = entries;"),
      old.replace("int previous = length;","const int previous = length;"),
      old.replace("entries = new T[expanded];","T *data = new T[expanded];\n        entries = data;").replace("memcpy(entries, old","memcpy(data, old"),
      old.replace("length = previous;\n        capacity = expanded;","capacity = expanded;\n        length = previous;"),
      old.replace("length = previous;\n        capacity = expanded;","capacity = expanded;\n        length = previous;").replace("int previous = length;\n        T *old = entries;","T *old = entries;\n        int previous = length;"),
      old.replace("previous * sizeof(T)","length * sizeof(T)"),
      old.replace("length = previous;\n        capacity = expanded;","capacity = expanded;\n        length = previous;").replace("previous * sizeof(T)","length * sizeof(T)"),
      old.replace("if (old)\n            __builtin_memcpy(entries, old, previous * sizeof(T));","if (old) { unsigned bytes = previous * sizeof(T); __builtin_memcpy(entries, old, bytes); }"),
    ]
    s=s.replace(old,forms[locals_])
    g="if (length >= capacity)\n            Resize(capacity ? 2 * capacity : 16);"
    forms=[g,"if (length >= capacity) { int expanded=16; if (capacity) expanded=2*capacity; Resize(expanded); }",
           "if (length >= capacity) { int expanded=capacity*2; if (!capacity) expanded=16; Resize(expanded); }",
           "if (length >= capacity) { if (capacity) Resize(2*capacity); else Resize(16); }",
           "if (length >= capacity) { int expanded=capacity ? 2*capacity : 16; Resize(expanded); }"]
    s=s.replace(g,forms[growth])
    oldcall="result.Add(Translate(input.entries[i], 0x3c00, 0));"
    exprs=["ASTExpr *const &expr=input.entries[i]; result.Add(Translate(expr,0x3c00,0));",
           "ASTExpr *&expr=input.entries[i]; result.Add(Translate(expr,0x3c00,0));",
           "const ASTNodeList<ASTExpr *> &list=input; ASTExpr *const &expr=list.entries[i]; result.Add(Translate(expr,0x3c00,0));",
           "ASTExpr **items=input.entries; ASTExpr *const &expr=items[i]; result.Add(Translate(expr,0x3c00,0));",
           "ASTExpr *const &expr=input.entries[i]; IR::Expr_Data *const &item=Translate(expr,0x3c00,0); result.Add(item);"]
    s=s.replace(oldcall,"{ "+exprs[ref]+" }")
    if loop==1:s=s.replace("for (int i = 0; i < input.length; ++i)","for (int i = 0; __builtin_expect(i < input.length,1); ++i)")
    elif loop==2:s=s.replace("for (int i = 0; i < input.length; ++i)","int i=0; while(i<input.length)").replace("result.Add(Translate(expr,0x3c00,0)); }","result.Add(Translate(expr,0x3c00,0)); ++i; }").replace("result.Add(item); }","result.Add(item); ++i; }")
    return s
def run(item,compiler,out):
    key="-".join(map(str,item));src=out/(key+".cpp");src.write_text(source(*item));obj=out/(key+".o")
    flags=["-O2","-frename-registers"];r=dict(key=key,flags=flags)
    cp=subprocess.run([compiler,*flags,"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if cp.returncode:return dict(r,error=cp.stderr[-300:])
    nm=subprocess.check_output(["nm","-S","--defined-only",str(obj)],text=True)
    hit=re.search(r"^\w+ (\w+) \w "+re.escape(cfg["function"])+r"$",nm,re.M)
    if not hit:return dict(r,error="missing symbol")
    r["size"]=int(hit[1],16)
    if r["size"]==cfg["size"]:
        try:
            p=out/(key+".json");p.write_text(json.dumps(dict(cfg,source=str(src),flags=flags),indent=2)+"\n")
            s=m.run(obj,p);r.update(matched=s["exact_bytes"],relocations=s["relocations"],diffs=s["different_offsets"])
        except ValueError as e:r["error"]=str(e)
    return r
def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("--compiler",required=True);p.add_argument("--out",type=Path,required=True);a=p.parse_args()
    a.out.mkdir(parents=True,exist_ok=True);rows=[]
    cases=list(itertools.product(range(10),range(5),range(5),[0]))
    cases.sort(key=lambda x:(sum(x),x))
    with ThreadPoolExecutor(max_workers=2) as pool:
        for row in pool.map(lambda x:run(x,a.compiler,a.out),cases):
            print(row,flush=True);rows.append(row)
            (a.out/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
if __name__=="__main__":main()
