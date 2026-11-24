#!/usr/bin/env python3
"""Reproduce the decisive explicit-NUL whitespace-switch control."""
import argparse,json,subprocess,sys
from pathlib import Path
VUC=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(VUC/"scripts"))
import match_probe as m

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("--compiler",required=True)
    p.add_argument("--out",type=Path,required=True)
    a=p.parse_args()
    a.out.mkdir(parents=True,exist_ok=True)
    cfg=json.loads((VUC/"config/get_next_word_gas_configured_exact_nov24.json").read_text())
    base=(VUC/"probes/GetNextWordGasGlobalNov24.cpp").read_text()
    start=base.index("        if (c <= 10)")
    end=base.index("        ++currentPosition;",start)
    forms=[
        ("nested-if",base),
        ("switch",base[:start]+"        switch(c) {case 9: case 10: case ' ': break; default: goto start;}\n"+base[end:]),
        ("explicit-nul",base[:start]+"        switch(c) {case 9: case 10: case ' ': break; case 0: goto start; default: goto start;}\n"+base[end:]),
    ]
    results=[]
    for name,code in forms:
        src=a.out/(name+".cpp")
        obj=a.out/(name+".o")
        src.write_text(code)
        subprocess.run([a.compiler,*cfg["flags"],"-c",str(src),"-o",str(obj)],check=True)
        manifest=a.out/(name+".json")
        manifest.write_text(json.dumps(dict(cfg,source=str(src)),indent=2)+"\n")
        try:
            result=m.run(obj,manifest)
            row=dict(case=name,matched=result["exact_bytes"],length=result["length"],diffs=result["different_offsets"])
        except ValueError as exc:
            row=dict(case=name,rejected=str(exc))
        results.append(row)
        print(row,flush=True)
    (a.out/"results.json").write_text(json.dumps(results,indent=2)+"\n")
    if results[-1].get("matched")!=135:
        raise SystemExit("explicit NUL variant did not reproduce exact body")

if __name__=="__main__":main()
