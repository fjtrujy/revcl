#!/usr/bin/env python3
"""Recover call metadata using verified array growth/copy and original type masks."""
import argparse,itertools,json,re,subprocess,sys
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
VUC=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(VUC/"scripts"))
import match_probe as m
base=(VUC/"probes/TranslateCallInfoReconstructionNov23.cpp").read_text()
cfg={"function":"_Z17TranslateCallInfoP10ASTFunCall","address":"0x0806ab10","size":644,
     "relocations":{"_Znaj":"0x080499ac","memcpy":"0x080498ac"}}
def source(grow,copy,loop,mask,append):
    start=base.index("    void Add(");end=base.index("\n};",start)
    methods="""    void Resize(int expanded) {
        int previous=size;
        T *old=data;
        data=new T[expanded];
        if(old) __builtin_memcpy(data,old,previous*sizeof(T));
        capacity=expanded;
        size=previous;
    }
    void Add(const T &value) {
        if(size>=capacity) Resize(capacity?2*capacity:16);
        data[size++]=value;
    }
    LegacyArray(const LegacyArray &other): size(0),capacity(0),data(0) {
        if(other.capacity) {
            int expanded=other.capacity;
            int previous=other.size;
            T *old=other.data;
            data=new T[expanded];
            if(old) __builtin_memcpy(data,old,previous*sizeof(T));
            capacity=expanded;
            size=previous;
        }
    }"""
    if grow==1:methods=methods.replace("capacity=expanded;\n        size=previous;","size=previous;\n        capacity=expanded;")
    if grow==2:methods=methods.replace("void Resize(","inline __attribute__((always_inline)) void Resize(").replace("void Add(","inline __attribute__((always_inline)) void Add(")
    if copy==1:methods=methods.replace("capacity=expanded;\n            size=previous;","size=previous;\n            capacity=expanded;")
    if copy==2:methods=methods.replace("LegacyArray(const LegacyArray &other)","inline __attribute__((always_inline)) LegacyArray(const LegacyArray &other)")
    if append==1:methods=methods.replace("data[size++]=value;","data[size]=value; ++size;")
    elif append==2:methods=methods.replace("data[size++]=value;","T &slot=data[size]; ++size; slot=value;")
    s=base[:start]+methods+base[end:]
    old="""    FunctionSignature *signature = call->callee->signature;
    for (int i=0; i<call->argumentCount; ++i) {
        Type &type = signature->parameters.begin[i];
        format.Add(type.lane[1]);
        unsigned int entry = 0;
        if (type.kind == 3)
            entry = 1;
        else if ((type.kind & 0x104) == 0x104)
            entry = 15;
        flags.Add(entry);
    }
    return IR::FunCallInfo((signature->flags & 6) != 6, format, flags);"""
    start=[
     "FunctionSignature *signature=call->callee->signature;\n    TypeVector &parameters=signature->parameters;",
     "TypeVector &parameters=call->callee->signature->parameters;",
     "TypeVector *parameters=&call->callee->signature->parameters;",
    ][loop]
    param="parameters->begin[i]" if loop==2 else "parameters.begin[i]"
    condition=["else if ((type.kind & 4) && !(type.kind & 256)) entry=15;",
      "else if (type.kind & 4) { if (!(type.kind & 256)) entry=15; }",
      "else if ((type.kind & 0x104)==4) entry=15;"][mask]
    body=f"""    {start}
    for(int i=0;i<call->argumentCount;++i) {{
        format.Add({param}.lane[1]);
        Type &type={param};
        unsigned entry=0;
        if(type.kind==3) entry=1;
        {condition}
        flags.Add(entry);
    }}
    return IR::FunCallInfo((call->callee->signature->flags & 6)!=6,format,flags);"""
    assert old in s
    return s.replace(old,body)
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
    cases=list(itertools.product(range(3),range(3),range(3),range(3),range(3)))
    cases.sort(key=lambda x:(sum(x),x))
    with ThreadPoolExecutor(max_workers=2) as pool:
        for row in pool.map(lambda x:run(x,a.compiler,a.out),cases):
            print(row,flush=True);rows.append(row)
            (a.out/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
if __name__=="__main__":main()
