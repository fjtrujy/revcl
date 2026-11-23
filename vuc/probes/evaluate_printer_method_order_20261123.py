#!/usr/bin/env python3
"""Test genuine VUC printer definition ordering for a 96/98 register mismatch.

All candidates contain only existing reconstructed real printer methods and
template instantiations. The strict matcher authenticates original relocations
and literal bytes. Generated files remain in the Linux guest's /tmp.
"""
from pathlib import Path
import importlib.util
import itertools
import json
import subprocess

VUC = Path(__file__).resolve().parents[1]
OUT = Path("/tmp/vuc-printer-method-order-20261123")
OUT.mkdir(parents=True, exist_ok=True)
original = (VUC / "src/Printer.cpp").read_text()
original = original.replace(
    '#include "../src/ASTNodeList.h"',
    '#include "' + str(VUC / "src/ASTNodeList.h") + '"',
)
start = original.index("void Print(ASTFunCall *call, std::ostream &output)")
middle = original.index("void Printer_UglyPrint(", start)
header = original[:start]
functions = {"P": original[start:middle], "U": original[middle:]}
lists = (VUC / "src/PrintASTLists.cpp").read_text()
functions["L"] = lists[lists.index("template <class T>\nvoid Print("):]
header += ("\nvoid Print(ASTExpr *, std::ostream &);"
           "\nvoid Print(ASTStmt *, std::ostream &);"
           "\nvoid Print(ASTDecl *, std::ostream &);\n")

spec = importlib.util.spec_from_file_location("match_probe", VUC / "scripts/match_probe.py")
matcher = importlib.util.module_from_spec(spec)
spec.loader.exec_module(matcher)
targets = {
    "print": "print_ast_fun_context_oct14_probe.json",
    "ugly": "ugly_printer_unit_oct13_probe.json",
    "list": "print_list_expr_exact_probe.json",
}
flags = {
    "plain": ["-O2"],
    "rename": ["-O2", "-frename-registers"],
    "startup": ["-O2", "-frename-registers", "-fuse-cxa-atexit", "-ffunction-sections"],
}
rows = []
for ordered in itertools.permutations("PUL"):
    tag = "".join(ordered)
    src = OUT / (tag + ".cpp")
    src.write_text(header + "\n".join(functions[k] for k in ordered))
    for flag, options in flags.items():
        for snapshot in ("jan25", "dec06"):
            obj = OUT / (tag + "-" + flag + "-" + snapshot + ".o")
            command = ["/tmp/vuc-binutils215/g++-" + snapshot + "-as215",
                       *options, "-c", str(src), "-o", str(obj)]
            process = subprocess.run(command, capture_output=True, text=True)
            row = {"order": tag, "flags": flag, "snapshot": snapshot}
            if process.returncode:
                row["error"] = process.stderr[-400:]
            else:
                for name, manifest in targets.items():
                    try:
                        config = VUC / "config" / manifest
                        if name in ("print", "ugly") and tag.index("U") < tag.index("P"):
                            # The same four original literals are emitted in
                            # actual method-definition order. Authenticate
                            # each string against its original ELF address.
                            checked = json.loads(config.read_text())
                            checked["relocation_literals"][".rodata"] = [
                                {"offset": 0, "size": 2, "address": "0x08073070"},
                                {"offset": 2, "size": 2, "address": "0x08075c5d"},
                                {"offset": 4, "size": 3, "address": "0x080730a6"},
                                {"offset": 7, "size": 2, "address": "0x08072803"},
                            ]
                            config = OUT / (tag + "-" + name + "-manifest.json")
                            config.write_text(json.dumps(checked, indent=2) + "\n")
                        result = matcher.run(obj, config)
                        row[name] = {
                            "length": result["length"],
                            "matched": result["exact_bytes"],
                            "exact": result["exact"],
                            "relocations": result["relocations"],
                            "literals": result["verified_literal_bytes"],
                            "diff": result["different_offsets"],
                        }
                    except ValueError as err:
                        row[name] = {"unverified": str(err)}
            rows.append(row)
            print(json.dumps(row, sort_keys=True), flush=True)
            if row.get("print", {}).get("exact"):
                (OUT / "results.json").write_text(json.dumps(rows, indent=2) + "\n")
                print("NEW_EXACT", tag, flag, snapshot, flush=True)
                raise SystemExit(0)
(OUT / "results.json").write_text(json.dumps(rows, indent=2) + "\n")
print("COMPLETED", len(rows), flush=True)
