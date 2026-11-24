#!/usr/bin/env python3
"""Recover distinct member-expression cleanup with the original invalid arm."""
from evaluate_print_lval_resize_nov24 import VUC,m,config,addresses,base,chunks,prefix
from pathlib import Path
import itertools,json,re,subprocess
from concurrent.futures import ThreadPoolExecutor
OUT=Path("/tmp/vuc-print-lval-cleanup-nov24");OUT.mkdir(exist_ok=True)
def run(params):
    exitcase,order,flags=params
    blocks=[]
    for i in order:
        if i==-1:
            blocks.append("    case -1: return;")
        else:
            body=chunks[i].replace("        break;","")
            ending="return;" if i==exitcase else "break;"
            blocks.append("    case "+str(i)+": {"+body+"\n    }\n    "+ending)
    code=prefix+"    if (!node) return;\n    switch (node->lvalueKind) {\n"+"\n".join(blocks)+"\n    }\n}\n"
    key=f"e{exitcase}-"+"".join(str(i) for i in order)+"-"+"-".join(flags)
    src=OUT/(key+".cpp");src.write_text(code);obj=OUT/(key+".o")
    opts=["-O2","-frename-registers",*flags]
    cp=subprocess.run(["/tmp/vuc-binutils215/g++-jan25-as215",*opts,"-I",str(VUC/"probes"),"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if cp.returncode:return dict(key=key,error=cp.stderr[-400:])
    nm=subprocess.check_output(["nm","-S",str(obj)],text=True);size=int(re.search(r"^\w+ (\w+) T "+config["function"],nm,re.M)[1],16)
    row=dict(key=key,flags=opts,size=size)
    if size==765:
        try:
            data=obj.read_bytes();sections,_=m.elf_sections(data);raw=m.section_bytes(data,sections[".rodata"][1])
            ranges=[]
            for pos in range(0,len(raw),2):
                lit=raw[pos:pos+2]
                if lit not in addresses:raise ValueError("unknown literal")
                ranges.append(dict(offset=pos,size=2,address=hex(addresses[lit])))
            c=dict(config,relocation_literals={".rodata":ranges});p=OUT/(key+".json");p.write_text(json.dumps(c,indent=2))
            score=m.run(obj,p);row.update(matched=score["exact_bytes"],relocations=score["relocations"],literal_bytes=score["verified_literal_bytes"])
        except ValueError as e:row["error"]=str(e)
    return row
if __name__=="__main__":
    rows=[]
    orders=[(-1,0,1,2),(-1,0,2,1),(-1,1,0,2),(-1,1,2,0),(-1,2,0,1),(-1,2,1,0)]
    with ThreadPoolExecutor(max_workers=4) as pool:
        for row in pool.map(run,itertools.product([0,1,2],orders,[[],["-finline-functions"]])):
            print(row,flush=True);rows.append(row)
    (OUT/"results.json").write_text(json.dumps(rows,indent=2))
