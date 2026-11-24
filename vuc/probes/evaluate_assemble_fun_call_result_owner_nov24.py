#!/usr/bin/env python3
"""Recover the original returned Register temporary and list element access."""
from evaluate_assemble_fun_call_nov24 import VUC, m, config
import itertools
import json
from pathlib import Path
import re
import subprocess
from concurrent.futures import ThreadPoolExecutor
OUT=Path("/tmp/vuc-assemble-fun-call-result-owner-nov24");OUT.mkdir(exist_ok=True)
manifest=OUT/"manifest.json";manifest.write_text(json.dumps(config,indent=2))
base=(VUC/"probes/AssembleFunCallFreshNov24.cpp").read_text()
def run(params):
    accessor,result,condition,append,align=params
    code=base.replace("void Add(const T &element)","inline __attribute__((always_inline)) void Add(const T &element)")
    if accessor:
        code=code.replace("    ASTNodeList():length(0),capacity(0),entries(0) {}","    ASTNodeList():length(0),capacity(0),entries(0) {}\n    T &operator[](int i) { return entries[i]; }\n    const T &operator[](int i) const { return entries[i]; }")
        code=code.replace("info.format.entries[i]","info.format[i]").replace("info.parameterFlags.entries[i]","info.parameterFlags[i]").replace("arguments.entries[i]","arguments[i]").replace("registers.entries[i]","registers[i]")
    arg="arguments[i]" if accessor else "arguments.entries[i]"
    flag="info.parameterFlags[i]" if accessor else "info.parameterFlags.entries[i]"
    if result:
        for method,mask,extra in [("Assemble","0",""),("AssembleExprReg",flag,",15")]:
            old=f'IR::Register reg(InstructionList::GenTmp("tmp"),{mask});\n            registers.Add({method}(reg,{arg},instructions{extra}));'
            if result==1:
                new=f'IR::Register assembled={method}(IR::Register(InstructionList::GenTmp("tmp"),{mask}),{arg},instructions{extra});\n            registers.Add(assembled);'
            else:
                new=f'IR::Expr_Data *&argument={arg};\n            IR::Register assembled={method}(IR::Register(InstructionList::GenTmp("tmp"),{mask}),argument,instructions{extra});\n            registers.Add(assembled);'
            code=code.replace(old,new)
    if condition:
        code=code.replace("ASTNodeList<unsigned char> format;","ASTNodeList<bool> format;")
        exp="info.format[i]" if accessor else "info.format.entries[i]"
        code=code.replace(f"if ({exp})",f"if (__builtin_expect({exp},1))")
    if append:
        code=code.replace("        int oldSize=length;\n        if (oldSize>=capacity) {","        if (length>=capacity) {\n            int oldSize=length;").replace("entries[oldSize]=element;","entries[length]=element;")
    key=f"x{accessor}-r{result}-c{condition}-a{append}-j{align}"
    src=OUT/(key+".cpp");src.write_text(code);obj=OUT/(key+".o")
    flags=["-O2","-frename-registers"]+([] if not align else ["-falign-jumps="+str(align)])
    cp=subprocess.run(["/tmp/vuc-binutils215/g++-jan25-as215",*flags,"-I",str(VUC/"probes"),"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if cp.returncode:return dict(key=key,error=cp.stderr[-500:])
    nm=subprocess.check_output(["nm","-S",str(obj)],text=True);size=int(re.search(r"^\w+ (\w+) T "+config["function"],nm,re.M)[1],16)
    row=dict(key=key,flags=flags,size=size)
    if size==919:
        try:
            score=m.run(obj,manifest);row.update(matched=score["exact_bytes"],relocations=score["relocations"],literal_bytes=score["verified_literal_bytes"])
        except ValueError as e:row["error"]=str(e)
    return row
if __name__=="__main__":
    rows=[]
    with ThreadPoolExecutor(max_workers=4) as pool:
        for row in pool.map(run,itertools.product(range(2),range(3),range(2),range(2),[0,8])):
            print(row,flush=True);rows.append(row)
    (OUT/"results.json").write_text(json.dumps(rows,indent=2))
