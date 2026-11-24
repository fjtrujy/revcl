#!/usr/bin/env python3
"""Compare inline-assembly normalization and token substitution source forms."""
import importlib.util
import itertools
import json
from pathlib import Path
import subprocess
import re
VUC=Path(__file__).resolve().parents[1]
OUT=Path("/tmp/vuc-gen-inline-asm-nov24")
OUT.mkdir(exist_ok=True)
spec=importlib.util.spec_from_file_location("match",VUC/"scripts/match_probe.py")
m=importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
base=(VUC/"probes/GenInlineAsmFreshNov24.cpp").read_text()
symbol="_Z12GenInlineAsmR12MLGameStringRSt6vectorI11AsmVariableSaIS2_EER15InstructionList"
config={"function":symbol,"address":"0x08050f00","size":711,
 "relocations":{"_ZNK12MLGameString5c_strEv":"0x08071800","_ZN12MLGameStringC1EPKcb":"0x08071720",
 "_ZN15InstructionList3AddEPKcz":"0x08051570","memcpy":"0x080498ac","strcpy":"0x08049a0c","strlen":"0x0804982c",
 "currentPosition":"0x0808bc68","linePosition":"0x0808bc6c","line":"0x08077040",".rodata":"0x080730bb"},
 "verified_reference_objects":{".bss":{"currentPosition":"0x0808bc68","linePosition":"0x0808bc6c"},".data":{"line":"0x08077040"}}}
manifest=OUT/"manifest.json"; manifest.write_text(json.dumps(config))
rows=[]
for whitespace,token,normalize,outer,iterator in itertools.product(range(2),range(2),range(2),range(2),range(2)):
    code=base
    if whitespace:
        code=code.replace("return ch == ' ' || ch == '\\t' || ch == '\\n';","switch (ch) { case ' ': case '\\t': case '\\n': return true; default: return false; }")
    if token:
        code=code.replace("return ch == ',' || ch == '.' || ch == '[' || IsSpace(ch) || ch == 0;",
          "switch (ch) { case ',': case '.': case '[': case ' ': case '\\t': case '\\n': case 0: return true; default: return false; }")
    if normalize:
        body=code.split("static inline void NormalizeLine(char *out)\n{\n",1)[1].split("\n}\nvoid GenInlineAsm",1)[0]
        code=code.replace("static inline void NormalizeLine(char *out)\n{\n"+body+"\n}\n","")
        body=body.replace("const char *input = line;","const char *token = line;\n        char *out = buffer;").replace("IsSpace(*input)","IsSpace(*token)").replace("++input;","++token;").replace("input[length]","token[length]").replace("out, input,","out, token,").replace("input += length","token += length")
        code=code.replace("NormalizeLine(buffer);","{\n        "+body+"\n        }")
    if outer:
        code=code.replace("for (;;) {\n        input = GetNextLine(input);\n        if (!line[0]) break;","while ((input = GetNextLine(input)), line[0]) {")
    if iterator:
        code=code.replace("for (std::vector<AsmVariable>::iterator it = vars.begin();\n             it != vars.end(); ++it) {","std::vector<AsmVariable>::iterator it = vars.begin();\n        while (it != vars.end()) {").replace("previous = it->offset + length;","previous = it->offset + length;\n            ++it;")
    key=f"w{whitespace}-t{token}-n{normalize}-o{outer}-i{iterator}"
    src=OUT/(key+".cpp"); src.write_text(code)
    for snapshot in ("jan25","dec06"):
        flags=["-O2","-frename-registers"]
        obj=OUT/(key+"-"+snapshot+".o")
        subprocess.run(["/tmp/vuc-binutils215/g++-"+snapshot+"-as215",*flags,"-I",str(VUC/"probes"),"-c",str(src),"-o",str(obj)],check=True,capture_output=True)
        nm=subprocess.check_output(["nm","-S",str(obj)],text=True)
        size=int(re.search(r"^\w+ (\w+) T "+symbol,nm,re.M)[1],16)
        row={"key":key,"compiler":snapshot,"size":size}
        if size==711:
            try:
                score=m.run(obj,manifest)
                row.update(matched=score["exact_bytes"],relocations=score["relocations"],literal_bytes=score["verified_literal_bytes"])
            except ValueError as e: row["error"]=str(e)
        rows.append(row)
        print(row,flush=True)
(OUT/"results.json").write_text(json.dumps(rows,indent=2))
