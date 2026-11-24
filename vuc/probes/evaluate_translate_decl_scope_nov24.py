#!/usr/bin/env python3
"""Historical declaration translation: return ownership and string construction."""
from pathlib import Path
import itertools,json,re,subprocess,sys
from concurrent.futures import ThreadPoolExecutor
VUC=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(VUC/"scripts"))
import match_probe as m
OUT=Path("/tmp/vuc-translate-decl-scope-nov24");OUT.mkdir(exist_ok=True)
base=(VUC/"probes/TranslateASTDeclFreshNov24.cpp").read_text()
cfg=VUC/"config/translate_ast_decl_research_nov24.json"
def source(guard,ret,construct,owner):
    code=base
    if guard==1:
        code=code.replace("    if (!node) return 0;\n    switch (node->kind) {","    if (node) {\n    switch (node->kind) {").replace("    }\n    return 0;\n}","    }\n    }\n    return 0;\n}")
    elif guard==2:code=code.replace("case -1: return 0;","case -1: break;")
    if ret==1:
        code=code.replace("        if (decl->initializer) return Translate(decl->initializer);\n        break;","        if (decl->initializer) return Translate(decl->initializer);\n        return 0;")
    elif ret==2:
        code=code.replace("        if (decl->initializer) return Translate(decl->initializer);\n        break;","        return decl->initializer ? Translate(decl->initializer) : 0;")
    elif ret==3:
        code=code.replace("        if (decl->initializer) return Translate(decl->initializer);\n        break;","        if (decl->initializer) return Translate(decl->initializer);\n    }\n        return 0;\n    {").replace("    {\n    }\n    case","    case")
    if construct:
        code=code.replace("entry->registerName=type.indirect ?","MLGameString registerName=type.indirect ?").replace("            entry->registerName;","            entry->registerName;\n        entry->registerName=registerName;").replace(" : name;"," : name;\n        entry->registerName=registerName;")
    if owner==1:
        code=code.replace("struct Type {","struct Type {").replace("unsigned char properties[3];","unsigned char properties[3];\n    bool IsIndirect() const { return indirect; }").replace("type.indirect ?","type.IsIndirect() ?")
    elif owner==2:
        code=code.replace("Type type=entry->type;","const Type type=entry->type;").replace("Type type=decl->entry->type;","const Type type=decl->entry->type;")
    return code
def run(params):
    guard,ret,construct,owner,flags=params
    key=f"g{guard}-r{ret}-c{construct}-o{owner}-"+"-".join(flags)
    src=OUT/(key+".cpp");src.write_text(source(guard,ret,construct,owner));obj=OUT/(key+".o")
    opts=["-O2","-frename-registers",*flags]
    cp=subprocess.run(["/tmp/vuc-binutils215/g++-jan25-as215",*opts,"-I",str(VUC/"probes"),"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if cp.returncode:return dict(key=key,error=cp.stderr[-400:])
    nm=subprocess.check_output(["nm","-S",str(obj)],text=True);size=int(re.search(r"^\w+ (\w+) T _Z9TranslateP7ASTDecl$",nm,re.M)[1],16)
    row=dict(key=key,flags=opts,size=size)
    if size==1170:
        try:
            score=m.run(obj,cfg);row.update(matched=score["exact_bytes"],relocations=score["relocations"],literals=score["verified_literal_bytes"],table=score["verified_jump_table_bytes"])
        except ValueError as e:row["error"]=str(e)
    return row
if __name__=="__main__":
    params=list(itertools.product(range(3),range(4),range(2),[0],[[],["-falign-jumps=1"],["-falign-jumps=4"],["-falign-jumps=8"]]))
    params+=list(itertools.product([0,1],[0,1],range(2),[1,2],[[],["-falign-jumps=1"]]))
    rows=[]
    with ThreadPoolExecutor(max_workers=4) as pool:
        for row in pool.map(run,params):
            print(row,flush=True);rows.append(row)
    (OUT/"results.json").write_text(json.dumps(rows,indent=2))
