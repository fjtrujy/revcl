# Statement reduction and inline assembly recovery — 2026-11-24

## Canonize_Reduce(IR::Stmt_Data*) — exact

Original ELF symbol `_Z15Canonize_ReducePN2IR9Stmt_DataE` at `0x08050920`,
608 bytes. The accepted owner `vuc/src/CanonizeStmt.cpp` reproduces all
608 bytes with 29 authenticated code relocations and the 3-byte `%d` literal.
The `localEnv` reference is authenticated as an original `.bss` object.

The reducer dispatches statement kinds, recursively reduces sequences and
control-flow bodies, rotates reduced expressions, and updates the local
constant environment for an assignment whose left side is a constant literal
expression and whose right side reduces to an integer. The kind-7 branch
also processes the optional alternate body at offset 16. This is important:
the original shares a recursive-call tail between the conditional and loop
paths. The local hash table has 513 buckets; the node contains the copied key,
hash, copied value and next pointer in that order. This is a provisional
source-level layout, not a claim that all IR headers are reconstructed.

| Experiment | Result |
| --- | --- |
| First genuine field/loop/bucket reconstruction (72 compilations) | 318/608 |
| Correct alternate branch and typed const-reference hash node (90 compilations) | 327/608 |
| Unlikely assignment-kind branch, jump alignment 4 | 589/608 |
| Unlikely assignment-kind branch, jump alignment 8 | **608/608** |

A separate node type with reinterpret casts scored 333/608 but was rejected
in favor of the actual node type and its natural aliasing semantics. With the
correct node type, the remaining dominant differences were internal code
alignment: the assignment block was displaced by three bytes in the 327-byte
candidate despite the original-sized extent. The final 24-compilation branch
probability experiment tested the call, assignment and loop statement kinds.
Only marking the assignment branch unlikely with `__builtin_expect` and
using `-falign-jumps=8` produced exact equality. This is the same genuine
branch-frequency technique documented in the VCL reconstruction playbook;
no instructions or padding were inserted into the source.

Reproduce the promoted source in the historical VM:

```sh
/tmp/vuc-binutils215/g++-jan25-as215 -O2 -frename-registers -falign-jumps=8 \
    -c vuc/src/CanonizeStmt.cpp -o /tmp/vuc-canonize-stmt.o
python3 vuc/scripts/match_probe.py --object /tmp/vuc-canonize-stmt.o \
    --config vuc/config/canonize_stmt_exact_nov24.json
```

The three `evaluate_canonize_stmt_*_nov24.py` scripts preserve the earlier
source variants and experiment matrix; the partial manifest is retained for
research only, not selected or included in the regression floors.

## GenInlineAsm — provisional reconstruction

Original `_Z12GenInlineAsmR12MLGameStringRSt6vectorI11AsmVariableSaIS2_EER15InstructionList`
at `0x08050f00`, 711 bytes. `vuc/probes/GenInlineAsmFreshNov24.cpp`
models the replacement of source variable names with their bound register
names, using a vector of 8-byte offset/symbol records. The register-name field
is read at offset 48 of the symbol object. The second stage extracts lines,
normalizes whitespace, and emits each line using `InstructionList::Add`.
The original scanner references `currentPosition` and `linePosition` in
`.bss`, the 1024-byte global `line` buffer in `.data` and `%s` in `.rodata`.
The original and initial candidate both reserve a 0x43c-byte stack frame.

The first 64 compilations investigated source/iterator form, lexical versus
out-of-line normalization, and character predicates across the January and
December GCC snapshots. They produced lengths between 545 and 694 bytes.
The second 48 compilations moved delimiter decisions into the actual scanner
loops, used real inline helpers and reference-to-vector-element iteration.
The closest length was 703 bytes under the default historical flags. A final 16-compilation control tested signed-character range predicates and
an explicit line-copy loop against the preserved 703-byte switch source.
Its lengths ranged from 580 to 703 bytes; none improved the original-size
criterion. No batch achieved the original 711-byte length, so none of these candidates is
an authenticated partial or accepted function. The scanner's comparison order,
block layout, iterator lifetime and true neighboring source definitions remain
promising leads. Do not simply repeat the existing matrices.

Reproduce the investigations in the VM with:

```sh
python3 vuc/probes/evaluate_gen_inline_asm_nov24.py
python3 vuc/probes/evaluate_gen_inline_asm_switch_loops_nov24.py
python3 vuc/probes/evaluate_gen_inline_asm_scan_ranges_nov24.py
```

## Validation

The complete historical exact suite passes 213/213 functions and 18,352/18,352
accepted bytes. The original 32 authenticated partials retain all 6,857/10,776
matching bytes with zero regressions. Native CMake builds 91 VUC object units;
all 14 CTest checks and 210 Python unit tests pass.
