#!/usr/bin/env python3
"""Translate_Translate: recover the real list resize/copy ownership."""
import argparse,itertools,json,re,subprocess,sys
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
VUC=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(VUC/"scripts"))
import match_probe as m
base=(VUC/"probes/TranslateModuleFreshNov23.cpp").read_text()
cfg={"function":"_Z19Translate_TranslateP9ASTModule","address":"0x0806dd90","size":673,
"relocations":{"_Z17TranslateFragListI12MLGameStringE11ASTNodeListIPN2IR13Fragment_DataEERS1_IT_E":"0x0806e5b0",
"_Z17TranslateFragListIP10ASTVarDeclE11ASTNodeListIPN2IR13Fragment_DataEERS2_IT_E":"0x0806e0a0",
"_Z17TranslateFragListIP7ASTDeclE11ASTNodeListIPN2IR13Fragment_DataEERS2_IT_E":"0x0806e190",
"_Znaj":"0x080499ac","_Znwj":"0x080499ec","_ZTVN2IR14OrdModule_DataE":"0x08076038",
"_ZdlPv":"0x0804973c","_Unwind_Resume":"0x0804998c"},
"verified_reference_objects":{".rodata":{"_ZTVN2IR14OrdModule_DataE":"0x08076038"}}}
def source(resize,copy,loop,ctor):
    code=base
    # The original publishes the allocated array before copying old contents,
    # then restores capacity and size, as in the exact diagnostic stack.
    start=code.index("    inline __attribute__((always_inline)) void Add(")
    end=code.index("\n};",start)
    grow="""    void Resize(int expanded) {
        int previous=length;
        T *old=entries;
        entries=new T[expanded];
        if (old) __builtin_memcpy(entries,old,previous*sizeof(T));
        capacity=expanded;
        length=previous;
    }
    void Add(const T &value) {
        if (length>=capacity) Resize(capacity ? 2*capacity : 16);
        entries[length++]=value;
    }"""
    if resize==1:grow=grow.replace("void Resize(int expanded)","inline void Resize(int expanded)")
    elif resize==2:grow=grow.replace("entries[length++]=value;","T &slot=entries[length]; ++length; slot=value;")
    elif resize==3:grow=grow.replace("void Resize(int expanded)","inline __attribute__((always_inline)) void Resize(int expanded)").replace("void Add(","inline __attribute__((always_inline)) void Add(")
    code=code[:start]+grow+code[end:]
    if copy:
        a=code.index("    inline __attribute__((always_inline))\n    ASTNodeList(")
        b=code.index("    "+("inline " if resize in (1,3) else "")+("__attribute__((always_inline)) " if resize==3 else "")+"void Resize",a)
        body="""    ASTNodeList(const ASTNodeList &other): length(0), capacity(0), entries(0) {
        if (other.capacity) {
            int previous=other.length;
            T *old=other.entries;
            entries=new T[other.capacity];
            if (old) __builtin_memcpy(entries,old,previous*sizeof(T));
            capacity=other.capacity;
            length=previous;
        }
    }
"""
        if copy==2:body=body.replace("if (other.capacity) {","int expanded=other.capacity;\n        if (expanded) {").replace("new T[other.capacity]","new T[expanded]").replace("capacity=other.capacity","capacity=expanded")
        code=code[:a]+body+code[b:]
    if loop==1:
        for n in ("variables","declarations"):
            code=code.replace(f"for (int i = 0; i < {n}.length; ++i)\n            fragments.Add({n}.entries[i]);",f"for (int i=0;i<{n}.length;) {{\n            fragments.Add({n}.entries[i++]);\n        }}")
    if loop==2:
        for n in ("variables","declarations"):
            code=code.replace(f"for (int i = 0; i < {n}.length; ++i)\n            fragments.Add({n}.entries[i]);",f"for (int i=0;i<{n}.length;) {{\n            IR::Fragment_Data *const &item={n}.entries[i++];\n            fragments.Add(item);\n        }}")
    if ctor==2:code=code.replace("explicit Module_Data(const ASTNodeList<Fragment_Data *> &items)\n        : Data(), fragments(items) {}","explicit Module_Data(const ASTNodeList<Fragment_Data *> &items)\n        : fragments(items) {}")
    return code
def run(item,compiler,out):
    r,c,l,t=item; key=f"r{r}-c{c}-l{l}-t{t}"
    src=out/(key+".cpp");src.write_text(source(*item));obj=out/(key+".o")
    flags=["-O2","-frename-registers"]
    cp=subprocess.run([compiler,*flags,"-I",str(VUC/"src"),"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    row=dict(key=key,flags=flags)
    if cp.returncode:return dict(row,error=cp.stderr[-400:])
    nm=subprocess.check_output(["nm","-S","--defined-only",str(obj)],text=True)
    hit=re.search(r"^\w+ (\w+) \w "+re.escape(cfg["function"])+r"$",nm,re.M)
    if not hit:return dict(row,error="symbol not emitted")
    row["size"]=int(hit[1],16)
    if row["size"]==cfg["size"]:
        try:
            p=out/(key+".json");p.write_text(json.dumps(dict(cfg,source=str(src),flags=flags),indent=2)+"\n")
            s=m.run(obj,p);row.update(matched=s["exact_bytes"],relocations=s["relocations"],literals=s["verified_literal_bytes"],diffs=s["different_offsets"])
        except ValueError as e:row["error"]=str(e)
    return row
def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("--compiler",required=True);p.add_argument("--out",type=Path,required=True);a=p.parse_args()
    a.out.mkdir(parents=True,exist_ok=True);rows=[]
    with ThreadPoolExecutor(max_workers=2) as pool:
        for row in pool.map(lambda x:run(x,a.compiler,a.out),itertools.product(range(4),range(3),range(3),[0,2])):
            print({k:v for k,v in row.items() if k!="diffs"},flush=True);rows.append(row)
            (a.out/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
if __name__=="__main__":main()
