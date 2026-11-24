#!/usr/bin/env python3
"""Recover switch-driven scanner loops and genuine iterator lifetimes."""
import importlib.util
import itertools
import json
from pathlib import Path
import subprocess
import re
VUC=Path(__file__).resolve().parents[1]
OUT=Path("/tmp/vuc-gen-inline-asm-switch-nov24")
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
start=base.index("static inline bool IsSpace")
end=base.index("void GenInlineAsm",start)
helpers="""static inline const char *SkipWhitespace(const char *input)
{
    for (;;) {
        switch (*input) {
        case ' ': case '\\t': case '\\n':
            ++currentPosition;
            ++input;
            continue;
        default: return input;
        }
    }
}
static inline int WordLength(const char *input)
{
    int length=0;
    for (;;) {
        switch (input[length]) {
        case ' ': case '\\t': case '\\n': case 0: return length;
        default: ++length;
        }
    }
}
static inline int VariableLength(const char *input)
{
    int length=0;
    for (;;) {
        switch (input[length]) {
        case ',': case '.': case '[': case ' ': case '\\t': case '\\n': case 0: return length;
        default: ++length;
        }
    }
}
static inline const char *GetNextLine(const char *input)
{
    input=SkipWhitespace(input);
    linePosition=currentPosition;
    char *out=line;
    for (;;) {
        switch (*input) {
        case 0: case '\\n':
            *out=0;
            return input;
        default:
            *out++=*input++;
            ++currentPosition;
        }
    }
}
"""
body="""const char *token=line;
        char *out=buffer;
        for (;;) {
            token=SkipWhitespace(token);
            int length=WordLength(token);
            if (!length) break;
            std::memcpy(out,token,length);
            out+=length;
            *out++=' ';
            token+=length;
        }
        *out=0;"""
rows=[]
for scan,iterator,substitution,copy in itertools.product(range(2),range(3),range(2),range(2)):
    code=base[:start]+helpers+base[end:]
    code=code.replace("int length = 0;\n            while (!IsVariableEnd(text[it->offset + length])) ++length;","int length=VariableLength(text+it->offset);")
    code=code.replace("NormalizeLine(buffer);","{\n        "+body+"\n        }")
    if scan:
        code=code.replace("const char *GetNextLine(const char *input)","const char *GetNextLine(const char *input)")
        a=code.index("    for (;;) {\n        switch (*input)",code.index("static inline const char *GetNextLine"))
        b=code.index("\n}\nvoid GenInlineAsm",a)
        code=code[:a]+"""    while (*input && *input != '\\n') {
        *out++=*input++;
        ++currentPosition;
    }
    *out=0;
    return input;"""+code[b:]
    if iterator:
        code=code.replace("it->", "var.")
        code=code.replace("it != vars.end(); ++it) {","it != vars.end(); ++it) {\n            AsmVariable &var=*it;")
        if iterator==2:
            code=code.replace("it != vars.end(); ++it)", "it != vars.end(); it++)")
    if substitution:
        code=code.replace("if (!vars.empty()) {","if (vars.begin() != vars.end()) {")
        code=code.replace("const char *text = source.c_str();\n        char *dest = buffer;\n        int previous = 0;","const char *text = source.c_str();\n        char *dest = buffer;\n        int previous = 0;")
        code=code.replace("int length=VariableLength(text+", "int length=VariableLength(text+")
        # Keep the genuine delimiter scan based on the source position rather
        # than incrementing the input pointer in the helper.
        prefix="var.offset" if iterator else "it->offset"
        code=code.replace("int length=VariableLength(text+"+prefix+");","int length=0;\n            for (;;) {\n                switch (text["+prefix+"+length]) {\n                case ',': case '.': case '[': case ' ': case '\\t': case '\\n': case 0: break;\n                default: ++length; continue;\n                }\n                break;\n            }")
    if copy:
        code=code.replace("token+=length;","token=token+length;")
        code=code.replace("out+=length;\n            *out++=' ';","out[length]=' ';\n            out+=length+1;")
    key=f"s{scan}-i{iterator}-v{substitution}-c{copy}"
    src=OUT/(key+".cpp"); src.write_text(code)
    for extra in ([],["-falign-jumps=4"]):
        flags=["-O2","-frename-registers",*extra]
        obj=OUT/(key+"-"+str(len(flags))+".o")
        subprocess.run(["/tmp/vuc-binutils215/g++-jan25-as215",*flags,"-I",str(VUC/"probes"),"-c",str(src),"-o",str(obj)],check=True,capture_output=True)
        nm=subprocess.check_output(["nm","-S",str(obj)],text=True)
        size=int(re.search(r"^\w+ (\w+) T "+symbol,nm,re.M)[1],16)
        row={"key":key,"flags":flags,"size":size}
        if size==711:
            try:
                score=m.run(obj,manifest)
                row.update(matched=score["exact_bytes"],relocations=score["relocations"],literal_bytes=score["verified_literal_bytes"])
            except ValueError as e: row["error"]=str(e)
        rows.append(row)
        print(row,flush=True)
(OUT/"results.json").write_text(json.dumps(rows,indent=2))
