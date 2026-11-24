#!/usr/bin/env python3
"""Re-evaluate previously blocked C++ source recipes with GAS feature detection."""
import argparse, json, itertools, subprocess, sys, re
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
VUC=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(VUC/"scripts"))
import match_probe as m
from evaluate_gas215_configured_nov24 import map_readonly, literal_addresses
OUT=Path("/tmp/vuc-gas-recovery-nov24");OUT.mkdir(exist_ok=True)
def config(name): return json.loads((VUC/"config"/name).read_text())
def cases():
    c=config("scope_iterator_copy_oct12_probe.json")
    for flags in [[],["-falign-jumps=1"],["-falign-jumps=4"],["-falign-jumps=8"],["-falign-loops=1"],["-falign-loops=4"],["-falign-labels=1"],["-falign-labels=4"]]:
        yield "scope",c,c["source"],["-O2","-frename-registers",*flags]
    c=config("translate_const_oct14_probe.json")
    for src,flags in itertools.product(["translate_const_glibc_oct14.cpp","translate_const_atof_oct14.cpp","translate_const_base_ctor_oct14.cpp","translate_const_oct14.cpp"],[[],["-falign-jumps=1"],["-falign-jumps=4"],["-falign-jumps=8"]]):
        yield "constant",c,"vuc/probes/"+src,["-O2","-frename-registers","-fno-merge-constants",*flags]
    c=config("get_next_word_partial_oct15e_probe.json")
    for src,flags in itertools.product(["GetNextWordNestedRangePartialOct15f.cpp","GetNextWordByteBoundsPartialOct15e.cpp","GetNextWordRange36BaselineOct15f.cpp"],[[],["-falign-jumps=1"],["-falign-jumps=4"],["-falign-jumps=8"],["-falign-loops=1"],["-falign-loops=2"],["-falign-loops=4"],["-falign-labels=1"]]):
        yield "word",c,"vuc/probes/"+src,["-O2","-frename-registers",*flags]
    c=config("bind_ast_fun_call_gas_configured_partial_nov24.json")
    for flags in [["-fno-gcse"],["-fno-cse-follow-jumps"],["-fno-cse-skip-blocks"],["-fno-expensive-optimizations"],["-fno-strength-reduce"],["-fno-schedule-insns2"],["-fno-schedule-insns"],["-fno-peephole2"],["-fno-peephole"],["-fno-optimize-sibling-calls"],["-fno-reorder-blocks"],["-fno-if-conversion"],["-fno-if-conversion2"],["-fno-regmove"],["-fno-rename-registers"]]:
        yield "bind-call",c,c["source"],["-O2","-frename-registers",*flags]
def run(item,compiler):
    i,(group,c,src,flags)=item
    key=f"{group}-{i}"
    obj=OUT/(key+".o")
    cp=subprocess.run([compiler,*flags,"-c",str(VUC.parent/src),"-o",str(obj)],capture_output=True,text=True)
    row=dict(key=key,source=src,flags=flags,expected=c["size"])
    if cp.returncode: return dict(row,error=cp.stderr[-400:])
    nm=subprocess.check_output(["nm","-S","--defined-only",str(obj)],text=True)
    match=re.search(r"^\w+ (\w+) \w "+re.escape(c["function"])+r"$",nm,re.M)
    if not match:return dict(row,error="function not emitted")
    size=int(match[1],16);row["size"]=size
    if size==c["size"]:
        try:
            cfg=dict(c,source=src,flags=flags)
            p=OUT/(key+".json");p.write_text(json.dumps(cfg,indent=2)+"\n")
            s=m.run(obj,p)
            row.update(matched=s["exact_bytes"],relocations=s["relocations"],literals=s["verified_literal_bytes"],table=s.get("verified_jump_table_bytes",0))
        except (ValueError,KeyError,OSError) as e:row["error"]=str(e)
    return row
if __name__=="__main__":
    p=argparse.ArgumentParser();p.add_argument("--compiler",required=True);args=p.parse_args()
    rows=[]
    with ThreadPoolExecutor(max_workers=2) as pool:
        for row in pool.map(lambda item:run(item,args.compiler),enumerate(cases())):
            print(row,flush=True);rows.append(row)
            (OUT/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
