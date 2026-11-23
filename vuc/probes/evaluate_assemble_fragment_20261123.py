#!/usr/bin/env python3
"""Strict historical reconstruction probe for VUC Assemble(IR::Fragment_Data*).

The literals are read from the original ELF addresses listed below, and
matched by their actual candidate section offsets. Every scored candidate
must have the original symbol size, verified relocations and full original
literal-section provenance. Generated files remain in guest scratch.
"""
from pathlib import Path
import importlib.util
import json
import os
import subprocess
import sys

VUC = Path(__file__).resolve().parents[1]
OUT = Path(sys.argv[2]) if len(sys.argv) > 2 else Path("/tmp/vuc-assemble-fragment-20261123")
OUT.mkdir(parents=True, exist_ok=True)
spec = importlib.util.spec_from_file_location("match", VUC / "scripts/match_probe.py")
m = importlib.util.module_from_spec(spec)
spec.loader.exec_module(m)
source = (Path(sys.argv[1]) if len(sys.argv) > 1
          else VUC / "probes/AssembleFragmentReconstructionNov23.cpp")
literal_map = {
    b'.include "%s.i"\x00': "0x08072862",
    b'%s .assign %s\x00': "0x08072872",
    b' \x00': "0x080730a7",
    b'.macro \x00': "0x08072880",
    b'%s%s\x00': "0x080727df",
    b'.endm\x00': "0x080721ea",
}
base = {
    "function": "_Z8AssemblePN2IR13Fragment_DataER15InstructionList",
    "address": "0x08054550",
    "size": 457,
    "source": str(source),
    "relocations": {
        "_ZNK12MLGameString5c_strEv": "0x08071800",
        "_ZN15InstructionList3AddEPKcz": "0x08051570",
        "_ZN12MLTempStringC1EPKcz": "0x08071bb0",
        "_ZN12MLTempStringplERKS_": "0x08071dc0",
        "_ZN12MLTempStringpLERKS_": "0x08071d80",
        "_Z8AssemblePN2IR9Stmt_DataER15InstructionList": "0x08054720",
        "_ZN15InstructionList4AddLERK12MLGameString": "0x080516b0",
    },
}
flags = {
    "plain": ["-O2"],
    "rename": ["-O2", "-frename-registers"],
    "j1": ["-O2", "-frename-registers", "-falign-jumps=1"],
    "j4": ["-O2", "-frename-registers", "-falign-jumps=4"],
    "label1": ["-O2", "-frename-registers", "-falign-jumps=1",
               "-falign-labels=1", "-falign-loops=1"],
    "no-reorder": ["-O2", "-frename-registers", "-fno-reorder-blocks"],
    "no-guess": ["-O2", "-frename-registers", "-fno-guess-branch-probability"],
    "no-crossjump": ["-O2", "-frename-registers", "-fno-crossjumping"],
    "no-reorder-guess": ["-O2", "-frename-registers", "-fno-reorder-blocks",
                         "-fno-guess-branch-probability"],
}
if os.environ.get("VUC_ASSEMBLE_FLAGS"):
    allowed = set(os.environ["VUC_ASSEMBLE_FLAGS"].split(","))
    flags = {name: opts for name, opts in flags.items() if name in allowed}
    if not flags:
        raise ValueError("no requested flag recipes")
rows = []
for snap in ("jan25", "dec06"):
    for label, opts in flags.items():
        tag = snap + "-" + label
        obj = OUT / (tag + ".o")
        cp = subprocess.run(
            ["/tmp/vuc-binutils215/g++-" + snap + "-as215",
             *opts, "-I", str(VUC / "src"), "-c", str(source), "-o", str(obj)],
            capture_output=True, text=True)
        row = {"compiler":snap, "flag":label}
        if cp.returncode:
            row["error"] = cp.stderr[-900:]
        else:
            raw = obj.read_bytes()
            sections, _ = m.elf_sections(raw)
            if ".rodata" not in sections:
                row["error"] = "missing .rodata"
            else:
                data = m.section_bytes(raw, sections[".rodata"][1])
                ranges = []
                offset = 0
                while offset < len(data):
                    found = [(needle,address) for needle,address in literal_map.items()
                             if data.startswith(needle,offset)]
                    if len(found) != 1:
                        row["error"] = ("unrecognized candidate literal bytes at "
                                        + str(offset) + ": " + data[offset:offset+40].hex())
                        break
                    needle, address = found[0]
                    ranges.append({"offset":offset,"size":len(needle),"address":address})
                    offset += len(needle)
                if "error" not in row:
                    cfg = dict(base)
                    cfg["flags"] = opts
                    cfg["relocation_literals"] = {".rodata":ranges}
                    manifest = OUT / (tag + ".json")
                    manifest.write_text(json.dumps(cfg, indent=2) + "\n")
                    try:
                        result = m.run(obj,manifest)
                        row.update({"size":result["length"],
                                    "matched":result["exact_bytes"],
                                    "prefix":next((i for i in range(result["length"])
                                                   if i in result["different_offsets"]),
                                                  result["length"]),
                                    "diffs":result["different_offsets"],
                                    "relocs":result["relocations"],
                                    "literals":result["verified_literal_bytes"],
                                    "exact":result["exact"]})
                    except ValueError as exc:
                        row["rejected"] = str(exc)
        rows.append(row)
        display = dict(row)
        if "diffs" in display:
            display["mismatches"] = len(display["diffs"])
            display["diffs"] = display["diffs"][:20]
        print(json.dumps(display,sort_keys=True),flush=True)
        if row.get("exact"):
            print("NEW_EXACT",tag,flush=True)
            break
    else:
        continue
    break
(OUT/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
print("FINISHED",len(rows),flush=True)
