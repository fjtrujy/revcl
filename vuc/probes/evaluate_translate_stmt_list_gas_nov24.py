#!/usr/bin/env python3
"""Reconstruct actual IR sequence hierarchy and loop ownership."""
import argparse,itertools,json,re,subprocess,sys
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
VUC=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(VUC/"scripts"))
import match_probe as m
cfg=json.loads((VUC/"config/translate_stmt_list_partial_oct14_probe.json").read_text())
head="""#include "ASTNodeList.h"
namespace IR {
struct Data { virtual void zzzzMakeRTTIWork(); int kind; Data(int k): kind(k) {} };
struct Stmt_Data : Data { Stmt_Data(int k): Data(k) {} };
struct Seq_Data : Stmt_Data {
    virtual void zzzzMakeRTTIWork();
    Stmt_Data *first, *second;
    Seq_Data(Stmt_Data *a, Stmt_Data *b): Stmt_Data(1), first(a), second(b) {}
};
}
IR::Stmt_Data *Translate(ASTStmt *);
"""
def source(h,loop,branch,ctor):
    header=head
    if ctor==1:header=header.replace("first(a), second(b) {}","first(a), second(b) {}")
    elif ctor==2:header=header.replace(", first(a), second(b) {}", " { first=a; second=b; }")
    elif ctor==3:header=header.replace(", first(a), second(b) {}", " { second=b; first=a; }")
    if h==1:header=header.replace("virtual void zzzzMakeRTTIWork(); int kind;","int kind;").replace("struct Stmt_Data : Data {","struct Stmt_Data : Data { virtual void zzzzMakeRTTIWork();")
    if h==2:header=header.replace("virtual void zzzzMakeRTTIWork(); int kind;","int kind;").replace("struct Seq_Data : Stmt_Data {","struct Seq_Data : Stmt_Data {")
    body=[
      "if (item) { if (result) result=new IR::Seq_Data(result,item); else result=item; }",
      "if (item) { if (!result) result=item; else result=new IR::Seq_Data(result,item); }",
      "if (item) result=result?new IR::Seq_Data(result,item):item;",
      "if (__builtin_expect(item != 0, 0)) { if (__builtin_expect(result != 0, 0)) result=new IR::Seq_Data(result,item); else result=item; }",
      "if (item) { if (__builtin_expect(result != 0, 0)) result=new IR::Seq_Data(result,item); else result=item; }",
      "if (__builtin_expect(item != 0, 1)) { if (__builtin_expect(result != 0, 0)) result=new IR::Seq_Data(result,item); else result=item; }",
      "if (!item) continue; if (!result) result=item; else result=new IR::Seq_Data(result,item);"
    ][branch]
    loops=["for(int i=0;i<statements.length;++i)", "for(int i=0;__builtin_expect(i<statements.length,1);++i)", "for(int i=0;__builtin_expect(i<statements.length,0);++i)"]
    if loop<3:code=loops[loop]+" { IR::Stmt_Data *item=Translate(statements.entries[i]); "+body+" }"
    else:code="int i=0; if(i<statements.length) do { IR::Stmt_Data *item=Translate(statements.entries[i]); "+body+" } while(++i<statements.length);"
    if h==2:code=code.replace("new IR::Seq_Data(result,item)","(IR::Stmt_Data*)new IR::Seq_Data(result,item)")
    return header+"IR::Stmt_Data *Translate(ASTNodeList<ASTStmt *> &statements) { IR::Stmt_Data *result=0; "+code+" return result; }\n"
def run(item,compiler,out):
    h,l,b,c,rename=item;key="-".join(map(str,item));src=out/(key+".cpp");src.write_text(source(h,l,b,c));obj=out/(key+".o")
    flags=["-O2"]+(["-frename-registers"] if rename else [])
    r=dict(key=key,flags=flags)
    cp=subprocess.run([compiler,*flags,"-I",str(VUC/"src"),"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if cp.returncode:return dict(r,error=cp.stderr[-350:])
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
    with ThreadPoolExecutor(max_workers=2) as pool:
        for row in pool.map(lambda x:run(x,a.compiler,a.out),itertools.product([0,1,2],range(4),range(7),[0,2,3],range(2))):
            rows.append(row);print({k:v for k,v in row.items() if k!="diffs"},flush=True)
            (a.out/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
            if row.get("matched")==119:break
if __name__=="__main__":main()
