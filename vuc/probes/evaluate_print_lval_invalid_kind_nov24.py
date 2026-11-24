#!/usr/bin/env python3
"""Test original enum/no-op arm and real stack growth on the lvalue printer."""
from evaluate_print_lval_resize_nov24 import VUC,m,config,addresses,base
from pathlib import Path
import itertools,json,re,subprocess
from concurrent.futures import ThreadPoolExecutor
OUT=Path("/tmp/vuc-print-lval-invalid-kind-nov24");OUT.mkdir(exist_ok=True)
def run(params):
    arm,position,resize,snap=params
    code=base
    if position:
        code=code.replace("    switch (node->lvalueKind) {","    switch (node->lvalueKind) {\n"+arm)
    else:
        at=code.rindex("    }\n}")
        code=code[:at]+arm+"\n"+code[at:]
    if resize==1:
        code=code.replace("void Add(ASTNode *const &node)","void Add(ASTNode *node)")
    elif resize==2:
        code=code.replace("entries[length++]=node;","ASTNode *&slot=entries[length]; slot=node; ++length;")
    key=f"a{arm.strip().replace(' ','_').replace(':','').replace(';','')}-p{position}-r{resize}-{snap}"
    src=OUT/(key+".cpp");src.write_text(code);obj=OUT/(key+".o")
    flags=["-O2","-frename-registers","-finline-functions"]
    cp=subprocess.run(["/tmp/vuc-binutils215/g++-"+snap+"-as215",*flags,"-I",str(VUC/"probes"),"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if cp.returncode:return dict(key=key,error=cp.stderr[-400:])
    nm=subprocess.check_output(["nm","-S",str(obj)],text=True);size=int(re.search(r"^\w+ (\w+) T "+config["function"],nm,re.M)[1],16)
    row=dict(key=key,flags=flags,size=size)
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
    with ThreadPoolExecutor(max_workers=4) as pool:
        for row in pool.map(run,itertools.product(["    case -1: return;","    case -1: break;","    default: return;","    default: break;"],[0,1],range(3),["jan25","dec06"])):
            print(row,flush=True);rows.append(row)
    (OUT/"results.json").write_text(json.dumps(rows,indent=2))
