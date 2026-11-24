#!/usr/bin/env python3
"""Test genuine temporary register lifetimes and legacy append ownership."""
from evaluate_assemble_fun_call_nov24 import VUC, m, config
import itertools
import json
from pathlib import Path
import re
import subprocess
from concurrent.futures import ThreadPoolExecutor
OUT=Path("/tmp/vuc-assemble-fun-call-lifetimes-nov24"); OUT.mkdir(exist_ok=True)
manifest=OUT/"manifest.json";manifest.write_text(json.dumps(config,indent=2))
base=(VUC/"probes/AssembleFunCallFreshNov24.cpp").read_text()
def run(params):
    temp,append,refs,loop,align=params
    code=base.replace("void Add(const T &element)","inline __attribute__((always_inline)) void Add(const T &element)")
    if temp==1:
        code=code.replace('IR::Register reg(InstructionList::GenTmp("tmp"),0);\n            registers.Add(Assemble(reg,arguments.entries[i],instructions));','registers.Add(Assemble(IR::Register(InstructionList::GenTmp("tmp"),0),arguments.entries[i],instructions));')
        code=code.replace('IR::Register reg(InstructionList::GenTmp("tmp"),info.parameterFlags.entries[i]);\n            registers.Add(AssembleExprReg(reg,arguments.entries[i],instructions,15));','registers.Add(AssembleExprReg(IR::Register(InstructionList::GenTmp("tmp"),info.parameterFlags.entries[i]),arguments.entries[i],instructions,15));')
    elif temp==2:
        code=code.replace('IR::Register reg(InstructionList::GenTmp("tmp"),0);','MLGameString name=InstructionList::GenTmp("tmp");\n            IR::Register reg(name,0);')
        code=code.replace('IR::Register reg(InstructionList::GenTmp("tmp"),info.parameterFlags.entries[i]);','MLGameString name=InstructionList::GenTmp("tmp");\n            IR::Register reg(name,info.parameterFlags.entries[i]);')
    if append:
        code=code.replace("        int oldSize=length;\n        if (oldSize>=capacity) {","        if (length>=capacity) {\n            int oldSize=length;").replace("entries[oldSize]=element;","entries[length]=element;")
    if refs:
        code=code.replace("        if (info.format.entries[i]) {","        const ASTNodeList<unsigned char> &format=info.format;\n        if (format.entries[i]) {")
        # Bind the list entry before constructing the temporary register.
        code=code.replace("        if (format.entries[i]) {","        IR::Expr_Data *&argument=arguments.entries[i];\n        if (format.entries[i]) {")
        code=code.replace("),arguments.entries[i],instructions", "),argument,instructions").replace("reg,arguments.entries[i],instructions","reg,argument,instructions")
    if loop:
        code=code.replace("for (int i=0; i<arguments.length; ++i) {","for (int i=0; i<arguments.length;) {\n        int index=i;").replace("format.entries[i]","format.entries[index]").replace("arguments.entries[i]","arguments.entries[index]").replace("parameterFlags.entries[i]","parameterFlags.entries[index]").replace("    }\n    MLTempString call","        ++i;\n    }\n    MLTempString call")
    key=f"t{temp}-a{append}-r{refs}-l{loop}-j{align}"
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
        for row in pool.map(run,itertools.product(range(3),range(2),range(2),range(2),[0,8])):
            print(row,flush=True);rows.append(row)
    (OUT/"results.json").write_text(json.dumps(rows,indent=2))
