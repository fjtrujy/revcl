#!/usr/bin/env python3
"""Revisit Binder_Bind with authenticated GAS alignment and real vector owners."""
import argparse, itertools, json, re, subprocess, sys
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
VUC=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(VUC/"scripts"))
import match_probe as m
from evaluate_gas215_configured_nov24 import map_readonly
base=(VUC/"probes/BinderBindASTModuleFreshOct15s.cpp").read_text()
cfg={"function":"_Z11Binder_BindP9ASTModule","address":"0x0804e980","size":552,
     "relocations":{"_ZN11SymbolTable10BeginScopeEv":"0x0806a470",
       "_Z16AddFloat4MembersR11SymbolTable":"0x0804d7c0",
       "_ZNSt6vectorI11MLHashTableI12MLGameStringP16SymbolTableEntry9MLHashFunIS1_ELi513EESaIS6_EE7reserveEj":"0x0804ec50",
       "_Z4BindI12MLGameStringEvR11ASTNodeListIT_ER11SymbolTable":"0x0804f060",
       "_Z4BindIP10ASTVarDeclEvR11ASTNodeListIT_ER11SymbolTable":"0x0804edd0",
       "_Z4BindIP7ASTDeclEvR11ASTNodeListIT_ER11SymbolTable":"0x0804f0a0",
       "_ZN12MLGameStringC1EPKcb":"0x08071720","_ZN11SymbolTable4FindERK12MLGameStringb":"0x0806a3f0",
       "_ZN11SymbolTable8EndScopeEv":"0x0806a500",
       "_ZN11MLHashTableI12MLGameStringP16SymbolTableEntry9MLHashFunIS0_ELi513EE5clearEv":"0x0804f020",
       "_ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj":"0x0804997c",
       "_Unwind_Resume":"0x0804998c","float4MemSymbols":"0x0808ac08","exportModule":"0x0808abfd"},
     "verified_reference_objects":{".bss":{"float4MemSymbols":"0x0808ac08","exportModule":"0x0808abfd"}}}
def source(owner,main,scope):
    code=base
    if owner==1:code=code.replace("SymbolTable() {scopes.reserve(100);}","SymbolTable():scopes() {scopes.reserve(100);}")
    elif owner==2:code=code.replace("    std::vector<Scope> scopes;\n    SymbolTable() {scopes.reserve(100);}","    std::vector<Scope> scopes;\n    SymbolTable() {scopes.reserve(100);}\n    ~SymbolTable() {}")
    elif owner==3:code=code.replace("struct SymbolTable {\n    std::vector<Scope> scopes;\n    SymbolTable() {scopes.reserve(100);}","struct SymbolTable : public std::vector<Scope> {\n    SymbolTable() {reserve(100);}")
    elif owner==4:code=code.replace("SymbolTable() {scopes.reserve(100);}","SymbolTable() {scopes.reserve(100);}\n    ~SymbolTable() throw() {}")
    if main==1:code=code.replace('    MLGameString mainName("main",false);\n    if (!table.Find(mainName,false)) exportModule=true;', '    if (!table.Find(MLGameString("main",false),false)) exportModule=true;')
    elif main==2:code=code.replace('    MLGameString mainName("main",false);','    const MLGameString mainName("main",false);')
    elif main==3:code=code.replace('    MLGameString mainName("main",false);\n    if (!table.Find(mainName,false)) exportModule=true;', '    { MLGameString mainName("main",false);\n      if (!table.Find(mainName,false)) exportModule=true; }')
    if scope==1:code=code.replace("    SymbolTable table;","    {\n    SymbolTable table;").replace("    float4MemSymbols.EndScope();\n}","    float4MemSymbols.EndScope();\n    }\n}")
    elif scope==2:code=code.replace("    SymbolTable table;","    {\n    SymbolTable table;").replace("    float4MemSymbols.EndScope();\n}","    }\n    float4MemSymbols.EndScope();\n}")
    return code
def run(item,compiler,out):
    owner,main,scope=item;key=f"o{owner}-m{main}-s{scope}"
    src=out/(key+".cpp");src.write_text(source(*item));obj=out/(key+".o")
    flags=["-O2","-frename-registers"]
    cp=subprocess.run([compiler,*flags,"-I",str(VUC/"probes"),"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    r=dict(key=key,flags=flags)
    if cp.returncode:return dict(r,error=cp.stderr[-400:])
    nm=subprocess.check_output(["nm","-S","--defined-only",str(obj)],text=True)
    hit=re.search(r"^\w+ (\w+) \w "+re.escape(cfg["function"])+r"$",nm,re.M)
    if not hit:return dict(r,error="function not emitted")
    r["size"]=int(hit[1],16)
    if r["size"]==cfg["size"]:
        try:
            c=map_readonly(obj,dict(cfg,source=str(src),flags=flags),{b"main\0":0x08072301,b"vector::reserve\0":0x08072306})
            p=out/(key+".json");p.write_text(json.dumps(c,indent=2)+"\n")
            s=m.run(obj,p);r.update(matched=s["exact_bytes"],relocations=s["relocations"],literals=s["verified_literal_bytes"],diffs=s["different_offsets"])
        except (ValueError,KeyError,OSError) as e:r["error"]=str(e)
    return r
def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("--compiler",required=True);p.add_argument("--out",type=Path,required=True);a=p.parse_args()
    a.out.mkdir(parents=True,exist_ok=True);rows=[]
    with ThreadPoolExecutor(max_workers=2) as pool:
        for row in pool.map(lambda i:run(i,a.compiler,a.out),itertools.product(range(5),range(4),range(3))):
            print(row,flush=True);rows.append(row)
            (a.out/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
if __name__=="__main__":main()
