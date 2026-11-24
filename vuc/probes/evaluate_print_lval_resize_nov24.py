#!/usr/bin/env python3
"""Transfer the accepted diagnostic stack and try real dispatch/scope ownership."""
from pathlib import Path
import itertools,json,re,subprocess,sys
from concurrent.futures import ThreadPoolExecutor
VUC=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(VUC/"scripts"))
import match_probe as m
OUT=Path("/tmp/vuc-print-lval-resize-nov24");OUT.mkdir(exist_ok=True)
base=(VUC/"probes/PrintASTLValFreshNov24.cpp").read_text()
config=json.loads((VUC/"config/print_ast_lval_recursion_oct23_probe.json").read_text())
config["verified_reference_objects"]={".bss":{"matchStack":"0x0808abe4"}}
addresses={b".\0":0x80766fb,b"[\0":0x8072712,b"]\0":0x80726c9}
start=base.index("    if (!node)")
prefix=base[:start]
chunks=dict((int(i),body) for i,body in re.findall(r"    case ([012]): \{(.*?)\n    \}",base[start:],re.S))
assert len(chunks)==3
def make(mode,outer,hint,scope,order):
    parts={i:part.replace("        break;","") for i,part in chunks.items()}
    if scope:
        for i in (0,1,2):
            if scope==1 and i!=2:continue
            if scope==2 and i!=0:continue
            parts[i]=parts[i].replace("        ScopedNode entry(node);","        { ScopedNode entry(node);").rstrip()+"\n        }\n        return;"
    def block(i):return "{"+parts[i]+"\n    }"
    cond="kind == 0" if not hint else "__builtin_expect(kind == 0,0)"
    if mode=="switch":
        body="    switch (node->lvalueKind) {\n"+"\n".join("    case "+str(i)+": "+block(i)+" break;" for i in order)+"\n    }"
    elif mode=="nested":
        body="    int kind=node->lvalueKind;\n    if ("+cond+") "+block(0)+" else if (kind > 0) {\n        if (kind == 1) "+block(1)+" else if (kind == 2) "+block(2)+"\n    }"
    elif mode=="reverse":
        body="    int kind=node->lvalueKind;\n    if (kind != 0) {\n        if (kind > 0) {\n            if (kind == 1) "+block(1)+" else if (kind == 2) "+block(2)+"\n        }\n    } else "+block(0)
    else:
        body="    int kind=node->lvalueKind;\n    if ("+cond+") "+block(0)+" else if (kind == 1) "+block(1)+" else if (kind == 2) "+block(2)
    if outer:
        return prefix+"    if (node) {\n"+body+"\n    }\n}\n"
    return prefix+"    if (!node) return;\n"+body+"\n}\n"
def run(params):
    mode,outer,hint,scope,order,flags=params
    key=f"{mode}-o{outer}-h{hint}-s{scope}-"+''.join(map(str,order))+"-"+'-'.join(flags)
    src=OUT/(key+".cpp");src.write_text(make(mode,outer,hint,scope,order));obj=OUT/(key+".o")
    opts=["-O2",*flags]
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
    ren=["-frename-registers"]
    opts=[[],ren,ren+["-falign-jumps=1"],ren+["-falign-jumps=4"]]
    params=list(itertools.product(["nested","reverse","simple"],range(2),range(2),[0,1,2],[(0,1,2)],opts))
    params+=list(itertools.product(["switch"],[0,1],[0],[0],itertools.permutations(range(3)),[ren,[]]))
    rows=[]
    with ThreadPoolExecutor(max_workers=4) as pool:
        for row in pool.map(run,params):
            print(row,flush=True);rows.append(row)
    (OUT/"results.json").write_text(json.dumps(rows,indent=2))
