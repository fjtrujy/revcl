#!/usr/bin/env python3
"""Reconstruct whitespace dispatch using independent switch case arms."""
import argparse,itertools,json,re,subprocess,sys
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
VUC=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(VUC/"scripts"))
import match_probe as m
cfg=json.loads((VUC/"config/get_next_word_gas_configured_partial_nov24.json").read_text())
base=(VUC.parent/cfg["source"]).read_text()
old="""        if (c <= 10) {
            if (c < 9)
                goto start;
        } else if (c != ' ') {
            goto start;
        }
        ++currentPosition;
        ++input;"""
def source(order,form,range_,loop):
    labels=["case 9:","case 10:","case ' ':"]
    if range_:labels=["case 9 ... 10:","case ' ':"]
    arms=[labels[i] for i in list(itertools.permutations(range(len(labels))))[order]]
    statements=["++currentPosition; ++input; break;","++input; ++currentPosition; break;","++currentPosition; ++input; continue;","++input; ++currentPosition; continue;"]
    if form==0:body=" ".join(a+" "+statements[0] for a in arms)
    elif form==1:body=" ".join(a+" "+statements[1 if i%2 else 0] for i,a in enumerate(arms))
    elif form==2:body=" ".join(a+" "+statements[2] for a in arms)
    elif form==3:body=" ".join(a+" "+statements[3 if i%2 else 2] for i,a in enumerate(arms))
    elif form==4:body=" ".join(a+" goto skip;" for a in arms)
    elif form==5:body=" ".join(a+" break;" for a in arms)
    else:body=" ".join(a+" "+("++currentPosition; ++input; continue;" if i==0 else "break;") for i,a in enumerate(arms))
    body="switch(c) { "+body+" default: goto start; }"
    if form in (4,5,6):body+=(" skip:" if form==4 else "")+" ++currentPosition; ++input;"
    s=base.replace(old,"        "+body)
    if loop==1:s=s.replace("    for (;;) {\n        char c = *input;","    while (true) {\n        char c = *input;",1)
    return s
def run(item,compiler,out):
    key="-".join(map(str,item));src=out/(key+".cpp");src.write_text(source(*item));obj=out/(key+".o")
    flags=cfg["flags"];r=dict(key=key,flags=flags)
    cp=subprocess.run([compiler,*flags,"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if cp.returncode:return dict(r,error=cp.stderr[-300:])
    nm=subprocess.check_output(["nm","-S","--defined-only",str(obj)],text=True)
    hit=re.search(r"^\w+ (\w+) \w "+re.escape(cfg["function"])+r"$",nm,re.M)
    if not hit:return dict(r,error="missing symbol")
    r["size"]=int(hit[1],16)
    if r["size"]==cfg["size"]:
        try:
            p=out/(key+".json");p.write_text(json.dumps(dict(cfg,source=str(src)),indent=2)+"\n")
            s=m.run(obj,p);r.update(matched=s["exact_bytes"],relocations=s["relocations"],diffs=s["different_offsets"])
        except ValueError as e:r["error"]=str(e)
    return r
def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("--compiler",required=True);p.add_argument("--out",type=Path,required=True);a=p.parse_args()
    a.out.mkdir(parents=True,exist_ok=True);rows=[]
    cases=[(order,form,range_,0) for range_ in (0,1) for order in range(2 if range_ else 6) for form in range(7)]
    with ThreadPoolExecutor(max_workers=2) as pool:
        for row in pool.map(lambda x:run(x,a.compiler,a.out),cases):
            print(row,flush=True);rows.append(row)
            (a.out/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
if __name__=="__main__":main()
