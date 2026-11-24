#!/usr/bin/env python3
"""Check normal/exceptional scope cleanup after recovering all jump-table targets."""
from evaluate_bind_expr_growth_nov24 import VUC,m,config,base,start,end,models
import itertools,json,re,subprocess,struct
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
OUT=Path("/tmp/vuc-bind-expr-cleanup-nov24");OUT.mkdir(exist_ok=True)
base=base[:start]+models[1]+base[end:]
manifest=OUT/"manifest.json";manifest.write_text(json.dumps(config,indent=2))
pops=[
"void Pop() { if (length>0) --length; }",
"void Pop() { int oldLength=length; if (oldLength>0) length=oldLength-1; }",
"void Pop() { if (length<=0) return; --length; }",
"void Pop() { if (length>0) length--; }",
"void Pop() { int oldLength=length; if (oldLength<=0) return; length=--oldLength; }",
]
def run(params):
    pop,style,snap,extra=params
    code=base.replace(pops[0],pops[pop])
    if style==1:
        code=code.replace("Bind(static_cast<ASTFunCallExpr *>(node)->call,symbols);\n        break;","Bind(static_cast<ASTFunCallExpr *>(node)->call,symbols);\n        return;")
    elif style==2:
        code=code.replace("case 4: {\n        ScopedNode scope(node);\n        Bind(static_cast<ASTFunCallExpr *>(node)->call,symbols);\n        break;\n    }","case 4:\n        { ScopedNode scope(node);\n          Bind(static_cast<ASTFunCallExpr *>(node)->call,symbols); }\n        return;")
    elif style==3:
        code=code.replace("case 4: {\n        ScopedNode scope(node);\n        Bind(static_cast<ASTFunCallExpr *>(node)->call,symbols);","case 4: {\n        ASTFunCallExpr *call=static_cast<ASTFunCallExpr *>(node);\n        ScopedNode scope(call);\n        Bind(call->call,symbols);")
    key=f"p{pop}-s{style}-{snap}-"+("-".join(extra))
    src=OUT/(key+".cpp");src.write_text(code);obj=OUT/(key+".o")
    flags=["-O2","-frename-registers",*extra]
    cp=subprocess.run(["/tmp/vuc-binutils215/g++-"+snap+"-as215",*flags,"-I",str(VUC/"probes"),"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if cp.returncode:return dict(key=key,error=cp.stderr[-400:])
    nm=subprocess.check_output(["nm","-S",str(obj)],text=True);size=int(re.search(r"^\w+ (\w+) T "+config["function"],nm,re.M)[1],16)
    data=obj.read_bytes();sections,_=m.elf_sections(data);raw=m.section_bytes(data,sections[".rodata"][1])
    table=list(struct.unpack("<6I",raw)) if len(raw)==24 else []
    row=dict(key=key,flags=flags,compiler=snap,size=size,table=table)
    if size==959:
        try:
            score=m.run(obj,manifest);row.update(matched=score["exact_bytes"],relocations=score["relocations"],jump_table_bytes=score["verified_jump_table_bytes"])
        except ValueError as e:row["error"]=str(e)
    return row
if __name__=="__main__":
    params=list(itertools.product(range(5),range(4),["jan25","dec06"],[[]]))
    params+=list(itertools.product([0,1,2],[0],["jan25"],[["-fno-guess-branch-probability"],["-fno-reorder-blocks"],["-falign-loops=8"],["-falign-loops=4"]]))
    rows=[]
    with ThreadPoolExecutor(max_workers=4) as pool:
        for row in pool.map(run,params):
            print(row,flush=True);rows.append(row)
    (OUT/"results.json").write_text(json.dumps(rows,indent=2))
