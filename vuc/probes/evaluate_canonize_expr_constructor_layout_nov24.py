#!/usr/bin/env python3
"""Test real nested register ownership, swap order and format temporary lifetime."""
from evaluate_canonize_expr_nov24 import VUC, m, config
import itertools
import json
from pathlib import Path
import re
import subprocess
from concurrent.futures import ThreadPoolExecutor
OUT=Path("/tmp/vuc-canonize-expr-ctor-layout-nov24"); OUT.mkdir(exist_ok=True)
base=(VUC/"probes/CanonizeExprFreshNov24.cpp").read_text()
original,elf=m.decomp.load()
rodata=next(s for s in elf["sections"] if s["name"]==".rodata")
def original_bytes(address,length):
    pos=rodata["offset"]+address-rodata["address"]
    return original[pos:pos+length]
addresses=[0x080723e0,0x08072420,0x0807247f,0x08072487]
literals={original_bytes(a,128).split(b"\0")[0]+b"\0":a for a in addresses}
def config_for(obj,key):
    # Match actual known literals and their immediately following alignment
    # bytes to original positions. Reject unmatched padding or any extra data.
    data=obj.read_bytes()
    sections,_=m.elf_sections(data)
    raw=m.section_bytes(data,sections[".rodata"][1])
    ranges=[]
    offset=0
    while offset<len(raw):
        matches=[(s,a) for s,a in literals.items() if raw.startswith(s,offset)]
        if len(matches)!=1: raise ValueError("unrecognized original literal at "+str(offset))
        s,a=matches[0];end=offset+len(s)
        while end<len(raw) and raw[end]==0: end+=1
        if raw[offset:end]!=original_bytes(a,end-offset):
            raise ValueError("literal alignment bytes do not match original")
        ranges.append(dict(offset=offset,size=end-offset,address=hex(a)))
        offset=end
    candidate=dict(config,relocation_literals={".rodata":ranges})
    p=OUT/(key+".json");p.write_text(json.dumps(candidate,indent=2));return p
def run(params):
    nested,swap,fmt,branch,alignment=params
    code=base.replace("void *channels","unsigned channels").replace("void *const &","const unsigned &")
    code=code.replace("for (int i=0; i<args.length; ++i)\n            args.entries[i]=Canonize_Reduce(args.entries[i]);","for (int i=0; i<args.length;) {\n            int index=i++;\n            args.entries[index]=Canonize_Reduce(args.entries[index]);\n        }")
    if nested:
        code=code.replace("struct Reg_Data : Expr_Data {\n    MLGameString name;\n    unsigned channels;\n    Reg_Data(const MLGameString &n, const unsigned &c):Expr_Data(3),name(n),channels(c) {}\n};","struct Register {\n    MLGameString name; unsigned channels;\n    Register(const MLGameString &n,const unsigned &c):name(n),channels(c) {}\n};\nstruct Reg_Data : Expr_Data {\n    Register reg;\n    Reg_Data(const MLGameString &n,const unsigned &c):Expr_Data(3),reg(n,c) {}\n};")
    if swap:
        code=code.replace("Expr_Data *left=b->left;\n            b->left=b->right;\n            b->right=left;","Expr_Data *right=b->right;\n            b->right=b->left;\n            b->left=right;")
    if fmt:
        code=code.replace('MLGameString text(MLTempString("%s[%d]", name.c_str(),index));','MLTempString formatted("%s[%d]", name.c_str(),index);\n                MLGameString text(formatted);')
        code=code.replace('MLGameString text(MLTempString("%s[???]",name.c_str()));','MLTempString formatted("%s[???]",name.c_str());\n        MLGameString text(formatted);')
    if branch:
        code=code.replace("if (expr->kind == 6)","if (__builtin_expect(expr->kind == 6,0))")
        code=code.replace("return new Reg_Data(text,channels);","return new Reg_Data(text,r->channels);",2)
        code=code.replace("    } else if (expr->kind == 4) {","        return expr;\n    } else if (expr->kind == 4) {").replace("    } else if (expr->kind == 0) {","        return expr;\n    } else if (expr->kind == 0) {").replace("    } else if (expr->kind == 2) {","        return expr;\n    } else if (expr->kind == 2) {")
    key=f"n{nested}-s{swap}-f{fmt}-b{branch}-a{alignment}"
    src=OUT/(key+".cpp");src.write_text(code);obj=OUT/(key+".o")
    flags=["-O2","-frename-registers"]+([] if alignment==0 else ["-falign-jumps="+str(alignment)])
    cp=subprocess.run(["/tmp/vuc-binutils215/g++-jan25-as215",*flags,"-I",str(VUC/"probes"),"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if cp.returncode:return dict(key=key,error=cp.stderr[-500:])
    nm=subprocess.check_output(["nm","-S",str(obj)],text=True);size=int(re.search(r"^\w+ (\w+) T "+config["function"],nm,re.M)[1],16)
    row=dict(key=key,flags=flags,size=size)
    if size==955:
        try:
            score=m.run(obj,config_for(obj,key));row.update(matched=score["exact_bytes"],relocations=score["relocations"],literal_bytes=score["verified_literal_bytes"])
        except ValueError as e:row["error"]=str(e)
    return row
if __name__=="__main__":
    rows=[]
    with ThreadPoolExecutor(max_workers=4) as pool:
        for row in pool.map(run,itertools.product(range(2),range(2),range(2),range(2),[0,4,8])):
            print(row,flush=True);rows.append(row)
    (OUT/"results.json").write_text(json.dumps(rows,indent=2))
