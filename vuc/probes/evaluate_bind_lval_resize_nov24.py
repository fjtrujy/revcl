#!/usr/bin/env python3
"""Transfer the recovered expression-binder list Resize and guard ownership."""
from evaluate_bind_lval_dispatch_nov24 import VUC,m,config,source
from evaluate_bind_expr_growth_nov24 import models
import itertools,json,re,subprocess
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
OUT=Path("/tmp/vuc-bind-lval-resize-nov24");OUT.mkdir(exist_ok=True)
def run(params):
    mode,outer,hint,align=params
    code=source(mode,(0,1,2),0,hint)
    start=code.index("    void Add(");end=code.index("    void Pop()",start)
    code=code[:start]+models[1]+code[end:]
    if outer==1:
        code=code.replace("    if (!node) return 0;","    if (node) {")
        code=code.replace("    return 0;\n}\n","    }\n    return 0;\n}\n")
    if outer==2:
        code=code.replace("    if (!node) return 0;","    if (node) {\n        SymbolTableEntry *result=0;")
        # Leave each guard's scope before returning its result.
        code=code.replace("        return entry;","        result=entry;").replace("        return node->entry;","        result=node->entry;").replace("        return node->entry=Bind(member->member,float4MemSymbols);","        result=node->entry=Bind(member->member,float4MemSymbols);")
        code=code.replace("    return 0;\n}\n","        return result;\n    }\n    return 0;\n}\n")
    key=f"{mode}-o{outer}-h{hint}-a{align}"
    src=OUT/(key+".cpp");src.write_text(code);obj=OUT/(key+".o")
    flags=["-O2","-frename-registers"]+([] if not align else ["-falign-jumps="+str(align)])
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
    with ThreadPoolExecutor(max_workers=4) as pool:
        for row in pool.map(run,itertools.product(["nested","reverse"],range(3),range(2),[0,1,4,8])):
            print(row,flush=True);rows.append(row)
    (OUT/"results.json").write_text(json.dumps(rows,indent=2))
