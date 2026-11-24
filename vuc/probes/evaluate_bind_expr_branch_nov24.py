#!/usr/bin/env python3
"""Explore genuine switch branch probabilities after authentic table recovery."""
from evaluate_bind_expr_cleanup_nov24 import VUC,m,config,base
import itertools,json,re,subprocess,struct
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
OUT=Path("/tmp/vuc-bind-expr-branch-nov24");OUT.mkdir(exist_ok=True)
manifest=OUT/"manifest.json";manifest.write_text(json.dumps(config,indent=2))
def run(params):
    hint,null,style=params
    code=base
    if hint is not None:code=code.replace("switch (node->kind)","switch (__builtin_expect(node->kind,"+str(hint)+"))")
    if null==1:code=code.replace("if (!node) return;","if (__builtin_expect(node==0,0)) return;")
    if null==2:code=code.replace("if (!node) return;","if (__builtin_expect(node==0,1)) return;")
    if style:code=code.replace("if (length>0) --length;","if (__builtin_expect(length>0,1)) --length;")
    key=f"h{hint}-n{null}-s{style}";src=OUT/(key+".cpp");src.write_text(code);obj=OUT/(key+".o")
    flags=["-O2","-frename-registers"]
    cp=subprocess.run(["/tmp/vuc-binutils215/g++-jan25-as215",*flags,"-I",str(VUC/"probes"),"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if cp.returncode:return dict(key=key,error=cp.stderr[-400:])
    nm=subprocess.check_output(["nm","-S",str(obj)],text=True);size=int(re.search(r"^\w+ (\w+) T "+config["function"],nm,re.M)[1],16)
    data=obj.read_bytes();sections,_=m.elf_sections(data);raw=m.section_bytes(data,sections[".rodata"][1])
    table=list(struct.unpack("<6I",raw)) if len(raw)==24 else []
    row=dict(key=key,flags=flags,size=size,table=table)
    if size==959:
        try:
            score=m.run(obj,manifest);row.update(matched=score["exact_bytes"],relocations=score["relocations"],jump_table_bytes=score["verified_jump_table_bytes"])
        except ValueError as e:row["error"]=str(e)
    return row
if __name__=="__main__":
    rows=[]
    with ThreadPoolExecutor(max_workers=4) as pool:
        for row in pool.map(run,itertools.product([None,-1,0,1,2,3,4],range(3),range(2))):
            print(row,flush=True);rows.append(row)
    (OUT/"results.json").write_text(json.dumps(rows,indent=2))
