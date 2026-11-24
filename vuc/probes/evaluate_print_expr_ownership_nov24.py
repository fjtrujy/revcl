#!/usr/bin/env python3
"""Real AST printer source/owner lifetime controls with mixed rodata authentication."""
from pathlib import Path
import itertools,json,re,struct,subprocess,sys
from concurrent.futures import ThreadPoolExecutor
VUC=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(VUC/"scripts"))
import match_probe as m
OUT=Path("/tmp/vuc-print-expr-ownership-nov24");OUT.mkdir(exist_ok=True)
base=(VUC/"probes/PrintASTExprFreshNov24.cpp").read_text()
config=json.loads((VUC/"config/print_ast_expr_partial_nov24.json").read_text())
addresses={b" # \0":0x8072fa6,b" #\0":0x8072faa,b"(\0":0x8075c5d,b", \0":0x80730a6,b")\0":0x8072803}
def map_data(obj):
    raw=obj.read_bytes()
    sections,_=m.elf_sections(raw)
    data=m.section_bytes(raw,sections[".rodata"][1])
    reloc=m.section_bytes(raw,sections[".rel.rodata"][1])
    if len(reloc)!=48:raise ValueError("not six table relocations")
    table=struct.unpack_from("<I",reloc)[0]
    if table+24>len(data):raise ValueError("table outside section")
    ranges=[]
    for start,end in [(0,table),(table+24,len(data))]:
        pos=start
        while pos<end:
            if data[pos]==0:
                # Original 0x8072faa " #" terminates at 0x8072fac;
                # zero alignment bytes 0x8072fad..0x8072faf precede
                # the original 4-byte aligned statement switch table.
                pad=end-pos
                if pad>3 or data[pos:end]!=b"\0"*pad or end%4:
                    raise ValueError("unknown literal/padding range")
                ranges.append(dict(offset=pos,size=pad,address=hex(0x8072fb0-pad)))
                pos=end
                continue
            lit=data[pos:end].split(b"\0",1)[0]+b"\0"
            if lit not in addresses:raise ValueError("unknown literal "+repr(lit))
            ranges.append(dict(offset=pos,size=len(lit),address=hex(addresses[lit])))
            pos+=len(lit)
    return dict(config,relocation_literals={".rodata":ranges},
                relocation_jump_tables={".rodata":dict(offset=table,entries=6,address="0x08072fd8")})
def source(mode,style,pop):
    code=base
    if mode==1:
        code=code.replace("ScopedNode scope(node);\n        ASTBinExpr *binary=static_cast<ASTBinExpr *>(node);","ASTBinExpr *binary=static_cast<ASTBinExpr *>(node);\n        ScopedNode scope(binary);")
    elif mode==2:
        code=code.replace("Print(binary->left,output);","ASTExpr *left=binary->left;\n        Print(left,output);").replace("Print(binary->right,output);","ASTExpr *right=binary->right;\n        Print(right,output);")
    elif mode==3:
        code=code.replace("output << static_cast<ASTConstValExpr *>(node)->value.c_str();","const MLGameString &value=static_cast<ASTConstValExpr *>(node)->value;\n        output << value.c_str();")
    elif mode==4:
        code=code.replace("output << static_cast<ASTConstValExpr *>(node)->value.c_str();","const char *value=static_cast<ASTConstValExpr *>(node)->value.c_str();\n        output << value;")
    elif mode==5:
        code=code.replace("struct ASTBinExpr : ASTExpr { ASTExpr *left,*right; };","struct ASTBinExpr : ASTExpr { ASTExpr *left,*right; ASTExpr *Left() const {return left;} ASTExpr *Right() const {return right;} };").replace("binary->left","binary->Left()").replace("binary->right","binary->Right()")
    elif mode in (6,7,8):
        sig="void Print(ASTFunCall *call,std::ostream &output)"
        if mode==6:sig="inline "+sig
        if mode==7:sig="static inline "+sig
        fun=sig+""" {
    Print(call->callee,output);
    output << "(";
    Print(call->arguments,output,", ");
    output << ")";
}
"""
        body="""            Print(call->callee,output);
            output << "(";
            Print(call->arguments,output,", ");
            output << ")";"""
        code=code.replace(body,"            Print(call,output);")
        at=code.index("void Print(ASTExpr *node,")
        code=code[:at]+fun+code[at:]
    if style==1:
        code=code.replace("case 4:\n        {","case 4: {").replace("        }\n        return;\n    }","        return;\n    }\n    }")
    elif style==2:
        code=code.replace("case 4:\n        {","case 4: {").replace("        }\n        return;\n    }","        break;\n    }\n    }")
    elif style==3:
        code=code.replace("case 3: {\n        ScopedNode scope(node);\n        Print(static_cast<ASTLValExpr *>(node),output);\n        break;\n    }","case 3:\n        { ScopedNode scope(node); Print(static_cast<ASTLValExpr *>(node),output); }\n        break;")
    if pop==1:code=code.replace("void Pop() { if (length>0) --length; }","void Pop() { int n=length; if (n>0) length=n-1; }")
    if pop==2:code=code.replace("void Pop() { if (length>0) --length; }","void Pop() { int n=length; if (n<=0) return; length=--n; }")
    return code
def run(params):
    mode,style,pop,snap,extra=params
    key=f"m{mode}-s{style}-p{pop}-{snap}-"+"-".join(extra)
    src=OUT/(key+".cpp");src.write_text(source(mode,style,pop));obj=OUT/(key+".o")
    flags=["-O2","-frename-registers",*extra]
    proc=subprocess.run(["/tmp/vuc-binutils215/g++-"+snap+"-as215",*flags,"-I",str(VUC/"probes"),"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if proc.returncode:return dict(key=key,error=proc.stderr[-400:])
    nm=subprocess.check_output(["nm","-S",str(obj)],text=True);size=int(re.search(r"^\w+ (\w+) T "+config["function"],nm,re.M)[1],16)
    row=dict(key=key,flags=flags,compiler=snap,size=size)
    if size==config["size"]:
        try:
            c=map_data(obj);path=OUT/(key+".json");path.write_text(json.dumps(c,indent=2))
            score=m.run(obj,path);row.update(matched=score["exact_bytes"],relocations=score["relocations"],literals=score["verified_literal_bytes"],table=score["verified_jump_table_bytes"])
        except ValueError as e:row["error"]=str(e)
    return row
if __name__=="__main__":
    params=list(itertools.product(range(9),range(4),[0],["jan25","dec06"],[[]]))
    params+=list(itertools.product([0,6,7],[0],[1,2],["jan25"],[[]]))
    params+=list(itertools.product([0,6,7,8],[0],[0],["jan25"],[["-finline-functions"],["-fno-schedule-insns2"],["-falign-jumps=1"]]))
    rows=[]
    with ThreadPoolExecutor(max_workers=4) as pool:
        for row in pool.map(run,params):
            print(row,flush=True);rows.append(row)
    (OUT/"results.json").write_text(json.dumps(rows,indent=2))
