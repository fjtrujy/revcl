#!/usr/bin/env python3
"""Check RTTI-confirmed fragment subclasses and real field ownership."""
import argparse,itertools,json,re,subprocess,sys
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
VUC=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(VUC/"scripts"))
import match_probe as m
from evaluate_gas215_configured_nov24 import map_readonly,literal_addresses
cfg=json.loads((VUC/"config/assemble_fragment_gas_configured_partial_nov24.json").read_text())
base=(VUC/"probes/AssembleFragmentGasTempsNov24.cpp").read_text()
def source(owner,guard,scope,access):
    code=base.replace("AssignmentFragment_Data","FragConstant_Data").replace("MacroFragment_Data","FragFunction_Data")
    code=code.replace("virtual ~Fragment_Data();","virtual void zzzzMakeRTTIWork();")
    if owner:
        code=code.replace("    int kind;\n    MLGameString name;\n};","    int kind;\n};\nstruct FragImport_Data : Fragment_Data { MLGameString name; };",1)
        code=code.replace("struct FragConstant_Data : Fragment_Data {\n    MLGameString value;","struct FragConstant_Data : Fragment_Data {\n    MLGameString name;\n    MLGameString value;")
        code=code.replace("struct FragFunction_Data : Fragment_Data {\n    ASTNodeList","struct FragFunction_Data : Fragment_Data {\n    MLGameString name;\n    ASTNodeList")
        code=code.replace("fragment->name.c_str()","static_cast<IR::FragImport_Data *>(fragment)->name.c_str()")
    if access and owner:
        code=code.replace('instructions.Add(".include \\"%s.i\\"", static_cast<IR::FragImport_Data *>(fragment)->name.c_str());',
        'IR::FragImport_Data *import=static_cast<IR::FragImport_Data *>(fragment);\n        const MLGameString &name=import->name;\n        instructions.Add(".include \\"%s.i\\"", name.c_str());')
    if scope:
        code=code.replace(" {\n    {\n"," {\n").replace("    }\n    }\n    if","    }\n    if")
    if guard==1:
        code=code.replace("    if (fragment->kind == 1)","    else if (fragment->kind == 1)").replace("    if (fragment->kind == 0)","    else if (fragment->kind == 0)")
    elif guard==2:
        code=code.replace("    if (fragment->kind == 2)","    int kind=fragment->kind;\n    if (kind == 2)").replace("fragment->kind == 1","kind == 1").replace("fragment->kind == 0","kind == 0")
    elif guard==3:
        code=code.replace("    if (fragment->kind == 2)","    const int kind=fragment->kind;\n    if (kind == 2)").replace("fragment->kind == 1","kind == 1").replace("fragment->kind == 0","kind == 0")
    return code
def run(item,compiler,out):
    key="-".join(map(str,item));src=out/(key+".cpp");src.write_text(source(*item));obj=out/(key+".o")
    flags=cfg["flags"]
    cp=subprocess.run([compiler,*flags,"-I",str(VUC/"probes"),"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    r=dict(key=key,flags=flags)
    if cp.returncode:return dict(r,error=cp.stderr[-400:])
    nm=subprocess.check_output(["nm","-S","--defined-only",str(obj)],text=True)
    hit=re.search(r"^\w+ (\w+) \w "+re.escape(cfg["function"])+r"$",nm,re.M)
    if not hit:return dict(r,error="symbol not emitted")
    r["size"]=int(hit[1],16)
    if r["size"]==cfg["size"]:
        try:
            c=map_readonly(obj,dict(cfg,source=str(src)),literal_addresses(cfg))
            p=out/(key+".json");p.write_text(json.dumps(c,indent=2)+"\n")
            s=m.run(obj,p);r.update(matched=s["exact_bytes"],relocations=s["relocations"],literals=s["verified_literal_bytes"],diffs=s["different_offsets"])
        except ValueError as e:r["error"]=str(e)
    return r
def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("--compiler",required=True);p.add_argument("--out",type=Path,required=True);a=p.parse_args()
    a.out.mkdir(parents=True,exist_ok=True);rows=[]
    cases=list(itertools.product(range(2),range(4),range(2),range(2)))
    with ThreadPoolExecutor(max_workers=2) as pool:
        for row in pool.map(lambda x:run(x,a.compiler,a.out),cases):
            print({k:v for k,v in row.items() if k!="diffs"},flush=True);rows.append(row)
            (a.out/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
if __name__=="__main__":main()
