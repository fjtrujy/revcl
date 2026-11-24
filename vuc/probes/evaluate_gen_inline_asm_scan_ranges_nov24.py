#!/usr/bin/env python3
"""Recover signed-character scanner range tests and non-inverted line loop."""
import importlib.util
import itertools
import json
from pathlib import Path
import re
import subprocess
VUC=Path(__file__).resolve().parents[1]
OUT=Path('/tmp/vuc-gen-inline-asm-ranges-nov24'); OUT.mkdir(exist_ok=True)
spec=importlib.util.spec_from_file_location('match',VUC/'scripts/match_probe.py'); m=importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
base=(VUC/'probes/GenInlineAsmSwitchNov24.cpp').read_text()
config={"function":"_Z12GenInlineAsmR12MLGameStringRSt6vectorI11AsmVariableSaIS2_EER15InstructionList","address":"0x08050f00","size":711,"relocations":{"_ZNK12MLGameString5c_strEv":"0x08071800","_ZN12MLGameStringC1EPKcb":"0x08071720","_ZN15InstructionList3AddEPKcz":"0x08051570","memcpy":"0x080498ac","strcpy":"0x08049a0c","strlen":"0x0804982c","currentPosition":"0x0808bc68","linePosition":"0x0808bc6c","line":"0x08077040",".rodata":"0x080730bb"},"verified_reference_objects":{".bss":{"currentPosition":"0x0808bc68","linePosition":"0x0808bc6c"},".data":{"line":"0x08077040"}}}
manifest=OUT/'manifest.json';manifest.write_text(json.dumps(config));rows=[]
for whitespace,line_loop,variable,flags in itertools.product(range(2),range(2),range(2),[[],['-falign-jumps=8']]):
    code=base
    if whitespace:
        a=code.index('    for (;;) {',code.index('static inline const char *SkipWhitespace'));b=code.index('\n}',a)
        code=code[:a]+'''    for (;;) {
        char c=*input;
        if(c>10) { if(c!=' ') return input; }
        else if(c<9) return input;
        ++currentPosition;
        ++input;
    }'''+code[b:]
    if line_loop:
        code=code.replace("    while (*input && *input != '\\n') {\n        *out++=*input++;\n        ++currentPosition;\n    }", "    for (;;) {\n        char c=*input;\n        if(c==0 || c=='\\n') break;\n        *out++=c;\n        ++input;\n        ++currentPosition;\n    }")
    if variable:
        a=code.index('        switch (input[length])',code.index('static inline int VariableLength'));b=code.index('\n    }',a)
        code=code[:a]+'''        char c=input[length];
        if(c==',') return length;
        if(c>44) { if(c=='.'||c=='[') return length; }
        else if(c>10) { if(c==' ') return length; }
        else if(c>=9||c==0) return length;
        ++length;'''+code[b:]
    key=f'w{whitespace}-l{line_loop}-v{variable}-j{len(flags)}'; src=OUT/(key+'.cpp');src.write_text(code);obj=OUT/(key+'.o')
    options=['-O2','-frename-registers',*flags]
    subprocess.run(['/tmp/vuc-binutils215/g++-jan25-as215',*options,'-I',str(VUC/'probes'),'-c',str(src),'-o',str(obj)],check=True,capture_output=True)
    nm=subprocess.check_output(['nm','-S',str(obj)],text=True);size=int(re.search(r'^\w+ (\w+) T '+config['function'],nm,re.M)[1],16);row=dict(key=key,flags=options,size=size)
    if size==711:
        try:
            score=m.run(obj,manifest); row.update(matched=score['exact_bytes'],relocations=score['relocations'],literal_bytes=score['verified_literal_bytes'])
        except ValueError as e: row['error']=str(e)
    rows.append(row);print(row,flush=True)
(OUT/'results.json').write_text(json.dumps(rows,indent=2))
