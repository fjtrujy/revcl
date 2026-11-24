#!/usr/bin/env python3
"""Recover TranslateConst's shared boolean constructor with configured GAS."""
import argparse, itertools, json, re, subprocess, sys
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
VUC=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(VUC/"scripts"))
import match_probe as m
from evaluate_gas215_configured_nov24 import original_string
base=(VUC/"probes/translate_const_glibc_oct14.cpp").read_text()
cfg=json.loads((VUC/"config/translate_const_oct14_probe.json").read_text())
cfg["verified_reference_objects"]={".rodata":{"_ZTVN2IR13ConstLit_DataE":"0x080725f0"}}
addresses={original_string(a):a for a in (0x08072286,0x08075f75,0x08075f78,0x0807335e,0x08072816)}
def source(b,f,t):
    start=base.index("    case 2: {")
    end=base.index("    default:",start)
    truth=['MLGameString truth("true",false);\n        ','','const MLGameString truth("true",false);\n        '][t]
    cond='value == '+('MLGameString("true",false)' if t==1 else 'truth')
    booleans=[
        'text = MLGameString('+cond+' ? "1" : "0",false);',
        'const char *digit = '+cond+' ? "1" : "0";\n        text = MLGameString(digit,false);',
        'const char *digit;\n        if ('+cond+') digit="1"; else digit="0";\n        text=MLGameString(digit,false);',
        'const char *digit = '+cond+' ? "1" : "0";\n        MLGameString result(digit,false);\n        text=result;',
        'if ('+cond+') text=MLGameString("1",false); else text=MLGameString("0",false);',
    ]
    floats=[
        'float scalar = (float)__strtod_internal(value.c_str(),0,0);\n        MLTempString formatted("%e",(double)scalar);\n        text=MLGameString(formatted);',
        'float scalar = (float)__strtod_internal(value.c_str(),0,0);\n        text=MLGameString(MLTempString("%e",(double)scalar));',
        'text=MLGameString(MLTempString("%e",(float)__strtod_internal(value.c_str(),0,0)));',
        'float scalar = (float)__strtod_internal(value.c_str(),0,0);\n        MLGameString result(MLTempString("%e",(double)scalar));\n        text=result;',
    ]
    return base[:start]+'    case 2: {\n        '+truth+booleans[b]+'\n        break;\n    }\n    case 3: {\n        '+floats[f]+'\n        break;\n    }\n'+base[end:]
def literals(obj,c):
    raw=obj.read_bytes();sections,_=m.elf_sections(raw)
    c=dict(c,relocation_literals={})
    for name,(_,h) in sections.items():
        if not name.startswith(".rodata"):continue
        data=m.section_bytes(raw,h);pos=0;ranges=[]
        while pos<len(data):
            lit=data[pos:].split(b"\0",1)[0]+b"\0"
            if lit not in addresses:raise ValueError("unexpected literal "+repr(lit))
            ranges.append(dict(offset=pos,size=len(lit),address=hex(addresses[lit])))
            pos+=len(lit)
        if ranges:c["relocation_literals"][name]=ranges
    return c
def run(item,compiler,out):
    b,f,t,align,merge=item
    key=f"b{b}-f{f}-t{t}-a{align}-m{merge}"
    src=out/(key+".cpp");src.write_text(source(b,f,t));obj=out/(key+".o")
    flags=["-O2","-frename-registers",*([f"-falign-jumps={align}"] if align else []),*(["-fno-merge-constants"] if merge else [])]
    cp=subprocess.run([compiler,*flags,"-I",str(VUC/"probes"),"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    r=dict(key=key,flags=flags)
    if cp.returncode:return dict(r,error=cp.stderr[-400:])
    nm=subprocess.check_output(["nm","-S","--defined-only",str(obj)],text=True)
    hit=re.search(r"^\w+ (\w+) \w "+re.escape(cfg["function"])+r"$",nm,re.M)
    if not hit:return dict(r,error="function not emitted")
    r["size"]=int(hit[1],16)
    if r["size"]==cfg["size"]:
        try:
            c=literals(obj,dict(cfg,source=str(src),flags=flags))
            p=out/(key+".json");p.write_text(json.dumps(c,indent=2)+"\n")
            s=m.run(obj,p);r.update(matched=s["exact_bytes"],relocations=s["relocations"],literals=s["verified_literal_bytes"],diffs=s["different_offsets"])
        except (ValueError,KeyError,OSError) as e:r["error"]=str(e)
    return r
def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("--compiler",required=True);p.add_argument("--out",type=Path,required=True);a=p.parse_args()
    a.out.mkdir(parents=True,exist_ok=True)
    cases=list(itertools.product(range(5),range(4),range(3),[0],[0,1]))
    rows=[]
    with ThreadPoolExecutor(max_workers=2) as pool:
        for row in pool.map(lambda i:run(i,a.compiler,a.out),cases):
            print(row,flush=True);rows.append(row)
            (a.out/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
if __name__=="__main__":main()
