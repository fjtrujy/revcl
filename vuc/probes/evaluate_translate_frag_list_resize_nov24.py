#!/usr/bin/env python3
"""Replay original list growth with the authenticated diagnostic-stack model."""
import argparse,itertools,json,re,subprocess,sys
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
VUC=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(VUC/"scripts"))
import match_probe as m
cfgs=[json.loads((VUC/"config"/f"translate_frag_list_{n}_oct14_probe.json").read_text()) for n in ("var","decl")]
head="""struct ASTDecl {};
struct ASTVarDecl : ASTDecl {};
namespace IR { struct Fragment_Data; }
IR::Fragment_Data *TranslateFrag(ASTDecl *);
template<class T> struct ASTNodeList {
 int length,capacity; T *entries;
 ASTNodeList(): length(0),capacity(0),entries(0) {}
 void Resize(int expanded) {
   int previous=length;
   T *old=entries;
   entries=new T[expanded];
   if(old) __builtin_memcpy(entries,old,previous*sizeof(T));
   capacity=expanded;
   length=previous;
 }
 void Add(const T &item) {
   if(length>=capacity) Resize(capacity?2*capacity:16);
   entries[length++]=item;
 }
};
"""
def source(grow,loop,append,owner):
    h=head
    if grow==1:h=h.replace("void Resize(","inline __attribute__((always_inline)) void Resize(").replace("void Add(","inline __attribute__((always_inline)) void Add(")
    elif grow==2:h=h.replace("if(old) __builtin_memcpy(entries,old,previous*sizeof(T));","if(old) __builtin_memcpy(entries,old,length*sizeof(T));")
    elif grow==3:h=h.replace("int previous=length;","int previous=length;").replace("capacity=expanded;\n   length=previous;","length=previous;\n   capacity=expanded;")
    if append==1:h=h.replace("entries[length++]=item;","T &slot=entries[length]; ++length; slot=item;")
    elif append==2:h=h.replace("void Add(const T &item)","void Add(T item)")
    elif append==3:h=h.replace("entries[length++]=item;","int old=length++; entries[old]=item;")
    expr=["result.Add(TranslateFrag(input.entries[i]));","IR::Fragment_Data *item=TranslateFrag(input.entries[i]); result.Add(item);","result.Add(TranslateFrag(input.entries[i++]));","IR::Fragment_Data *item=TranslateFrag(input.entries[i++]); result.Add(item);"][loop%4]
    if loop<2:body="for(int i=0;i<input.length;++i) { "+expr+" }"
    elif loop<4:body="for(int i=0;i<input.length;) { "+expr+" }"
    else:body="int i=0; while(i<input.length) { "+expr+" ++i; }"
    h+="template<class T> ASTNodeList<IR::Fragment_Data *> TranslateFragList(ASTNodeList<T> &input) { ASTNodeList<IR::Fragment_Data *> result; "+body+" return result; }\n"
    if owner!=1:h+="template ASTNodeList<IR::Fragment_Data *> TranslateFragList<ASTVarDecl *>(ASTNodeList<ASTVarDecl *> &);\n"
    if owner!=0:h+="template ASTNodeList<IR::Fragment_Data *> TranslateFragList<ASTDecl *>(ASTNodeList<ASTDecl *> &);\n"
    return h
def run(item,compiler,out):
    g,l,a,o,f=item;key="-".join(map(str,item));src=out/(key+".cpp");src.write_text(source(g,l,a,o));obj=out/(key+".o")
    flags=["-O2","-frename-registers"]+([["-falign-jumps=4"],["-falign-jumps=8"],["-fno-reorder-blocks"]][f-1] if f else [])
    row=dict(key=key,flags=flags)
    cp=subprocess.run([compiler,*flags,"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if cp.returncode:return dict(row,error=cp.stderr[-300:])
    nm=subprocess.check_output(["nm","-S","--defined-only",str(obj)],text=True)
    for j,cfg in enumerate(cfgs):
        hit=re.search(r"^\w+ (\w+) \w "+re.escape(cfg["function"])+r"$",nm,re.M)
        if not hit:continue
        r={"size":int(hit[1],16)};row[str(j)]=r
        if r["size"]==cfg["size"]:
            try:
                p=out/(key+f"-{j}.json");p.write_text(json.dumps(dict(cfg,source=str(src),flags=flags),indent=2)+"\n")
                s=m.run(obj,p);r.update(matched=s["exact_bytes"],relocations=s["relocations"],diffs=s["different_offsets"])
            except ValueError as e:r["error"]=str(e)
    return row
def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("--compiler",required=True);p.add_argument("--out",type=Path,required=True);a=p.parse_args()
    a.out.mkdir(parents=True,exist_ok=True);rows=[]
    cases=list(itertools.product(range(4),range(6),range(4),[2],range(4)))
    with ThreadPoolExecutor(max_workers=2) as pool:
        for row in pool.map(lambda x:run(x,a.compiler,a.out),cases):
            print(row,flush=True);rows.append(row)
            (a.out/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
if __name__=="__main__":main()
