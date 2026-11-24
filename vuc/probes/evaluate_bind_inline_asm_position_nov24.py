#!/usr/bin/env python3
"""Source-owner and genuine scanner-control-flow experiments for BindInlineAsm."""
from pathlib import Path
import itertools,json,re,subprocess,sys
from concurrent.futures import ThreadPoolExecutor
VUC=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(VUC/"scripts"))
import match_probe as m
OUT=Path("/tmp/vuc-bind-inline-asm-position-nov24");OUT.mkdir(exist_ok=True)
base=(VUC/"probes/BindInlineAsmBufferOwnerNov24.cpp").read_text()
config=json.loads((VUC/"config/bind_inline_asm_research_nov24.json").read_text())
config["relocation_objects"]={".data":{"line":"0x08077040","word":"0x08077440"}}
def source(scanner,mnemonic,append,position,vector):
    code=base
    if scanner==1:
        a=code.index("    while (*input==");b=code.index("    linePosition=",a)
        code=code[:a]+'''    for (;;) {
        switch (*input) {
        case ' ': case '\\t': case '\\n':
            ++currentPosition; ++input; continue;
        default: break;
        }
        break;
    }
'''+code[b:]
        a=code.index("            while (*operand=='\\t'")
        b=code.index("        }\n    }\n}",a)
        code=code[:a]+'''            for (;;) {
                switch (*operand) {
                case ' ': case '\\t': case '\\n':
                    ++currentPosition; ++operand; continue;
                default: break;
                }
                break;
            }
'''+code[b:]
    elif scanner==2:
        code=code.replace("while (*input=='\\t' || *input=='\\n' || *input==' ')","while (*input==' ' || *input=='\\t' || *input=='\\n')").replace("while (*operand=='\\t' || *operand=='\\n' || *operand==' ')","while (*operand==' ' || *operand=='\\t' || *operand=='\\n')")
    if mnemonic==1:
        a=code.index("        while (*operand!='\\t'");b=code.index("        ++currentPosition;\n        ++operand;",a)
        code=code[:a]+'''        for (;;) {
            switch (*operand) {
            case ' ': case '\\t': case 0: break;
            default: ++currentPosition; ++operand; continue;
            }
            break;
        }
'''+code[b:]
    elif mnemonic==2:
        a=code.index("        while (*operand!='\\t'");b=code.index("        ++currentPosition;\n        ++operand;",a)
        code=code[:a]+'''        for (;;) {
            char c=*operand;
            if (c=='\\t') break;
            if (c>'\\t') { if (c==' ') break; }
            else if (!c) break;
            ++currentPosition;
            ++operand;
        }
'''+code[b:]
    if append==1:
        code=code.replace("struct AsmVariable { unsigned offset; SymbolTableEntry *symbol; };","struct AsmVariable { unsigned offset; SymbolTableEntry *symbol; AsmVariable(unsigned o,SymbolTableEntry *s):offset(o),symbol(s) {} };").replace("AsmVariable variable={wordPosition,entry};","AsmVariable variable(wordPosition,entry);")
    if position:
        a=code.index("        currentPosition=linePosition;")
        b=code.index("        while (*operand) {",a)
        part=code[a:b].replace("currentPosition=linePosition;","int pos=linePosition;\n        currentPosition=pos;").replace("++currentPosition","++pos")
        if position==1:
            part+="        currentPosition=pos;\n"
        else:
            part=part.replace("        ++pos;\n        ++operand;","        currentPosition=++pos;\n        ++operand;")
        code=code[:a]+part+code[b:]
    if vector:
        code=code.replace("struct ASTAsmStmt {","template<> void std::vector<AsmVariable>::_M_insert_aux(iterator,const AsmVariable &);\nstruct ASTAsmStmt {")
    return code
def run(params):
    scanner,mnemonic,append,position,vector,limit,extra=params
    key=f"s{scanner}-m{mnemonic}-a{append}-p{position}-v{vector}-l{limit}-"+"-".join(extra)
    src=OUT/(key+".cpp");src.write_text(source(scanner,mnemonic,append,position,vector));obj=OUT/(key+".o")
    opts=["-O2","-frename-registers","-fno-zero-initialized-in-bss",*([f"-finline-limit={limit}"] if limit else []),*extra]
    cp=subprocess.run(["/tmp/vuc-binutils215/g++-jan25-as215",*opts,"-I",str(VUC/"probes"),"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if cp.returncode:return dict(key=key,error=cp.stderr[-400:])
    nm=subprocess.check_output(["nm","-S",str(obj)],text=True)
    size=int(re.search(r"^\w+ (\w+) T "+config["function"]+"$",nm,re.M)[1],16)
    row=dict(key=key,flags=opts,size=size)
    if size==450:
        try:
            p=OUT/(key+".json");p.write_text(json.dumps(config,indent=2))
            score=m.run(obj,p);row.update(matched=score["exact_bytes"],relocations=score["relocations"],literals=score["verified_literal_bytes"])
        except ValueError as e:row["error"]=str(e)
    return row
if __name__=="__main__":
    params=list(itertools.product([1],[1,2],[0,1],[1,2],[0],[100,150],[[],["-falign-loops=4"]]))
    params+=list(itertools.product([1],[1,2],[0,1],[0,1,2],[1],[0],[[],["-falign-loops=4"]]))
    rows=[]
    with ThreadPoolExecutor(max_workers=4) as pool:
        for row in pool.map(run,params):
            print(row,flush=True);rows.append(row)
    (OUT/"results.json").write_text(json.dumps(rows,indent=2))
