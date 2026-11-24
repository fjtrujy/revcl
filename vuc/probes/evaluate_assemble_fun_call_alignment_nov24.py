#!/usr/bin/env python3
"""Check original 16-byte loop starts and shorter internal branch alignment."""
from evaluate_assemble_fun_call_nov24 import VUC, m, config
import itertools
import json
from pathlib import Path
import re
import subprocess
from concurrent.futures import ThreadPoolExecutor
OUT=Path("/tmp/vuc-assemble-fun-call-alignment-nov24");OUT.mkdir(exist_ok=True)
# Recreate two original list/accessor/append forms independently.
base=(VUC/"probes/AssembleFunCallFreshNov24.cpp").read_text()
base=base.replace("void Add(const T &element)","inline __attribute__((always_inline)) void Add(const T &element)")
base=base.replace("    ASTNodeList():length(0),capacity(0),entries(0) {}","    ASTNodeList():length(0),capacity(0),entries(0) {}\n    T &operator[](int i) { return entries[i]; }\n    const T &operator[](int i) const { return entries[i]; }")
base=base.replace("info.format.entries[i]","info.format[i]").replace("info.parameterFlags.entries[i]","info.parameterFlags[i]").replace("arguments.entries[i]","arguments[i]").replace("registers.entries[i]","registers[i]")
def run(params):
    append,temporary,jumps,labels,loops=params
    code=base
    if append:
        code=code.replace("        int oldSize=length;\n        if (oldSize>=capacity) {","        if (length>=capacity) {\n            int oldSize=length;").replace("entries[oldSize]=element;","entries[length]=element;")
    if temporary:
        for method,mask,extra in [("Assemble","0",""),("AssembleExprReg","info.parameterFlags[i]",",15")]:
            old=f'IR::Register reg(InstructionList::GenTmp("tmp"),{mask});\n            registers.Add({method}(reg,arguments[i],instructions{extra}));'
            new=f'IR::Expr_Data *&argument=arguments[i];\n            IR::Register assembled={method}(IR::Register(InstructionList::GenTmp("tmp"),{mask}),argument,instructions{extra});\n            registers.Add(assembled);'
            code=code.replace(old,new)
    key=f"a{append}-t{temporary}-j{jumps}-l{labels}-o{loops}"
    src=OUT/(key+".cpp");src.write_text(code);obj=OUT/(key+".o")
    flags=["-O2","-frename-registers",f"-falign-jumps={jumps}",f"-falign-labels={labels}",f"-falign-loops={loops}"]
    cp=subprocess.run(["/tmp/vuc-binutils215/g++-jan25-as215",*flags,"-I",str(VUC/"probes"),"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if cp.returncode:return dict(key=key,error=cp.stderr[-500:])
    nm=subprocess.check_output(["nm","-S",str(obj)],text=True);size=int(re.search(r"^\w+ (\w+) T "+config["function"],nm,re.M)[1],16)
    row=dict(key=key,flags=flags,size=size)
    if size==919:
        try:
            data=obj.read_bytes();sections,_=m.elf_sections(data);raw=m.section_bytes(data,sections[".rodata"][1])
            addresses={b"tmp\0":"0x080726ff",b"%s%s\0":"0x080727df",b" \0":"0x080730a7"}
            offset=0;ranges=[]
            while offset<len(raw):
                literal=raw[offset:].split(b"\0",1)[0]+b"\0"
                if literal not in addresses:raise ValueError("unexpected literal")
                ranges.append(dict(offset=offset,size=len(literal),address=addresses[literal]));offset+=len(literal)
            candidate=dict(config,relocation_literals={".rodata":ranges});p=OUT/(key+".json");p.write_text(json.dumps(candidate,indent=2))
            score=m.run(obj,p);row.update(matched=score["exact_bytes"],relocations=score["relocations"],literal_bytes=score["verified_literal_bytes"])
        except ValueError as e:row["error"]=str(e)
    return row
if __name__=="__main__":
    rows=[]
    with ThreadPoolExecutor(max_workers=4) as pool:
        for row in pool.map(run,itertools.product(range(2),range(2),[8,16],[1,2,4],[8,16])):
            print(row,flush=True);rows.append(row)
    (OUT/"results.json").write_text(json.dumps(rows,indent=2))
