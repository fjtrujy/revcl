#!/usr/bin/env python3
"""Test historical list append inlining and call-argument lifetimes."""
import importlib.util
import itertools
import json
from pathlib import Path
import re
import subprocess
from concurrent.futures import ThreadPoolExecutor
VUC=Path(__file__).resolve().parents[1]
OUT=Path("/tmp/vuc-assemble-fun-call-nov24"); OUT.mkdir(exist_ok=True)
spec=importlib.util.spec_from_file_location("match",VUC/"scripts/match_probe.py")
m=importlib.util.module_from_spec(spec);spec.loader.exec_module(m)
base=(VUC/"probes/AssembleFunCallFreshNov24.cpp").read_text()
config={"function":"_Z15AssembleFunCallRKN2IR11FunCallInfoERKNS_8RegisterERK12MLGameStringR11ASTNodeListIPNS_9Expr_DataEER15InstructionList","address":"0x080541b0","size":919,
"relocations":{"_Z15AssembleExprRegRKN2IR8RegisterEPNS_9Expr_DataER15InstructionListi":"0x08051cd0","_Z8AssembleRKN2IR8RegisterEPNS_9Expr_DataER15InstructionList":"0x08052200","_ZN12MLGameStringC1ERKS_":"0x08071770","_ZN12MLTempStringC1EPKcz":"0x08071bb0","_ZN12MLTempStringpLERKS_":"0x08071d80","_ZN12MLTempStringplERKS_":"0x08071dc0","_ZN15InstructionList3AddEPKcz":"0x08051570","_ZN15InstructionList6GenTmpEPKc":"0x08051840","_ZNK12MLGameString5c_strEv":"0x08071800","_Znaj":"0x080499ac"},
"relocation_literals":{".rodata":[{"offset":0,"size":4,"address":"0x080726ff"},{"offset":4,"size":5,"address":"0x080727df"},{"offset":9,"size":2,"address":"0x080730a7"}]}}
manifest=OUT/"manifest.json";manifest.write_text(json.dumps(config,indent=2))
def run(params):
    add,refs,expr,align=params
    code=base
    if add==1:code=code.replace("void Add(const T &element)","void Add(T element)")
    if add==2:code=code.replace("void Add(const T &element)","inline __attribute__((always_inline)) void Add(const T &element)")
    if add==3:code=code.replace("void Add(const T &element)","inline __attribute__((always_inline)) void Add(T element)")
    if refs:
        code=code.replace("    for (int i=0; i<arguments.length; ++i) {","    const ASTNodeList<unsigned char> &format=info.format;\n    for (int i=0; i<arguments.length; ++i) {").replace("info.format.entries[i]","format.entries[i]")
    if expr:
        code=code.replace('IR::Register reg(InstructionList::GenTmp("tmp"),0);','IR::Expr_Data *&argument=arguments.entries[i];\n            IR::Register reg(InstructionList::GenTmp("tmp"),0);').replace('Assemble(reg,arguments.entries[i],instructions)','Assemble(reg,argument,instructions)')
        code=code.replace('IR::Register reg(InstructionList::GenTmp("tmp"),info.parameterFlags.entries[i]);','IR::Expr_Data *&argument=arguments.entries[i];\n            IR::Register reg(InstructionList::GenTmp("tmp"),info.parameterFlags.entries[i]);').replace('AssembleExprReg(reg,arguments.entries[i],instructions,15)','AssembleExprReg(reg,argument,instructions,15)')
    key=f"a{add}-r{refs}-e{expr}-j{align}";src=OUT/(key+".cpp");src.write_text(code);obj=OUT/(key+".o")
    flags=["-O2","-frename-registers"]+([] if align==0 else ["-falign-jumps="+str(align)])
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
        for row in pool.map(run,itertools.product(range(4),range(2),range(2),[0,4,8])):
            print(row,flush=True);rows.append(row)
    (OUT/"results.json").write_text(json.dumps(rows,indent=2))
