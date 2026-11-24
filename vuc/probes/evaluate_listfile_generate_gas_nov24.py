#!/usr/bin/env python3
"""Reconstruct original ListFile::Generate success/failure and EOF loop."""
import argparse,itertools,json,re,subprocess,sys
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
VUC=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(VUC/"scripts"))
import match_probe as m
base=(VUC/"src/ListFileUnit.cpp").read_text()
cfg=json.loads((VUC/"config/try_open_file_partial_oct15t.json").read_text())
cfg.update(function="_ZN8ListFile8GenerateEPKc",address="0x0805a610",size=1206)
cfg["relocations"].update({
 "memset":"0x0804996c","_ZNSi7getlineEPcic":"0x0804963c",
 "_ZNSsC1EPKcRKSaIcE":"0x080496cc","_ZNSsC1ERKSs":"0x080498bc",
 "_ZNSs4_Rep10_M_destroyERKSaIcE":"0x0804991c",
 "_ZNSt6vectorISsSaISsEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPSsS1_EERKSs":"0x0805b040"})
def source(guard,buffer,loop,append,owner):
    code=base.replace("void Generate(const char *filename);","bool Generate(const char *filename);")
    start=code.index("void ListFile::Generate(");end=code.index("bool ListFile::PrintLine",start)
    test=["if (input.fail()) return false;","if (!input) return false;","if (input.bad() || input.fail()) return false;"][guard]
    read=["char line[256] = \"\";","char line[256] = {0};","char line[256] = {'\\0'};"][buffer]
    push=["lines_.push_back(line);","lines_.push_back(std::string(line));","std::string text(line);\n        lines_.push_back(text);"][append]
    body=f"bool ListFile::Generate(const char *filename)\n{{\n    std::ifstream input(filename);\n    {test}\n"
    body+=("    while (!input.eof()) {\n" if loop==0 else "    if (!input.eof()) do {\n")
    body+=f"        {read}\n        input.getline(line, sizeof(line), '\\n');\n        {push}\n"
    body+=("    }\n" if loop==0 else "    } while (!input.eof());\n")
    body+="    return true;\n}\n\n"
    return code[:start]+body+(code[end:] if owner else "")
def run(item,compiler,out):
    g,b,l,a,o=item;key=f"g{g}-b{b}-l{l}-a{a}-o{o}"
    src=out/(key+".cpp");src.write_text(source(*item));obj=out/(key+".o")
    flags=["-O2","-frename-registers"]
    cp=subprocess.run([compiler,*flags,"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    row=dict(key=key,flags=flags)
    if cp.returncode:return dict(row,error=cp.stderr[-400:])
    nm=subprocess.check_output(["nm","-S","--defined-only",str(obj)],text=True)
    hit=re.search(r"^\w+ (\w+) \w "+re.escape(cfg["function"])+r"$",nm,re.M)
    if not hit:return dict(row,error="symbol not emitted")
    row["size"]=int(hit[1],16)
    if row["size"]==cfg["size"]:
        try:
            # The original initializes a real 256-byte array from its
            # zero-filled constant at 0x08072cd0, not anonymous padding.
            raw=obj.read_bytes(); sections,_=m.elf_sections(raw)
            c=dict(cfg,source=str(src),flags=flags,relocation_literals={
                ".rodata":[dict(offset=0,size=256,address="0x08072cd0")]})
            if ".rodata.str1.1" in sections:
                data=m.section_bytes(raw,sections[".rodata.str1.1"][1])
                if data!=b"; \0":raise ValueError("unexpected neighboring literal")
                c["relocation_literals"][".rodata.str1.1"]=[
                    dict(offset=0,size=3,address="0x08072dd0")]
            p=out/(key+".json");p.write_text(json.dumps(c,indent=2)+"\n")
            s=m.run(obj,p);row.update(matched=s["exact_bytes"],relocations=s["relocations"],literals=s["verified_literal_bytes"],diffs=s["different_offsets"])
        except (ValueError,KeyError) as e:row["error"]=str(e)
    return row
def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("--compiler",required=True);p.add_argument("--out",type=Path,required=True);a=p.parse_args()
    a.out.mkdir(parents=True,exist_ok=True);rows=[]
    cases=list(itertools.product([0,1],[0,1],range(2),range(3),range(2)))
    with ThreadPoolExecutor(max_workers=2) as pool:
        for row in pool.map(lambda x:run(x,a.compiler,a.out),cases):
            print({k:v for k,v in row.items() if k!="diffs"},flush=True);rows.append(row)
            (a.out/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
if __name__=="__main__":main()
