#!/usr/bin/env python3
"""Test source-level list resize ownership and scoped AST node handling."""
from evaluate_bind_expr_nov24 import VUC,m,config
import itertools,json,re,subprocess
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
OUT=Path("/tmp/vuc-bind-expr-growth-nov24");OUT.mkdir(exist_ok=True)
base=(VUC/"probes/BindASTExprFreshNov24.cpp").read_text().replace("entries[previous]=node;\n        ++length;","entries[length++]=node;")
start=base.index("    void Add(")
end=base.index("    void Pop()",start)
models=[
base[start:end],
"""    void Resize(int expanded) {
        int previous=length;
        ASTNode **old=entries;
        entries=new ASTNode *[expanded];
        if (old) __builtin_memcpy(entries,old,previous*sizeof(ASTNode *));
        capacity=expanded;
        length=previous;
    }
    void Add(ASTNode *const &node) {
        if (length>=capacity) Resize(capacity ? 2*capacity : 16);
        entries[length++]=node;
    }
""",
"""    void Add(ASTNode *const &node) {
        if (length>=capacity) {
            int expanded=capacity ? 2*capacity : 16;
            int previous=length;
            ASTNode **old=entries;
            entries=new ASTNode *[expanded];
            if (old) __builtin_memcpy(entries,old,previous*sizeof(ASTNode *));
            length=previous;
            capacity=expanded;
        }
        entries[length++]=node;
    }
""",
"""    void Add(ASTNode *const &node) {
        if (length>=capacity) {
            int previous=length;
            ASTNode **old=entries;
            int expanded=capacity ? 2*capacity : 16;
            entries=new ASTNode *[expanded];
            if (old) __builtin_memcpy(entries,old,previous*sizeof(ASTNode *));
            capacity=expanded;
            length=previous;
        }
        entries[length++]=node;
    }
""",
]
manifest=OUT/"manifest.json";manifest.write_text(json.dumps(config,indent=2))
def run(params):
    model,guard,flags=params
    code=base[:start]+models[model]+base[end:]
    if guard==1:
        code=code.replace("struct ScopedNode {","struct ScopedNode {\n    ASTNode *node;").replace("explicit ScopedNode(ASTNode *node) { matchStack.Add(node); }","explicit ScopedNode(ASTNode *n):node(n) { matchStack.Add(node); }")
    elif guard==2:
        code=code.replace("struct ScopedNode {","struct ScopedNode {\n    MatchStack &stack;").replace("explicit ScopedNode(ASTNode *node) { matchStack.Add(node); }","explicit ScopedNode(ASTNode *node):stack(matchStack) { stack.Add(node); }").replace("~ScopedNode() { matchStack.Pop(); }","~ScopedNode() { stack.Pop(); }")
    key=f"m{model}-g{guard}-"+("-".join(flags))
    src=OUT/(key+".cpp");src.write_text(code);obj=OUT/(key+".o")
    opts=["-O2","-frename-registers",*flags]
    cp=subprocess.run(["/tmp/vuc-binutils215/g++-jan25-as215",*opts,"-I",str(VUC/"probes"),"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if cp.returncode:return dict(key=key,error=cp.stderr[-400:])
    nm=subprocess.check_output(["nm","-S",str(obj)],text=True);size=int(re.search(r"^\w+ (\w+) T "+config["function"],nm,re.M)[1],16)
    data=obj.read_bytes();sections,_=m.elf_sections(data)
    import struct
    raw=m.section_bytes(data,sections[".rodata"][1])
    table=list(struct.unpack("<6I",raw)) if len(raw)==24 else []
    row=dict(key=key,flags=opts,size=size,table=table)
    if size==959:
        try:
            score=m.run(obj,manifest);row.update(matched=score["exact_bytes"],relocations=score["relocations"],jump_table_bytes=score["verified_jump_table_bytes"])
        except ValueError as e:row["error"]=str(e)
    return row
if __name__=="__main__":
    rows=[]
    flags=[[],["-falign-jumps=1"],["-falign-loops=1"],["-falign-labels=1","-falign-loops=1"],["-fno-crossjumping"]]
    with ThreadPoolExecutor(max_workers=4) as pool:
        for row in pool.map(run,itertools.product(range(len(models)),range(3),flags)):
            print(row,flush=True);rows.append(row)
    (OUT/"results.json").write_text(json.dumps(rows,indent=2))
