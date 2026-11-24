#!/usr/bin/env python3
"""Test statement printer source ownership, actual scope exits and historical flags."""
from pathlib import Path
import itertools,json,re,struct,subprocess,sys
from concurrent.futures import ThreadPoolExecutor
VUC=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(VUC/"scripts"))
import match_probe as m
OUT=Path("/tmp/vuc-print-stmt-scope-nov24");OUT.mkdir(exist_ok=True)
base=(VUC/"probes/PrintASTStmtFreshNov24.cpp").read_text()
cfg=json.loads((VUC/"config/print_ast_stmt_research_nov24.json").read_text())
addresses={b"if(\0":0x8072f7d,b") \0":0x8072f81,b" else \0":0x8072f84,b"while \0":0x8072f8b,b" do \0":0x8072f92,b"for(\0":0x8072f97,b"; \0":0x8072dd0,b" = \0":0x8072f9c,b";\0":0x8072fa0,b"{\0":0x8072fa2,b"}\0":0x8072fa4,b"\n\0":0x8073070,b"(\0":0x8075c5d,b", \0":0x80730a6,b")\0":0x8072803}
def map_data(obj):
    raw=obj.read_bytes()
    sections,_=m.elf_sections(raw)
    data=m.section_bytes(raw,sections[".rodata"][1])
    rel=m.section_bytes(raw,sections[".rel.rodata"][1])
    if len(rel)!=80:raise ValueError("not ten table relocations")
    off=struct.unpack_from("<I",rel)[0]
    ranges=[]
    for start,end in [(0,off),(off+40,len(data))]:
        pos=start
        while pos<end:
            if data[pos]==0:
                pad=end-pos
                if pad>3 or data[pos:end]!=b"\0"*pad or end%4:raise ValueError("unknown literal padding")
                ranges.append(dict(offset=pos,size=pad,address=hex(0x8072fb0-pad)));break
            lit=data[pos:end].split(b"\0",1)[0]+b"\0"
            if lit not in addresses:raise ValueError("unknown literal "+repr(lit))
            ranges.append(dict(offset=pos,size=len(lit),address=hex(addresses[lit])))
            pos+=len(lit)
    return dict(cfg,relocation_literals={".rodata":ranges},relocation_jump_tables={".rodata":dict(offset=off,entries=10,address="0x08072fb0")})
def source(owner,exitcase,form):
    code=base
    if owner==1:code=code.replace("void Print(ASTFunCall *call,","inline void Print(ASTFunCall *call,")
    elif owner==2:code=code.replace("void Print(ASTFunCall *call,","static inline void Print(ASTFunCall *call,")
    elif owner==3:
        a=code.index("void Print(ASTFunCall *call,");b=code.index("void Print(ASTStmt *node,",a)
        code=code[:a]+code[b:]
        code=code.replace("        Print(static_cast<ASTFunCallStmt *>(node)->call,output);",'''        ASTFunCall *call=static_cast<ASTFunCallStmt *>(node)->call;
        Print(call->callee,output);
        output << "(";
        Print(call->arguments,output,", ");
        output << ")";''')
    code=code.replace("case 8:\n        {\n            ScopedNode scope(node);\n        }\n        return;","case 8: {\n        ScopedNode scope(node);\n        break;\n    }")
    if exitcase>=0:
        a=code.index(f"    case {exitcase}: {{");b=code.index("        break;\n    }",a)
        code=code[:b]+"    }\n        return;"+code[b+len("        break;\n    }"):]
    if form==1:code=code.replace("    if (!node) return;\n    switch (node->kind) {","    if (node) {\n    switch (node->kind) {")+"}\n"
    elif form==2:code=code.replace("if (stmt->alternate) {","if (stmt->alternate != 0) {")
    elif form==3:code=code.replace("if (stmt->alternate) {","if (__builtin_expect(stmt->alternate != 0,0)) {")
    return code
def run(p):
    owner,exitcase,form,flags=p
    key=f"o{owner}-e{exitcase}-f{form}-"+"-".join(flags)
    src=OUT/(key+".cpp");src.write_text(source(owner,exitcase,form));obj=OUT/(key+".o")
    opts=["-O2","-frename-registers",*flags]
    cp=subprocess.run(["/tmp/vuc-binutils215/g++-jan25-as215",*opts,"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if cp.returncode:return dict(key=key,error=cp.stderr[-400:])
    nm=subprocess.check_output(["nm","-S",str(obj)],text=True)
    size=int(re.search(r"^\w+ (\w+) T "+cfg["function"]+"$",nm,re.M)[1],16)
    row=dict(key=key,flags=opts,size=size)
    if size==cfg["size"]:
        try:
            c=map_data(obj);path=OUT/(key+".json");path.write_text(json.dumps(c,indent=2))
            score=m.run(obj,path);row.update(matched=score["exact_bytes"],relocations=score["relocations"],literals=score["verified_literal_bytes"],table=score["verified_jump_table_bytes"])
        except ValueError as e:row["error"]=str(e)
    return row
if __name__=="__main__":
    params=list(itertools.product([0,1,3],[-1,0,5,7,8],[0],[["-finline-functions"],["-finline-functions","-falign-jumps=1"],["-finline-functions","-falign-jumps=4"],["-finline-functions","-falign-jumps=8"]]))
    params+=list(itertools.product([0,3],[0,8],[1,3],[["-finline-functions"],["-finline-functions","-falign-jumps=1"]]))
    rows=[]
    with ThreadPoolExecutor(max_workers=4) as pool:
        for row in pool.map(run,params):
            print(row,flush=True);rows.append(row)
    (OUT/"results.json").write_text(json.dumps(rows,indent=2))
