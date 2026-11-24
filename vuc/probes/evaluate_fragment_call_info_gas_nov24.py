#!/usr/bin/env python3
"""Replay recovered fragment and call-information source ownership with GAS."""
import argparse, hashlib, itertools, json, re, subprocess, sys
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
VUC=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(VUC/"scripts"))
import match_probe as m
from evaluate_gas215_configured_nov24 import map_readonly,original_string
FRAG={"function":"_Z8AssemblePN2IR13Fragment_DataER15InstructionList","address":"0x08054550","size":457,
"relocations":{"_ZNK12MLGameString5c_strEv":"0x08071800","_ZN15InstructionList3AddEPKcz":"0x08051570","_ZN12MLTempStringC1EPKcz":"0x08071bb0","_ZN12MLTempStringplERKS_":"0x08071dc0","_ZN12MLTempStringpLERKS_":"0x08071d80","_Z8AssemblePN2IR9Stmt_DataER15InstructionList":"0x08054720","_ZN15InstructionList4AddLERK12MLGameString":"0x080516b0"}}
LITS={original_string(a):a for a in (0x08072862,0x08072872,0x080730a7,0x08072880,0x080727df,0x080721ea)}
CALL={"function":"_Z17TranslateCallInfoP10ASTFunCall","address":"0x0806ab10","size":644,"relocations":{"_Znaj":"0x080499ac","memcpy":"0x080498ac"}}
def cases():
    for target,cfg,paths in [
        ("fragment",FRAG,[VUC/"probes/AssembleFragmentReconstructionNov23.cpp",
            *sorted(Path("/tmp/vuc-assemble-fragment-field-lifetimes-20261123").glob("*.cpp")),
            *sorted(Path("/tmp/vuc-assemble-fragment-dispatch-20261123").glob("*.cpp"))]),
        ("call-info",CALL,[*sorted((VUC/"probes").glob("TranslateCallInfo*Nov23.cpp")),
            *[p for d in ("init","inline","mask","mask2","result-owner")
               for p in sorted(Path("/tmp/vuc-translate-call-info-"+d+"-20261123").glob("*.cpp"))]])]:
        seen=set()
        for src in paths:
            h=hashlib.sha256(src.read_bytes()).digest()
            if h in seen:continue
            seen.add(h)
            yield target,cfg,src,["-O2","-frename-registers"]
def run(item,compiler,out):
    i,(target,cfg,src,flags)=item
    obj=out/(str(i)+".o");r=dict(target=target,source=str(src),flags=flags,object=str(obj))
    cp=subprocess.run([compiler,*flags,"-I",str(VUC/"src"),"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if cp.returncode:return dict(r,error=cp.stderr[-400:])
    nm=subprocess.check_output(["nm","-S","--defined-only",str(obj)],text=True)
    hit=re.search(r"^\w+ (\w+) \w "+re.escape(cfg["function"])+r"$",nm,re.M)
    if not hit:return dict(r,error="symbol not emitted")
    r["size"]=int(hit[1],16)
    if r["size"]!=cfg["size"]:return r
    try:
        c=dict(cfg,source=str(src),flags=flags)
        if target=="fragment":c=map_readonly(obj,c,LITS)
        p=out/(str(i)+".json");p.write_text(json.dumps(c,indent=2)+"\n")
        s=m.run(obj,p);r.update(matched=s["exact_bytes"],relocations=s["relocations"],literals=s["verified_literal_bytes"],diffs=s["different_offsets"],manifest=str(p))
    except (ValueError,KeyError) as e:r["error"]=str(e)
    return r
def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("--compiler",required=True);p.add_argument("--out",type=Path,required=True);a=p.parse_args()
    a.out.mkdir(parents=True,exist_ok=True);rows=[]
    with ThreadPoolExecutor(max_workers=2) as pool:
        for row in pool.map(lambda x:run(x,a.compiler,a.out),enumerate(cases())):
            print({k:v for k,v in row.items() if k!="diffs"},flush=True);rows.append(row)
            (a.out/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
if __name__=="__main__":main()
