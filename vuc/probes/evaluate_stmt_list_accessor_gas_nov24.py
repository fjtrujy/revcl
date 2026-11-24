#!/usr/bin/env python3
"""Real sequence constructor references and statement-list indexing."""
import argparse,itertools,json,re,subprocess,sys
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
VUC=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(VUC/"scripts"))
import match_probe as m
cfg=json.loads((VUC/"config/translate_stmt_list_partial_oct14_probe.json").read_text())
head="""struct ASTStmt;
template<class T> struct ASTNodeList {
 int length,capacity; T *entries;
 T &operator[](int i) { return entries[i]; }
};
namespace IR {
struct Stmt_Data { virtual void zzzzMakeRTTIWork(); int kind; Stmt_Data(int k):kind(k) {} };
struct Seq_Data : Stmt_Data {
 Stmt_Data *first,*second;
 Seq_Data(Stmt_Data *a, Stmt_Data *b):Stmt_Data(1),first(a),second(b) {}
};
}
IR::Stmt_Data *Translate(ASTStmt *);
"""
def source(access,ctor,loop,branch):
    h=head
    if ctor==1:h=h.replace("Stmt_Data *a, Stmt_Data *b","Stmt_Data *const &a, Stmt_Data *b")
    elif ctor==2:h=h.replace("Stmt_Data *a, Stmt_Data *b","Stmt_Data *const &a, Stmt_Data *const &b")
    elif ctor==3:h=h.replace("Stmt_Data *a, Stmt_Data *b","Stmt_Data *&a, Stmt_Data *&b")
    value=["statements.entries[i]","statements[i]","expr","expr"][access]
    init=["","","ASTStmt *const &expr=statements.entries[i]; ","ASTStmt *&expr=statements[i]; "][access]
    content=init+f"IR::Stmt_Data *item=Translate({value}); "
    branch_forms=[
     "if (item) { if(result) result=new IR::Seq_Data(result,item); else result=item; }",
     "if (item) { if(__builtin_expect(result!=0,0)) result=new IR::Seq_Data(result,item); else result=item; }",
     "if (__builtin_expect(item!=0,1)) { if(__builtin_expect(result!=0,0)) result=new IR::Seq_Data(result,item); else result=item; }",
     "if (item) { if(!result) result=item; else result=new IR::Seq_Data(result,item); }",
     "if (__builtin_expect(item!=0,0)) { if(__builtin_expect(result!=0,0)) result=new IR::Seq_Data(result,item); else result=item; }",
    ]
    content+=branch_forms[branch]
    forms=[
      "for(int i=0;i<statements.length;++i) { "+content+" }",
      "int i=0; if (__builtin_expect(i<statements.length,0)) do { "+content+" } while(++i<statements.length);",
      "int i=0; if (__builtin_expect(i<statements.length,1)) do { "+content+" } while(++i<statements.length);",
      "int i=0; if(i>=statements.length) return result; do { "+content+" } while(++i<statements.length);",
      "int i=0; if (__builtin_expect(i>=statements.length,1)) return result; do { "+content+" } while(++i<statements.length);",
      "int i=0; while(i<statements.length) { "+content+" ++i; }",
    ]
    return h+"IR::Stmt_Data *Translate(ASTNodeList<ASTStmt *> &statements) { IR::Stmt_Data *result=0; "+forms[loop]+" return result; }\n"
def run(item,compiler,out):
    key="-".join(map(str,item));src=out/(key+".cpp");src.write_text(source(*item[:4]));obj=out/(key+".o")
    flags=["-O2"]+(["-frename-registers"] if item[4] else [])
    r=dict(key=key,flags=flags)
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
    cases=list(itertools.product(range(4),range(4),range(6),range(5),range(2)))
    cases.sort(key=lambda x:(sum(x),x))
    with ThreadPoolExecutor(max_workers=2) as pool:
        for row in pool.map(lambda x:run(x,a.compiler,a.out),cases):
            print(row,flush=True);rows.append(row)
            (a.out/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
if __name__=="__main__":main()
