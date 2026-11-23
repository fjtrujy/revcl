#!/usr/bin/env python3
"""Test genuine C++03 owner construction of VUC call-metadata result.

The canonical experimental source builds and copies two growable arrays by
hand. A natural historical source is an inline FunCallInfo constructor
taking those arrays, returning a value. Test that exact semantic equivalent
under GCC 3.3 and authenticate the original 644-byte function/relocations.
"""
from pathlib import Path
import json
import subprocess

VUC = Path(__file__).resolve().parents[1]
OUT = Path("/tmp/vuc-translate-call-info-result-owner-20261123")
OUT.mkdir(parents=True, exist_ok=True)
base = (VUC/"probes/TranslateCallInfoNestedNov23.cpp").read_text()
end_code = base[base.index("    IR::FunCallInfo result;"):]
copy = end_code[:end_code.index("    return result;")]
prefix = base[:base.index("IR::FunCallInfo TranslateCallInfo(")]
body = base[base.index("IR::FunCallInfo TranslateCallInfo("):]
decl = """struct FunCallInfo {
    bool vectorReturn;
    LegacyArray<unsigned char> format;
    LegacyArray<unsigned int> parameterFlags;
};"""
assert decl in prefix and end_code.endswith("    return result;\n}\n")
constructor = """struct FunCallInfo {
    bool vectorReturn;
    LegacyArray<unsigned char> format;
    LegacyArray<unsigned int> parameterFlags;
    FunCallInfo(bool returned, const LegacyArray<unsigned char> &bytes,
                const LegacyArray<unsigned int> &masks) {
@BODY@
    }
};"""
result_copy = copy.replace("    result.vectorReturn = (signature->flags & 6) != 6;",
                           "        vectorReturn = returned;")
result_copy = result_copy.replace("result.format.", "format.")
result_copy = result_copy.replace("result.parameterFlags.", "parameterFlags.")
# The constructor references source arguments independently from its member
# arrays. A direct substitution in the deep-copy right-hand side is required.
result_copy = result_copy.replace("if (format.capacity)", "if (bytes.capacity)")
result_copy = result_copy.replace("new unsigned char[format.capacity]", "new unsigned char[bytes.capacity]")
result_copy = result_copy.replace("if (format.data)", "if (bytes.data)")
result_copy = result_copy.replace("format.data, format.size", "bytes.data, bytes.size")
result_copy = result_copy.replace("format.size = format.size", "format.size = bytes.size")
result_copy = result_copy.replace("format.capacity = format.capacity", "format.capacity = bytes.capacity")
result_copy = result_copy.replace("if (flags.capacity)", "if (masks.capacity)")
result_copy = result_copy.replace("new unsigned int[flags.capacity]", "new unsigned int[masks.capacity]")
result_copy = result_copy.replace("if (flags.data)", "if (masks.data)")
result_copy = result_copy.replace("flags.data, flags.size", "masks.data, masks.size")
result_copy = result_copy.replace("parameterFlags.data, flags.data", "parameterFlags.data, masks.data")
result_copy = result_copy.replace("parameterFlags.size = flags.size", "parameterFlags.size = masks.size")
result_copy = result_copy.replace("parameterFlags.capacity = flags.capacity", "parameterFlags.capacity = masks.capacity")
result_copy = result_copy.replace("flags.size * sizeof", "masks.size * sizeof")
# Produce a real constructor member body, not an artificial register constraint.
result_copy = result_copy.replace("    IR::FunCallInfo result;\n", "")
assert "result." not in result_copy
assert "format.data, format.size" not in result_copy
ctor_source = constructor.replace("@BODY@", result_copy)
variants = {
    "member": ctor_source,
}
rows=[]
for name, owner in variants.items():
    source = prefix.replace(decl, owner)+body[:body.index("    IR::FunCallInfo result;")]
    source += "    return IR::FunCallInfo((signature->flags & 6) != 6, format, flags);\n}\n"
    cpp = OUT/(name+".cpp")
    cpp.write_text(source)
    dest = OUT/name
    run = subprocess.run(
        ["python3", str(VUC/"probes/evaluate_translate_call_info_20261123.py"),
         str(cpp), str(dest)], capture_output=True, text=True)
    row={"variant":name, "exit":run.returncode}
    f = dest/"results.json"
    if f.is_file():
        results=json.loads(f.read_text())
        valid=[x for x in results if "matched" in x]
        if valid:
            top=max(valid,key=lambda r:r["matched"])
            row.update(size=top["size"],matched=top["matched"],
                       flags=top["flags"],compiler=top["compiler"],
                       relocations=top["relocations"],prefix=top["prefix"])
        else:
            row["sizes"]=sorted(set(
                r.get("candidate_size") for r in results if "candidate_size" in r))
            row["rejected"]=list(dict.fromkeys(
                r.get("rejected",r.get("error",""))[:100] for r in results))
    if run.returncode:
        row["error"]=run.stderr[-300:]
    rows.append(row)
    print(json.dumps(row,sort_keys=True),flush=True)
    if row.get("matched")==644:break
(OUT/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
print("FINISHED",len(rows),flush=True)
