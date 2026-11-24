#!/usr/bin/env python3
"""Check real AST declaration printer lifetimes and method boundaries."""
from pathlib import Path
import itertools,json,re,subprocess,sys
from concurrent.futures import ThreadPoolExecutor
VUC=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(VUC/"scripts"))
import match_probe as m
OUT=Path("/tmp/vuc-print-decl-ownership-nov24");OUT.mkdir(exist_ok=True)
base=(VUC/"probes/PrintASTDeclFreshNov24.cpp").read_text()
config=VUC/"config/print_ast_decl_partial_nov24.json"
def source(mode,style,pop):
    code=base
    if mode==1:
        code=code.replace("if (decl->body) Print(decl->body,output);","ASTStmt *body=decl->body;\n            if (body) Print(body,output);")
    elif mode==2:
        code=code.replace("if (decl->body) Print(decl->body,output);\n            else output << ';';","if (!decl->body) output << ';';\n            else Print(decl->body,output);")
    elif mode==3:
        code=code.replace("ScopedNode scope(node);\n            ASTFunctionDecl *decl=static_cast<ASTFunctionDecl *>(node);","ASTFunctionDecl *decl=static_cast<ASTFunctionDecl *>(node);\n            ScopedNode scope(decl);")
    elif mode==4:
        code=code.replace("output << decl->name.c_str() << \"(\";","const char *name=decl->name.c_str();\n        output << name << \"(\";")
    elif mode==5:
        code=code.replace("output << decl->name.c_str() << \"(\";","std::ostream &nameOutput=output << decl->name.c_str();\n        nameOutput << \"(\";")
    elif mode==6:
        code=code.replace('Print(decl->parameters,output,", ");','ASTNodeList<ASTVarDecl *> &parameters=decl->parameters;\n        Print(parameters,output,", ");')
    elif mode==7:
        code=code.replace("struct ASTFunctionDecl : ASTDecl { unsigned field12; ASTStmt *body; };","struct ASTFunctionDecl : ASTDecl { unsigned field12; ASTStmt *body; ASTStmt *GetBody() const {return body;} };").replace("decl->body","decl->GetBody()")
    elif mode==8:
        # The original function has a real prototype printer body. Test it
        # as a source-level helper instead of manually spelling the sequence.
        a=code.index("void Print(ASTDecl *node,")
        helper='''static inline void Print(ASTFuncDecl *decl,std::ostream &output)
{
    output << decl->name.c_str() << "(";
    Print(decl->parameters,output,", ");
    output << ")";
}
'''
        code=code[:a]+helper+code[a:]
        a=code.index('        output << decl->name.c_str()')
        b=code.index('        break;',a)
        code=code[:a]+"        Print(decl,output);\n"+code[b:]
    if style==1:
        code=code.replace("case 3:\n        {","case 3: {").replace("        }\n        return;\n    }","        break;\n    }\n    }")
    elif style==2:
        code=code.replace("case 3:\n        {","case 3: {").replace("        }\n        return;\n    }","        return;\n    }\n    }")
    elif style==3:
        code=code.replace("case 2: {","case 2:\n        {").replace('        output << ")";\n        break;\n    }','        output << ")";\n        }\n        break;')
    if pop==1:code=code.replace("void Pop() { if (length>0) --length; }","void Pop() { int n=length; if (n>0) length=n-1; }")
    if pop==2:code=code.replace("void Pop() { if (length>0) --length; }","void Pop() { int n=length; if (n<=0) return; length=--n; }")
    return code
def run(params):
    mode,style,pop,snap=params
    key=f"m{mode}-s{style}-p{pop}-{snap}"
    src=OUT/(key+".cpp");src.write_text(source(mode,style,pop));obj=OUT/(key+".o")
    flags=["-O2","-frename-registers"]
    cp=subprocess.run(["/tmp/vuc-binutils215/g++-"+snap+"-as215",*flags,"-I",str(VUC/"probes"),"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if cp.returncode:return dict(key=key,error=cp.stderr[-400:])
    nm=subprocess.check_output(["nm","-S",str(obj)],text=True);size=int(re.search(r"^\w+ (\w+) T _Z5PrintP7ASTDeclRSo$",nm,re.M)[1],16)
    row=dict(key=key,flags=flags,size=size)
    if size==844:
        try:
            score=m.run(obj,config);row.update(matched=score["exact_bytes"],relocations=score["relocations"],literals=score["verified_literal_bytes"],table=score["verified_jump_table_bytes"])
        except ValueError as e:row["error"]=str(e)
    return row
if __name__=="__main__":
    params=list(itertools.product(range(9),range(4),[0],["jan25"]))
    params+=list(itertools.product([0,1,2,4,8],[0],[1,2],["jan25"]))
    params+=list(itertools.product(range(9),[0],[0],["dec06"]))
    rows=[]
    with ThreadPoolExecutor(max_workers=4) as pool:
        for row in pool.map(run,params):
            print(row,flush=True);rows.append(row)
    (OUT/"results.json").write_text(json.dumps(rows,indent=2))
