#!/usr/bin/env python3
"""Replay closest previously generated source controls with configured GAS.

The prior evaluator outputs must exist in the oracle guest. Select distinct
source/flag recipes by prior extent distance, not by unchecked overlap.
"""
import argparse, hashlib, json, re, subprocess, sys
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
VUC=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(VUC/"scripts"))
import match_probe as m
from evaluate_canonize_expr_nov24 import config as canonize_config
from evaluate_gas215_configured_nov24 import map_readonly, original_string
def config(name):return json.loads((VUC/"config"/name).read_text())
def cases():
    gen=json.loads(Path("/tmp/vuc-gen-inline-asm-ranges-nov24/manifest.json").read_text())
    groups=[
      ("canonize-expr-ctor-layout-nov24",canonize_config,12),
      ("bind-inline-asm-position-nov24",config("bind_inline_asm_research_nov24.json"),16),
      ("translate-decl-scope-nov24",config("translate_ast_decl_research_nov24.json"),16),
      ("gen-inline-asm-switch-nov24",gen,8),
      ("gen-inline-asm-ranges-nov24",gen,8)]
    for group,cfg,limit in groups:
        d=Path("/tmp/vuc-"+group)
        rows=json.loads((d/"results.json").read_text())
        seen=set()
        for r in sorted((r for r in rows if "size" in r),key=lambda r:abs(r["size"]-cfg["size"])):
            src=d/(r["key"]+".cpp")
            if not src.is_file():continue
            digest=hashlib.sha256(src.read_bytes()).hexdigest()
            if digest in seen:continue
            seen.add(digest)
            flags=r.get("flags",["-O2","-frename-registers"])
            # Test genuine default alignment first, then the previous flags.
            default=[f for f in flags if not f.startswith("-falign-")]
            for opts in {tuple(default),tuple(flags)}:
                yield group,src,cfg,list(opts)
            if len(seen)>=limit:break
def run(item,compiler,out):
    i,(group,src,cfg,flags)=item
    obj=out/(str(i)+".o")
    r=dict(group=group,source=str(src),flags=flags,expected=cfg["size"],object=str(obj))
    cp=subprocess.run([compiler,*flags,"-I",str(VUC/"probes"),"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if cp.returncode:return dict(r,error=cp.stderr[-500:])
    nm=subprocess.check_output(["nm","-S","--defined-only",str(obj)],text=True)
    hit=re.search(r"^\w+ (\w+) \w "+re.escape(cfg["function"])+r"$",nm,re.M)
    if not hit:return dict(r,error="function not emitted")
    r["size"]=int(hit[1],16)
    if r["size"]==cfg["size"]:
        try:
            c=dict(cfg,source=str(src),flags=flags)
            if group.startswith("canonize"):
                addresses={original_string(a):a for a in (0x080723e0,0x08072420,0x0807247f,0x08072487)}
                c=map_readonly(obj,c,addresses)
            elif group.startswith("translate-decl"):
                c=map_readonly(obj,c,{b"\\\0":0x08075f7d},(0x08075fd8,5))
            elif group.startswith("gen-inline"):
                c=map_readonly(obj,c,{b"%s\0":0x080730bb})
            p=out/(str(i)+".json");p.write_text(json.dumps(c,indent=2)+"\n")
            score=m.run(obj,p)
            r.update(matched=score["exact_bytes"],relocations=score["relocations"],literals=score["verified_literal_bytes"],table=score["verified_jump_table_bytes"],manifest=str(p))
        except (ValueError,KeyError,OSError) as e:r["error"]=str(e)
    return r
def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("--compiler",required=True);p.add_argument("--out",type=Path,required=True);a=p.parse_args()
    a.out.mkdir(parents=True,exist_ok=True);rows=[]
    with ThreadPoolExecutor(max_workers=2) as pool:
        for row in pool.map(lambda i:run(i,a.compiler,a.out),enumerate(cases())):
            print(row,flush=True);rows.append(row)
            (a.out/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
if __name__=="__main__":main()
