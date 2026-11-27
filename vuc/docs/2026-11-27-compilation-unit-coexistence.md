# November 27 — original compilation-unit coexistence checkpoints

The primary acceptance target is SHA-256 and byte-for-byte equality of the
complete VUC ELF. Individual function matches remain necessary evidence but
are not sufficient to establish a valid linked reconstruction. The original
22 `.cpp` STT_FILE records and local symbol ownership are in
`config/source_units.tsv`; global function ownership remains an inference
from neighboring addresses, not a direct STT_FILE attribution.

## Binder.cpp

`probes/units/Binder.cpp` is a combined experimental source in the original
application function order. It retains the recovered binder bodies, real
stream-open and import-reading functions, shared Type/entry declarations,
float4 initializer, module binder, list templates, scope globals and Type
stream reader. It is not ready to link: the class ABI, global initialization,
weak definitions and template owners still need reconciliation.

One compilation recipe, `-O2 -frename-registers -fuse-cxa-atexit
-ffunction-sections`, reproduces the following original-offset results on both
configured historical GCC snapshots:

| Member | Bytes |
| --- | ---: |
| Static initialization helper | 364/393 |
| Bind(ASTFunCall*) | 304/304 |
| Bind(ASTStmt*) | 3119/3119 |
| Bind(ASTExpr*) | 959/959 |
| Bind(ASTDecl*) | 2726/2726 |
| TryOpenFile | 754/754 |
| Bind(MLGameString&, SymbolTable&) | 2405/2691 |
| Binder_Bind | 531/552 |
| iostream cleanup | 16/16 |
| _GLOBAL__I_exportModule | 31/31 |
| Bind list ASTExpr, ASTStmt, MLGameString, ASTDecl (each) | 57/57 |
| Bind list ASTVarDecl | 49/57 |
| Type vector insertion | 489/525 |
| Type uninitialized copy const / mutable | 79/79 and 86/86 |
| Type stream input | 229/369 |

Thirteen previously exact functions coexist in the same object (8302 exact
instruction bytes). This is not new exact-function credit. The import reader
improves from 2337 to **2405/2691 (+68)**, with 93 checked relocations and
323 shared literal bytes. Its existing partial checkpoint is replaced only
after independent verification on both compiler snapshots. Remaining import
mismatches are mostly in the cleanup region +2007..2254 and scattered
register choices before it. Other independently selected functions keep their
stronger separate manifests. Lvalue binder (915 vs 911), float4 initializer
(4360 vs 4538), scope teardown (178 vs 107), reserve (353 vs 241), and scope
uninitialized copy (115 vs 120) are wrong-size or unverified. Hash clear,
allocate-and-copy and hash copy constructor are missing from this object.

Moving the real scope globals before function definitions reproduces the
original global initialization symbol name. It does not by itself prove the
original static initialization or section layout. Six exploratory variants
with/without Type reader, actual Type copy assignment, and jump alignment
were compiled before selecting this baseline. The recovered full Binder
owner without the reader was also compiled in the preceding round.

## vuc_compiler.cpp

`probes/units/vuc_compiler.cpp` combines the lex wrapper, diagnostic, file
pipeline, export writer and main in their original application order. The
first full-unit candidate reproduces all five relative application function
start offsets, but does not reproduce all lengths or bodies. The independently
checked shared owner has `script_lex` 39/39, `script_error` 155/161,
`ParseFile` 1354/2059 and `main` 63/63 on both configured snapshots.
ExportSymbols emits 4577 rather than 4583 bytes, so it receives no credit.
The 36 preceding trial rows include alternative ordering, initialization and
compiler controls. Best observed ParseFile was 1947/2059 (no gain), and an
ExportSymbols variant scored 568/4583 (+1) but is not independently promoted.
Preserve the accepted independent 567/4583 export score and all stronger
pipeline checkpoints until a consistent unit recipe is found.

## Reproduction and follow-up

`config/units/Binder.json` and `config/units/vuc_compiler.json` store separate
single-object coexistence floors. `scripts/match_unit.py` compiles the chosen
source once and calls the unchanged strict matcher for each named member,
using shared literal/table metadata and canonical original addresses. A
passing checkpoint is **not** whole-unit acceptance and does not change the
independent exact-function manifest. Missing/unverified bodies are described
above, not credited by the checkpoint. Reproduce in the oracle:

```sh
python3 vuc/scripts/match_unit.py \
  --compiler /tmp/vuc-gcc333-jan25-gas215-configured/g++-jan25-gas215-configured \
  --unit vuc/config/units/Binder.json --out /tmp/vuc-binder-unit
```

Both configured snapshots passed 19 Binder and four compiler coexistence
floors. Both configured partial suites passed 19/19, 14020/43365 bytes,
zero regressions. The combined accepted partial inventory is now
15558/45557 bytes; the exact count remains 263 source-exact plus six runtime
bodies, 269/298. There is still no linked executable or overall byte score.
All existing exact manifests are unchanged; their full suite was not rerun
in this round. The next priority is reconciling actual shared Scope template
contracts and exception lifetime, then recovering other original unit owners
using the same coexistence gate rather than combining isolated object files.
