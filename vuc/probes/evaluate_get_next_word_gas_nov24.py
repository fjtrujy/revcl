#!/usr/bin/env python3
"""Signed-char whitespace and delimiter decision trees with configured GAS."""
import argparse,itertools,json,re,subprocess,sys
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
VUC=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(VUC/"scripts"))
import match_probe as m
cfg=json.loads((VUC/"config/get_next_word_partial_oct15e_probe.json").read_text())
cfg["verified_reference_objects"]={".bss":{"currentPosition":"0x0808bc68","wordPosition":"0x0808bc70"},".data":{"word":"0x08077440"}}
header="""extern int currentPosition;
extern int wordPosition;
extern char word[1024];
const char *GetNextWord(const char *input) {
    int position=currentPosition;
"""
def source(lead,tail,update,ctype,ownership=0):
    c="char" if ctype==0 else "signed char"
    leads=[
        "if(c>10) { if(c!=' ') goto start; } else if(c<9) goto start;",
        "if(c<=10) { if(c<9) goto start; } else if(c!=' ') goto start;",
        "switch(c) { case '\\t': case '\\n': case ' ': break; default: goto start; }",
        "if(c!='\\t' && c!='\\n' && c!=' ') goto start;"
    ]
    tails=[
        "switch(c) { case 0: case 9: case 32: case 44: case 46: case 91: goto done; default: break; }",
        "if(c==44)goto done; if(c>44) {if(c==46||c==91)goto done;} else if(c==9)goto done; else if(c>9){if(c==32)goto done;}else if(c==0)goto done;",
        "if(c==44)goto done; if(c<=44) {if(c==9)goto done; if(c>9){if(c==32)goto done;}else if(c==0)goto done;}else {if(c==46)goto done; if(c==91)goto done;}",
    ]
    updates=["*dest=c; ++position; ++input; currentPosition=position; ++dest;",
             "*dest++=c; ++position; ++input; currentPosition=position;",
             "*dest++=*input++; currentPosition=++position;"]
    code=header+f"""    for (;;) {{
        {c} c=*input;
        {leads[lead]}
        ++position; ++input; currentPosition=position;
    }}
start:
    wordPosition=position;
    char *dest=word;
    for (;;) {{
        {c} c=*input;
        {tails[tail]}
        {updates[update]}
    }}
done:
    *dest=0;
    return input;
}}
"""
    if ownership==1:
        code=code.replace("    int position=currentPosition;\n", "").replace("++position; ++input; currentPosition=position;", "++currentPosition; ++input;").replace("wordPosition=position;", "wordPosition=currentPosition;").replace("currentPosition=++position;", "++currentPosition;")
    elif ownership==2:
        code=code.replace("    int position=currentPosition;\n", "    int &position=currentPosition;\n").replace("currentPosition=position;", "").replace("currentPosition=++position;", "++position;")
    return code
def run(item,compiler,out):
    key="-".join(map(str,item));src=out/(key+".cpp");src.write_text(source(*item));obj=out/(key+".o")
    flags=["-O2","-frename-registers"]
    cp=subprocess.run([compiler,*flags,"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    r=dict(key=key,flags=flags)
    if cp.returncode:return dict(r,error=cp.stderr[-400:])
    nm=subprocess.check_output(["nm","-S","--defined-only",str(obj)],text=True)
    hit=re.search(r"^\w+ (\w+) \w "+re.escape(cfg["function"])+r"$",nm,re.M)
    if not hit:return dict(r,error="symbol not emitted")
    r["size"]=int(hit[1],16)
    if r["size"]==cfg["size"]:
        try:
            p=out/(key+".json");p.write_text(json.dumps(dict(cfg,source=str(src),flags=flags),indent=2)+"\n")
            s=m.run(obj,p);r.update(matched=s["exact_bytes"],relocations=s["relocations"],literals=s["verified_literal_bytes"],diffs=s["different_offsets"])
        except ValueError as e:r["error"]=str(e)
    return r
def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("--compiler",required=True);p.add_argument("--out",type=Path,required=True);a=p.parse_args()
    a.out.mkdir(parents=True,exist_ok=True);rows=[]
    with ThreadPoolExecutor(max_workers=2) as pool:
        for row in pool.map(lambda x:run(x,a.compiler,a.out),itertools.product(range(4),range(3),range(3),[0],range(3))):
            print({k:v for k,v in row.items() if k!="diffs"},flush=True);rows.append(row)
            (a.out/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
if __name__=="__main__":main()
