#!/usr/bin/env python3
"""Test historical processor/optimization controls on authenticated near matches.

The original-length, relocation/data authenticated comparator is unchanged.
The old manifest is tried first, then only original literal values and table
addresses from that manifest are used for mergeable read-only sections.
"""
import argparse, json, re, subprocess, sys
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
VUC=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(VUC/"scripts"))
import match_probe as m
from evaluate_gas215_configured_nov24 import map_readonly,literal_addresses
TARGETS=[
 "instruction_arena_cleanup_unit_oct14_probe.json",
 "print_ast_fun_context_oct14_probe.json",
 "script_error_probe.json",
 "print_ast_lval_partial_nov24.json",
 "print_ast_expr_partial_nov24.json",
 "print_ast_decl_partial_nov24.json",
 "scope_vector_insert_partial_oct15i.json",
 "binder_module_gas_configured_partial_nov24.json",
 "bind_ast_fun_call_gas_configured_partial_nov24.json",
 "print_ast_stmt_gas_configured_partial_nov24.json",
]
EXTRAS=[
 [],["-fno-merge-constants"],["-mcpu=i386"],["-mcpu=i486"],
 ["-mcpu=i586"],["-mcpu=i686"],["-mcpu=pentium2"],["-mcpu=pentium3"],
 ["-mcpu=pentium4"],["-mcpu=athlon"],["-fno-schedule-insns2"],
 ["-fno-sched-interblock"],["-fno-sched-spec"],["-fno-caller-saves"],
 ["-fno-gcse"],["-fno-cse-follow-jumps"],["-fno-cse-skip-blocks"],
 ["-fno-expensive-optimizations"],["-fno-regmove"],
 ["-fno-rename-registers"],["-frename-registers"],["-fno-peephole2"],
 ["-fno-crossjumping"],["-fno-if-conversion"],["-fno-if-conversion2"]
]
def run(item,compiler,out):
    target,extra=item
    cfg=json.loads((VUC/"config"/target).read_text())
    flags=cfg["flags"]+extra
    name=target.removesuffix(".json")+"-"+"-".join(extra)
    obj=out/(name+".o");src=VUC.parent/cfg["source"]
    row=dict(target=target,flags=flags,object=str(obj))
    cp=subprocess.run([compiler,*flags,"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if cp.returncode:return dict(row,error=cp.stderr[-400:])
    nm=subprocess.check_output(["nm","-S","--defined-only",str(obj)],text=True)
    hit=re.search(r"^\w+ (\w+) \w "+re.escape(cfg["function"])+r"$",nm,re.M)
    if not hit:return dict(row,error="symbol not emitted")
    row["size"]=int(hit[1],16)
    if row["size"]!=cfg["size"]:return row
    p=out/(name+".json")
    cfg["flags"]=flags;p.write_text(json.dumps(cfg,indent=2)+"\n")
    try:score=m.run(obj,p)
    except ValueError as first:
        try:
            tables=list(cfg.get("relocation_jump_tables",{}).values())
            table=(int(tables[0]["address"],0),tables[0]["entries"]) if len(tables)==1 else None
            addresses=literal_addresses(cfg)
            if not addresses and not table:raise first
            c=map_readonly(obj,cfg,addresses,table,False)
            p.write_text(json.dumps(c,indent=2)+"\n")
            score=m.run(obj,p)
        except (ValueError,KeyError) as e:return dict(row,error=str(e))
    return dict(row,matched=score["exact_bytes"],relocations=score["relocations"],
      literals=score["verified_literal_bytes"],table=score["verified_jump_table_bytes"],
      diffs=score["different_offsets"],manifest=str(p))
def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("--compiler",required=True);p.add_argument("--out",type=Path,required=True);p.add_argument("--target",action="append");p.add_argument("--quick",action="store_true");a=p.parse_args()
    a.out.mkdir(parents=True,exist_ok=True);rows=[]
    targets=a.target or TARGETS
    extras=[[],["-fno-merge-constants"],["-frename-registers"]] if a.quick else EXTRAS
    with ThreadPoolExecutor(max_workers=2) as pool:
        for row in pool.map(lambda x:run(x,a.compiler,a.out),[(t,e) for t in targets for e in extras]):
            print({k:v for k,v in row.items() if k!="diffs"},flush=True);rows.append(row)
            (a.out/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
if __name__=="__main__":main()
