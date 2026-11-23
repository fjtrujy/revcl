#!/usr/bin/env python3
"""Strict byte-exact VUC 14-way IR operator dispatch verification.

This checks every instruction byte, every relocation, original ELF vtable
symbol provenance, and the entire relocated 14-entry GCC jump table.
No original/candidate bytes are rewritten; the authentic ELF and the
compiler-emitted objects are only read.
"""
from pathlib import Path
import importlib.util
import json
import struct
import subprocess

VUC = Path(__file__).resolve().parents[1]
OUT = Path("/tmp/vuc-translate-operator-switch-20261123")
OUT.mkdir(parents=True, exist_ok=True)
SOURCE = VUC / "src/TranslateOperatorDispatch.cpp"
spec = importlib.util.spec_from_file_location("match", VUC/"scripts/match_probe.py")
m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
ORIGINAL_ADDR = 0x0806e310
ORIGINAL_SIZE = 663
TABLE_ADDR = 0x08076000
SYMBOL = "_Z9TranslateN10ASTBinExpr8OperatorE4Typejj"
TYPES = ["Add","Sub","Mul","Div","Eq","NEq","Gt","Lt","Gte",
         "Lte","And","Or","BitwiseAnd","BitwiseOr"]
FUNC_TARGETS = {
    "_Z9TranslateRK4Typeji": "0x0806a9b0",
    "_Znwj": "0x080499ec",
    ".rodata": hex(TABLE_ADDR),
}
target_raw, original = m.decomp.load()
orig_funcs = [f for f in original["functions"] if
              f["address"] == ORIGINAL_ADDR and f["name"] == SYMBOL and
              f["size"] == ORIGINAL_SIZE]
assert len(orig_funcs)==1
target_by_name = {v["name"]:v for v in original["symbols"]}
objects = {}
for name in TYPES:
    symbol = "_ZTVN2IR"+str(len(name+"_Data"))+name+"_DataE"
    assert symbol in target_by_name, symbol
    data = target_by_name[symbol]
    assert data["size"]==12 and data["section"]==".rodata", data
    objects[symbol] = hex(data["address"])
m.verify_original_objects(target_raw, original, {".rodata": objects})
sec = next(s for s in original["sections"] if s["name"] == ".rodata")
table_off = sec["offset"] + TABLE_ADDR - sec["address"]
assert TABLE_ADDR >= sec["address"]
orig_table = struct.unpack_from("<14I",target_raw,table_off)
assert orig_table==tuple(ORIGINAL_ADDR+i for i in (
    0x20,0x5a,0x8a,0xba,0xed,0x120,0x153,0x186,0x1b9,
    0x1ec,0x21f,0x23d,0x25b,0x279)), "unexpected original branch destinations"
relocs = dict(FUNC_TARGETS, **objects)
text_section = next(s for s in original["sections"] if s["name"]==".text")
original_bytes = target_raw[text_section["offset"]+ORIGINAL_ADDR-text_section["address"]:
                            text_section["offset"]+ORIGINAL_ADDR-text_section["address"]+ORIGINAL_SIZE]
assert len(original_bytes)==ORIGINAL_SIZE

def authenticated_table(obj_raw):
    sections, headers = m.elf_sections(obj_raw)
    assert ".rodata" in sections and ".rel.rodata" in sections
    index, data_section = sections[".rodata"]
    data = m.section_bytes(obj_raw, data_section)
    assert len(data)==56, "candidate extra/absent jump table data"
    rel = m.section_bytes(obj_raw, sections[".rel.rodata"][1])
    assert len(rel)==14*8, "14 jump-table relocations required"
    symsec=headers[sections[".symtab"][0]][0:] # complete ELF SHDR
    symbols=[]
    names=m.section_bytes(obj_raw,headers[symsec[6]])
    for pos in range(symsec[4],symsec[4]+symsec[5],m.decomp.SYM.size):
        entry=m.decomp.SYM.unpack_from(obj_raw,pos)
        symbols.append((m.decomp.cstr(names,entry[0]),entry))
    candidate_targets=[]
    for i in range(14):
        offset, info = struct.unpack_from("<II",rel,8*i)
        assert offset==i*4 and info&0xff==1
        symbol_idx=info>>8
        label,entry=symbols[symbol_idx]
        # The table entries must point to code in the same source function.
        assert entry[5]==sections[".text"][0] and entry[3]&15==3, (label,entry)
        displacement=struct.unpack_from("<i",data,offset)[0]+entry[1]
        assert 0<=displacement<ORIGINAL_SIZE
        candidate_targets.append(ORIGINAL_ADDR+displacement)
    return candidate_targets

rows=[]
for snapshot in ("jan25","dec06"):
    for name,flags in (
        ("rename",["-O2","-frename-registers"]),
        ("plain",["-O2"]),
        ("j1",["-O2","-frename-registers","-falign-jumps=1"]),
        ("j4",["-O2","-frename-registers","-falign-jumps=4"]),
    ):
        obj=OUT/(snapshot+"-"+name+".o")
        cp=subprocess.run(["/tmp/vuc-binutils215/g++-"+snapshot+"-as215",
                           *flags,"-c",str(SOURCE),"-o",str(obj)],
                          capture_output=True,text=True)
        row={"compiler":snapshot,"flags":name,"build_ok":cp.returncode==0}
        if cp.returncode:
            row["error"]=cp.stderr[-300:]
        else:
            raw=obj.read_bytes()
            try:
                table=authenticated_table(raw)
                row["jump_table_verified"] = table==list(orig_table)
                row["table_target_mismatches"] = [
                    i for i,(a,b) in enumerate(zip(table,orig_table)) if a!=b]
                candidate, count=m.prepare_named_function(
                    raw,SYMBOL,relocs,ORIGINAL_ADDR)
                row["relocations"]=count
                if len(candidate)!=ORIGINAL_SIZE:
                    row["candidate_size"]=len(candidate)
                else:
                    score=m.compare(candidate, original_bytes)
                    row.update(size=score["length"],matched=score["exact_bytes"],
                               exact=score["exact"],different_offsets=score["different_offsets"])
                if row.get("exact") and row["jump_table_verified"]:
                    print("NEW_EXACT",snapshot,name,flush=True)
            except (ValueError,AssertionError) as e:
                row["rejected"]=str(e)
        rows.append(row)
        print(json.dumps(row,sort_keys=True),flush=True)
(OUT/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
