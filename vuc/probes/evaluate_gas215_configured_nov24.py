#!/usr/bin/env python3
"""Check a separately configured historical GCC, without changing the accepted oracle.

All scores require exact original extent, original relocation targets, and complete
literal/jump-table authentication. A different compiler is not silently substituted
into the selected/exact suite.
"""
from pathlib import Path
import argparse,itertools,json,re,struct,subprocess,sys
from concurrent.futures import ThreadPoolExecutor
VUC=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(VUC/"scripts"))
import match_probe as m
from evaluate_print_stmt_scope_nov24 import addresses as stmt_literals,source as stmt_source
from evaluate_translate_decl_scope_nov24 import source as decl_source
OUT=Path("/tmp/vuc-gas215-configured-controls-nov24");OUT.mkdir(exist_ok=True)
original,target=m.decomp.load()
ro=next(s for s in target["sections"] if s["name"]==".rodata")
def original_string(addr):
    p=ro["offset"]+addr-ro["address"]
    return original[p:].split(b"\0",1)[0]+b"\0"
def manifest(name):
    return json.loads((VUC/"config"/name).read_text())
def literal_addresses(config):
    return {original_string(int(r["address"],0)):int(r["address"],0)
            for ranges in config.get("relocation_literals",{}).values() for r in ranges
            if original_string(int(r["address"],0))!=b"\0"}
def map_readonly(obj,config,addresses,table=None,padding=False):
    raw=obj.read_bytes()
    sections,_=m.elf_sections(raw)
    config=dict(config,relocations=dict(config["relocations"]),relocation_literals={},
                relocation_jump_tables={})
    config["relocations"]={k:v for k,v in config["relocations"].items() if not k.startswith(".rodata")}
    tables=0
    for name,(_,header) in sections.items():
        if not name.startswith(".rodata"):continue
        data=m.section_bytes(raw,header)
        if not data:continue
        relsec=sections.get(".rel"+name)
        if relsec:
            if table is None:raise ValueError("unexpected relocated read-only section")
            addr,n=table
            rel=m.section_bytes(raw,relsec[1])
            if len(rel)!=n*8:raise ValueError("unexpected table relocation count")
            off=struct.unpack_from("<I",rel)[0]
            end=off+n*4
            if end>len(data):raise ValueError("table outside section")
            tables+=1
            config["relocation_jump_tables"][name]=dict(address=hex(addr),entries=n)
            if off==0 and end==len(data):
                config["relocations"][name]=hex(addr)
                continue
            config["relocation_jump_tables"][name]["offset"]=off
            spans=[(0,off),(end,len(data))]
        else:
            spans=[(0,len(data))]
        ranges=[]
        for start,end in spans:
            pos=start
            while pos<end:
                lit=data[pos:end].split(b"\0",1)[0]+b"\0"
                if lit==b"\0":
                    pad=end-pos
                    if not padding or pad>3 or data[pos:end]!=b"\0"*pad:
                        raise ValueError("unowned literal padding")
                    ranges.append(dict(offset=pos,size=pad,address=hex(0x8072fb0-pad)))
                    pos=end
                    continue
                if lit not in addresses:raise ValueError("unknown literal "+repr(lit))
                ranges.append(dict(offset=pos,size=len(lit),address=hex(addresses[lit])))
                pos+=len(lit)
        if ranges:config["relocation_literals"][name]=ranges
    if tables!=int(table is not None):raise ValueError("missing original switch table")
    return config
def cases():
    stmt=manifest("print_ast_stmt_research_nov24.json")
    for owner,exitcase in itertools.product([0,1,3],[-1,0,8]):
        for flags in [["-O2","-frename-registers","-finline-functions"],["-O2","-frename-registers","-finline-functions","-fno-merge-constants"]]:
            yield f"stmt-o{owner}-e{exitcase}-"+"-".join(flags),stmt_source(owner,exitcase,0),stmt,stmt_literals,(0x8072fb0,10),True,flags
    decl=manifest("translate_ast_decl_research_nov24.json")
    for guard,ret in itertools.product([0,1,2],[0,1,2]):
        for extra in [[],["-fno-merge-constants"]]:
            flags=["-O2","-frename-registers",*extra]
            yield f"decl-g{guard}-r{ret}-"+"-".join(extra),decl_source(guard,ret,0,0),decl,{b"\\\0":0x8075f7d},(0x8075fd8,5),True,flags
    for stem,table in [("expr",(0x8072fd8,6)),("decl",(0x8072ff0,5)),("lval",None)]:
        cfg=manifest("print_ast_"+stem+"_partial_nov24.json")
        source=(VUC.parent/cfg["source"]).read_text()
        for extra in [[],["-fno-merge-constants"]]:
            yield "prior-printer-"+stem+"-"+"-".join(extra),source,cfg,literal_addresses(cfg),table,True,cfg["flags"]+extra
    cfg=manifest("bind_ast_fun_call_partial_oct15r.json")
    cfg["verified_reference_objects"]={".bss":{"matchStack":"0x0808abe4","enclosingFunID":"0x0808ac00","error":"0x0808bccc"},".data":{"currFileName":"0x08077b80"}}
    source=(VUC.parent/cfg["source"]).read_text()
    for extra in [[],["-fno-merge-constants"]]:
        yield "bind-call-"+"-".join(extra),source,cfg,literal_addresses(cfg),None,False,cfg["flags"]+extra
def run(case,compiler):
    key,source,config,addresses,table,padding,flags=case
    src=OUT/(key+".cpp");src.write_text(source)
    obj=OUT/(key+".o")
    p=subprocess.run([compiler,*flags,"-I",str(VUC/"probes"),"-c",str(src),"-o",str(obj)],capture_output=True,text=True)
    if p.returncode:return dict(key=key,error=p.stderr[-400:])
    nm=subprocess.check_output(["nm","-S",str(obj)],text=True)
    size=int(re.search(r"^\w+ (\w+) T "+config["function"]+"$",nm,re.M)[1],16)
    row=dict(key=key,size=size,flags=flags)
    if size==config["size"]:
        try:
            c=map_readonly(obj,config,addresses,table,padding)
            c["flags"]=flags
            path=OUT/(key+".json");path.write_text(json.dumps(c,indent=2)+"\n")
            score=m.run(obj,path)
            row.update(matched=score["exact_bytes"],relocations=score["relocations"],
                       literals=score["verified_literal_bytes"],table=score["verified_jump_table_bytes"])
        except ValueError as e:row["error"]=str(e)
    return row
if __name__=="__main__":
    p=argparse.ArgumentParser();p.add_argument("--compiler",required=True);args=p.parse_args()
    rows=[]
    with ThreadPoolExecutor(max_workers=2) as pool:
        for row in pool.map(lambda case:run(case,args.compiler),cases()):
            print(row,flush=True);rows.append(row)
    (OUT/"results.json").write_text(json.dumps(rows,indent=2))
