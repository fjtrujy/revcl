#!/usr/bin/env python3
"""Test genuine dispatch frequencies and the historical prologue heuristic."""
from evaluate_bind_lval_dispatch_nov24 import VUC,m,config,source
import itertools,json,re,subprocess
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
OUT=Path("/tmp/vuc-bind-lval-frequency-nov24");OUT.mkdir(exist_ok=True)
base=source("nested",(0,1,2),0,1)
base=base.replace("    if (!node) return 0;","    if (node) {")
base=base.replace("    return 0;\n}\n","    }\n    return 0;\n}\n")
def run(params):
    null,kind,resize,align=params
    code=base
    if null is not None:code=code.replace("if (node) {","if (__builtin_expect(node!=0,"+str(null)+")) {")
    if kind:
        condition,value=kind
        code=code.replace("if ("+condition+")","if (__builtin_expect("+condition+","+str(value)+"))")
    if resize:
        from evaluate_bind_expr_growth_nov24 import models
        start=code.index("    void Add(");end=code.index("    void Pop()",start)
        code=code[:start]+models[1]+code[end:]
    key=f"n{null}-k{kind}-r{resize}-a{align}".replace(" ","").replace(">","gt").replace("=","eq")
    src=OUT/(key+".cpp");src.write_text(code);obj=OUT/(key+".o")
    flags=["-O2","-frename-registers","-falign-jumps="+str(align)]
    cp=subprocess.run(["/tmp/vuc-binutils215/g++-jan25-as215",*flags,"-I",str(VUC/"probes"),"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if cp.returncode:return dict(key=key,error=cp.stderr[-400:])
    nm=subprocess.check_output(["nm","-S",str(obj)],text=True);size=int(re.search(r"^\w+ (\w+) T "+config["function"],nm,re.M)[1],16)
    row=dict(key=key,flags=flags,size=size)
    if size==911:
        try:
            data=obj.read_bytes();sections,_=m.elf_sections(data);raw=m.section_bytes(data,sections[".rodata"][1])
            addresses={b"(\0":"0x08075c5d",b"): symbol '\0":"0x08072287",b"' not defined\0":"0x08072293"}
            offset=0;ranges=[]
            while offset<len(raw):
                literal=raw[offset:].split(b"\0",1)[0]+b"\0"
                if literal not in addresses:raise ValueError("unexpected literal")
                ranges.append(dict(offset=offset,size=len(literal),address=addresses[literal]));offset+=len(literal)
            c=dict(config,relocation_literals={".rodata":ranges});p=OUT/(key+".json");p.write_text(json.dumps(c,indent=2))
            score=m.run(obj,p);row.update(matched=score["exact_bytes"],relocations=score["relocations"],literal_bytes=score["verified_literal_bytes"])
        except ValueError as e:row["error"]=str(e)
    return row
if __name__=="__main__":
    rows=[]
    kinds=[None,("kind > 0",1),("kind == 1",0),("kind == 1",1),("kind == 2",1),("kind == 2",0)]
    with ThreadPoolExecutor(max_workers=4) as pool:
        for row in pool.map(run,itertools.product([None,1],kinds,[0,1],[1,4])):
            print(row,flush=True);rows.append(row)
    (OUT/"results.json").write_text(json.dumps(rows,indent=2))
