#!/usr/bin/env python3
"""Test natural list slot ownership, element passing, and growth branches."""
from evaluate_assemble_fun_call_string_lifetimes_nov24 import VUC,m,config,base
import itertools,json,re,subprocess
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
OUT=Path("/tmp/vuc-assemble-fun-call-append-nov24");OUT.mkdir(exist_ok=True)
variants=[
    ("slot-reference","entries[length]=element;","T &slot=entries[length]; slot=element;"),
    ("slot-pointer","entries[length]=element;","T *slot=entries+length; *slot=element;"),
    ("postincrement","entries[length]=element;\n        ++length;","entries[length++]=element;"),
    ("by-value","void Add(const T &element)","void Add(T element)"),
    ("bool-format","ASTNodeList<unsigned char> format;","ASTNodeList<bool> format;"),
    ("channel-reference","unsigned c):name(n)","const unsigned &c):name(n)"),
    ("growth-unlikely","if (length>=capacity)","if (__builtin_expect(length>=capacity,0))"),
    ("copy-likely","if (oldEntries)","if (__builtin_expect(oldEntries!=0,1))"),
    ("return-likely","if (info.registerReturn)","if (__builtin_expect(info.registerReturn,1))"),
    ("return-unlikely","if (info.registerReturn)","if (__builtin_expect(info.registerReturn,0))"),
]
def run(params):
    (key,old,new),alignment=params
    assert old in base
    flags=["-O2","-frename-registers",*alignment]
    key+="-"+"-".join(x.split("=")[-1] for x in alignment)
    src=OUT/(key+".cpp");src.write_text(base.replace(old,new));obj=OUT/(key+".o")
    cp=subprocess.run(["/tmp/vuc-binutils215/g++-jan25-as215",*flags,"-I",str(VUC/"probes"),"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if cp.returncode:return dict(key=key,error=cp.stderr[-500:])
    nm=subprocess.check_output(["nm","-S",str(obj)],text=True)
    size=int(re.search(r"^\w+ (\w+) T "+config["function"],nm,re.M)[1],16)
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
        for row in pool.map(run,itertools.product(variants,flags)):
            print(row,flush=True);rows.append(row)
    (OUT/"results.json").write_text(json.dumps(rows,indent=2))
