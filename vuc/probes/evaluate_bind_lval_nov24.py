#!/usr/bin/env python3
"""Reconstruct the real AST diagnostic stack lifetime and growth paths."""
import itertools,json,re,subprocess,importlib.util
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
VUC=Path(__file__).resolve().parents[1]
OUT=Path("/tmp/vuc-bind-lval-nov24");OUT.mkdir(exist_ok=True)
spec=importlib.util.spec_from_file_location("match",VUC/"scripts/match_probe.py")
m=importlib.util.module_from_spec(spec);spec.loader.exec_module(m)
base=(VUC/"probes/BindASTLValFreshNov24.cpp").read_text()
config={"function":"_Z4BindP11ASTLValExprR11SymbolTable","address":"0x0804bbf0","size":911,
"relocations":{"_Z4BindP11ASTLValExprR11SymbolTable":"0x0804bbf0","_Z4BindP7ASTExprR11SymbolTable":"0x0804b830","_ZN11SymbolTable4FindERK12MLGameStringb":"0x0806a3f0","_ZNK12MLGameString5c_strEv":"0x08071800","_ZNSolsEPFRSoS_E":"0x0804969c","_ZNSolsEl":"0x0804967c","_ZNSolsEm":"0x0804990c","_ZSt4cout":"0x0808a7a0","_ZSt4endlIcSt11char_traitsIcEERSt13basic_ostreamIT_T0_ES6_":"0x0804993c","_ZStlsISt11char_traitsIcEERSt13basic_ostreamIcT_ES5_PKc":"0x080497bc","_Znaj":"0x080499ac","_Unwind_Resume":"0x0804998c","currFileName":"0x08077b80","error":"0x0808bccc","float4MemSymbols":"0x0808ac08","matchStack":"0x0808abe4"},
"verified_reference_objects":{".bss":{"matchStack":"0x0808abe4","float4MemSymbols":"0x0808ac08","error":"0x0808bccc"},".data":{"currFileName":"0x08077b80"}},
"relocation_literals":{".rodata":[{"offset":0,"size":2,"address":"0x08075c5d"},{"offset":2,"size":12,"address":"0x08072287"},{"offset":14,"size":14,"address":"0x08072293"}]}}
def source(params):
    add,scope,dispatch,ret=params
    code=base
    if add==1: code=code.replace("entries[previous]=node;\n        ++length;","entries[length++]=node;")
    if add==2: code=code.replace("entries[previous]=node;\n        ++length;","ASTNode *&slot=entries[length]; slot=node;\n        ++length;")
    if add==3: code=code.replace("int previous=length;\n        if (previous>=capacity) {","if (length>=capacity) {\n            int previous=length;").replace("entries[previous]=node;\n        ++length;","entries[length++]=node;")
    if scope==1: code=code.replace("Add(ASTNode *const &node)","Add(ASTNode *node)")
    if scope==2: code=code.replace("explicit ScopedNode(ASTNode *node)","explicit ScopedNode(ASTLValExpr *node)")
    if dispatch:
        code=code.replace("switch (node->lvalueKind) {\n    case 0: {","if (node->lvalueKind==0) {").replace("    case 1: {","    else if (node->lvalueKind==1) {").replace("    case 2: {","    else if (node->lvalueKind==2) {").replace("    default: return 0;\n    }","    return 0;")
    if ret:
        code=code.replace("return node->entry=Bind(member->member,float4MemSymbols);","SymbolTableEntry *entry=Bind(member->member,float4MemSymbols);\n        node->entry=entry;\n        return entry;")
    return code
def run(params):
    *shape,align=params;code=source(shape)
    key="-".join(map(str,params));src=OUT/(key+".cpp");src.write_text(code);obj=OUT/(key+".o")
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
        for row in pool.map(run,itertools.product(range(4),range(3),range(2),[0],[0,4,8])):
            print(row,flush=True);rows.append(row)
    (OUT/"results.json").write_text(json.dumps(rows,indent=2))
