#!/usr/bin/env python3
"""Recover original formatted-call argument string lifetimes."""
from evaluate_assemble_fun_call_alignment_nov24 import VUC,m,config,base
import itertools,json,re,subprocess
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
OUT=Path("/tmp/vuc-assemble-fun-call-strings-nov24");OUT.mkdir(exist_ok=True)
base=base.replace("        int oldSize=length;\n        if (oldSize>=capacity) {","        if (length>=capacity) {\n            int oldSize=length;").replace("entries[oldSize]=element;","entries[length]=element;")
for method,mask,extra in [("Assemble","0",""),("AssembleExprReg","info.parameterFlags[i]",",15")]:
    old=f'IR::Register reg(InstructionList::GenTmp("tmp"),{mask});\n            registers.Add({method}(reg,arguments[i],instructions{extra}));'
    new=f'IR::Expr_Data *&argument=arguments[i];\n            IR::Register assembled={method}(IR::Register(InstructionList::GenTmp("tmp"),{mask}),argument,instructions{extra});\n            registers.Add(assembled);'
    base=base.replace(old,new)
def run(params):
    mode,ret,alignment=params
    code=base
    old='    for (int i=0; i<registers.length; ++i)\n        call+=MLTempString(registers[i].name.c_str())+MLTempString(" ");'
    variants=[
        old,
        '    for (int i=0; i<registers.length; ++i) {\n        MLTempString separator(" ");\n        MLTempString name(registers[i].name.c_str());\n        call+=name+separator;\n    }',
        '    for (int i=0; i<registers.length;) {\n        MLTempString separator(" ");\n        const IR::Register &reg=registers[i++];\n        MLTempString name(reg.name.c_str());\n        call+=name+separator;\n    }',
        '    for (int i=0; i<registers.length; ++i) {\n        MLTempString separator(" ");\n        MLTempString name(registers[i].name.c_str());\n        MLTempString argument=name+separator;\n        call+=argument;\n    }',
        '    for (int i=0; i<registers.length; ++i) {\n        MLTempString separator(" ");\n        call+=MLTempString(registers[i].name.c_str())+separator;\n    }',
    ]
    code=code.replace(old,variants[mode])
    if ret:
        code=code.replace('call+=MLTempString(target.name.c_str());\n        call+=MLTempString(" ");','MLTempString name(target.name.c_str());\n        call+=name;\n        MLTempString separator(" ");\n        call+=separator;')
    flags=["-O2","-frename-registers"]+alignment
    key=f"m{mode}-r{ret}-a{len(alignment)}-"+("-".join(x.split("=")[-1] for x in alignment))
    src=OUT/(key+".cpp");src.write_text(code);obj=OUT/(key+".o")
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
    flags=[[],["-falign-jumps=8"],["-falign-jumps=8","-falign-labels=2","-falign-loops=16"]]
    with ThreadPoolExecutor(max_workers=4) as pool:
        for row in pool.map(run,itertools.product(range(5),range(2),flags)):
            print(row,flush=True);rows.append(row)
    (OUT/"results.json").write_text(json.dumps(rows,indent=2))
