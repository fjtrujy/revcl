#!/usr/bin/env python3
"""Recover expression/string list translation using verified pointer-list growth."""
import argparse,itertools,json,re,subprocess,sys
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
VUC=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(VUC/"scripts"))
import match_probe as m
base=subprocess.check_output(["git","show","9e804cd6:vuc/src/TranslateFragLists.cpp"],cwd=VUC.parent,text=True)
head,body=base.split("template <class T>\nASTNodeList<IR::Fragment_Data *> TranslateFragList",1)
frag=(VUC/"src/TranslateFrag.cpp").read_text()
frag=frag[frag.index('#include'):]
configs={k:json.loads((VUC/"config"/v).read_text()) for k,v in [("expr","translate_expr_list_oct14_probe.json"),("string","translate_frag_list_string_oct14_probe.json")]}
def source(target,grow,loop,append,owner):
    h=head.replace("struct ASTDecl {};","struct ASTExpr {};\nstruct ASTDecl {};")
    if grow==1:h=h.replace("capacity = expanded;\n        length = previous;","length = previous;\n        capacity = expanded;")
    elif grow==2:h=h.replace("previous * sizeof(T)","length * sizeof(T)")
    elif grow==3:h=h.replace("void Resize(","inline __attribute__((always_inline)) void Resize(").replace("void Add(","inline __attribute__((always_inline)) void Add(")
    if append==1:h=h.replace("entries[length++] = item;","T &slot = entries[length]; ++length; slot = item;")
    elif append==2:h=h.replace("const T &item","T item")
    elif append==3:h=h.replace("entries[length++] = item;","int old = length++; entries[old] = item;")
    if target=="expr":
        h=h.replace("namespace IR { struct Fragment_Data; }","namespace IR { struct Fragment_Data; struct Expr_Data; }\nIR::Expr_Data *Translate(ASTExpr *, unsigned, int);")
        decl="ASTNodeList<IR::Expr_Data *> Translate(ASTNodeList<ASTExpr *> &input)"
        call="Translate(input.entries[i], 0x3c00, 0)"
        typ="IR::Expr_Data *"
    else:
        h=frag.replace("IR::Fragment_Data *TranslateFrag(const MLGameString &name)", "inline IR::Fragment_Data *TranslateFrag(const MLGameString &name)")+"\n"+h
        decl="template <class T> ASTNodeList<IR::Fragment_Data *> TranslateFragList(ASTNodeList<T> &input)"
        call="TranslateFrag(input.entries[i])" if owner else "new IR::Fragment_Data(input.entries[i])"
        typ="IR::Fragment_Data *"
    expr=[f"result.Add({call});",f"{typ} item = {call}; result.Add(item);",f"result.Add({call.replace('[i]','[i++]')});",f"{typ} item = {call.replace('[i]','[i++]')}; result.Add(item);",f"{typ} item = {call}; ++i; result.Add(item);"][loop]
    control="for (int i=0; i<input.length; ++i)" if loop<2 else "for (int i=0; i<input.length;)"
    fn=decl+" { ASTNodeList<"+typ+"> result; "+control+" { "+expr+" } return result; }\n"
    if target=="string":
        fn+="template ASTNodeList<IR::Fragment_Data *> TranslateFragList<MLGameString>(ASTNodeList<MLGameString> &);\n"
        if owner:fn+="template ASTNodeList<IR::Fragment_Data *> TranslateFragList<ASTVarDecl *>(ASTNodeList<ASTVarDecl *> &);\ntemplate ASTNodeList<IR::Fragment_Data *> TranslateFragList<ASTDecl *>(ASTNodeList<ASTDecl *> &);\n"
    elif owner:fn+="template <class T>\nASTNodeList<IR::Fragment_Data *> TranslateFragList"+body
    return h+fn
def run(item,compiler,out):
    target,g,l,a,o,f=item;key="-".join(map(str,item));src=out/(key+".cpp");src.write_text(source(target,g,l,a,o));obj=out/(key+".o")
    flags=[["-O2","-frename-registers"],["-O2"],["-O2","-frename-registers","-finline-functions"],["-O2","-frename-registers","-fno-reorder-blocks"],["-O2","-frename-registers","-falign-jumps=1"]][f]
    row=dict(key=key,target=target,flags=flags)
    cp=subprocess.run([compiler,*flags,"-I",str(VUC/"src"),"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if cp.returncode:return dict(row,error=cp.stderr[-350:])
    cfg=configs[target]
    nm=subprocess.check_output(["nm","-S","--defined-only",str(obj)],text=True)
    hit=re.search(r"^\w+ (\w+) \w "+re.escape(cfg["function"])+r"$",nm,re.M)
    if not hit:return dict(row,error="symbol not emitted")
    row["size"]=int(hit[1],16)
    if row["size"]==cfg["size"]:
        try:
            p=out/(key+".json");p.write_text(json.dumps(dict(cfg,source=str(src),flags=flags),indent=2)+"\n")
            s=m.run(obj,p);row.update(matched=s["exact_bytes"],relocations=s["relocations"],diffs=s["different_offsets"])
        except ValueError as e:row["error"]=str(e)
    return row
def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("--compiler",required=True);p.add_argument("--out",type=Path,required=True);a=p.parse_args()
    a.out.mkdir(parents=True,exist_ok=True);rows=[]
    cases=list(itertools.product(["string"],range(4),range(5),range(4),range(2),range(5)))
    # Prefer ordinary real owner and default historical flags first.
    cases.sort(key=lambda x:(sum(x[1:]),x[0],x[1:]))
    with ThreadPoolExecutor(max_workers=2) as pool:
        for row in pool.map(lambda x:run(x,a.compiler,a.out),cases):
            print(row,flush=True);rows.append(row)
            (a.out/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
if __name__=="__main__":main()
