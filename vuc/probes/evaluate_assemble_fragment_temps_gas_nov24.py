#!/usr/bin/env python3
"""Recover remaining fragment register choices from actual string lifetimes."""
import argparse,itertools,json,re,subprocess,sys
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
VUC=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(VUC/"scripts"))
import match_probe as m
from evaluate_gas215_configured_nov24 import map_readonly,literal_addresses
cfg=json.loads((VUC/"config/assemble_fragment_gas_configured_partial_nov24.json").read_text())
base=(VUC/"probes/AssembleFragmentGasNov24.cpp").read_text()
def source(include,assign,temps):
    code=base
    needle='instructions.Add(".include \\"%s.i\\"", fragment->name.c_str());'
    assert needle in code
    if include==1:code=code.replace(needle,'const MLGameString &name=fragment->name;\n        '+needle.replace("fragment->name","name"))
    elif include==2:code=code.replace(needle,'const char *name=fragment->name.c_str();\n        '+needle.replace("fragment->name.c_str()","name"))
    old='''        instructions.Add("%s .assign %s",
                         assignment->name.c_str(),
                         assignment->value.c_str());'''
    assert old in code
    forms=[
      old,
      '''        const MLGameString &name=assignment->name;
        const MLGameString &value=assignment->value;
        instructions.Add("%s .assign %s",name.c_str(),value.c_str());''',
      '''        const MLGameString &value=assignment->value;
        const MLGameString &name=assignment->name;
        instructions.Add("%s .assign %s",name.c_str(),value.c_str());''',
      '''        const char *value=assignment->value.c_str();
        const char *name=assignment->name.c_str();
        instructions.Add("%s .assign %s",name,value);''',
      '''        const MLGameString &name=assignment->name;
        const char *value=assignment->value.c_str();
        instructions.Add("%s .assign %s",name.c_str(),value);''']
    code=code.replace(old,forms[assign])
    old='''        MLTempString space(" ");
        MLTempString prefix(".macro ");
        MLTempString name("%s%s", prefix.text, macroName.c_str());
        MLTempString line = name + space;'''
    assert old in code
    variants=[
        old,
        '        MLTempString line = MLTempString("%s%s", MLTempString(".macro ").text, macroName.c_str()) + MLTempString(" ");',
        '''        MLTempString space(" ");
        MLTempString line = MLTempString("%s%s", MLTempString(".macro ").text, macroName.c_str()) + space;''',
        '''        MLTempString space(" ");
        MLTempString prefix(".macro ");
        MLTempString line = MLTempString("%s%s", prefix.text, macroName.c_str()) + space;''',
        '''        MLTempString space(" ");
        MLTempString prefix(".macro ");
        const char *macroText=macroName.c_str();
        MLTempString name("%s%s", prefix.text, macroText);
        MLTempString line = name + space;''']
    return code.replace(old,variants[temps])
def run(item,compiler,out):
    i,a,t=item;key=f"i{i}-a{a}-t{t}"
    src=out/(key+".cpp");src.write_text(source(*item));obj=out/(key+".o")
    flags=cfg["flags"]
    cp=subprocess.run([compiler,*flags,"-I",str(VUC/"probes"),"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    row=dict(key=key,flags=flags)
    if cp.returncode:return dict(row,error=cp.stderr[-400:])
    nm=subprocess.check_output(["nm","-S","--defined-only",str(obj)],text=True)
    hit=re.search(r"^\w+ (\w+) \w "+re.escape(cfg["function"])+r"$",nm,re.M)
    if not hit:return dict(row,error="symbol not emitted")
    row["size"]=int(hit[1],16)
    if row["size"]==cfg["size"]:
        try:
            c=map_readonly(obj,dict(cfg,source=str(src)),literal_addresses(cfg))
            p=out/(key+".json");p.write_text(json.dumps(c,indent=2)+"\n")
            s=m.run(obj,p);row.update(matched=s["exact_bytes"],relocations=s["relocations"],literals=s["verified_literal_bytes"],diffs=s["different_offsets"])
        except ValueError as e:row["error"]=str(e)
    return row
def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("--compiler",required=True);p.add_argument("--out",type=Path,required=True);a=p.parse_args()
    a.out.mkdir(parents=True,exist_ok=True);rows=[]
    cases=list(itertools.product(range(3),range(5),range(5)))
    with ThreadPoolExecutor(max_workers=2) as pool:
        for row in pool.map(lambda x:run(x,a.compiler,a.out),cases):
            print({k:v for k,v in row.items() if k!="diffs"},flush=True);rows.append(row)
            (a.out/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
if __name__=="__main__":main()
