#!/usr/bin/env python3
"""Recover original lvalue dispatch order with the authenticated stack growth."""
from evaluate_bind_lval_nov24 import VUC,m,config,base
import itertools,json,re,subprocess
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
OUT=Path("/tmp/vuc-bind-lval-dispatch-nov24");OUT.mkdir(exist_ok=True)
base=base.replace("entries[previous]=node;\n        ++length;","entries[length++]=node;")
start=base.index("    switch (node->lvalueKind) {")
chunks=dict((int(i),body) for i,body in re.findall(r"    case ([012]): \{(.*?)\n    \}",base[start:],re.S))
assert len(chunks)==3
def source(mode,order,ret,hint):
    parts=dict(chunks)
    if ret:
        parts[2]=parts[2].replace("return node->entry=Bind(member->member,float4MemSymbols);","SymbolTableEntry *entry=Bind(member->member,float4MemSymbols);\n        node->entry=entry;\n        return entry;")
    def block(i):return "{"+parts[i]+"\n    }"
    if mode=="switch":
        return base[:start]+"    switch (node->lvalueKind) {\n"+"\n".join("    case "+str(i)+": "+block(i) for i in order)+"\n    }\n    return 0;\n}\n"
    condition="kind == 0"
    if hint: condition="__builtin_expect(kind == 0,0)"
    if mode=="nested":
        branch="    if ("+condition+") "+block(0)+" else if (kind > 0) {\n        if (kind == 1) "+block(1)+" else if (kind == 2) "+block(2)+"\n    }"
    elif mode=="reverse":
        branch="    if (kind != 0) {\n        if (kind > 0) {\n            if (kind == 1) "+block(1)+" else if (kind == 2) "+block(2)+"\n        }\n    } else "+block(0)
    elif mode=="positive":
        branch="    if (kind > 0) {\n        if (kind == 1) "+block(1)+" else if (kind == 2) "+block(2)+"\n    } else if ("+condition+") "+block(0)
    else:
        branch="    if (kind == 0) "+block(0)+"\n    if (kind <= 0) return 0;\n    if (kind == 1) "+block(1)+"\n    if (kind == 2) "+block(2)
    return base[:start]+"    int kind=node->lvalueKind;\n"+branch+"\n    return 0;\n}\n"
def run(params):
    mode,order,ret,hint,align=params
    key=f"{mode}-{''.join(map(str,order))}-r{ret}-h{hint}-a{align}"
    src=OUT/(key+".cpp");src.write_text(source(mode,order,ret,hint));obj=OUT/(key+".o")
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
    params=[("switch",order,0,0,a) for order in itertools.permutations(range(3)) for a in [0,4,8]]
    params+= [(mode,(0,1,2),ret,hint,a) for mode,ret,hint,a in itertools.product(["nested","reverse","positive","guard"],[0,1],[0,1],[0,4,8])]
    rows=[]
    with ThreadPoolExecutor(max_workers=4) as pool:
        for row in pool.map(run,params):
            print(row,flush=True);rows.append(row)
    (OUT/"results.json").write_text(json.dumps(rows,indent=2))
