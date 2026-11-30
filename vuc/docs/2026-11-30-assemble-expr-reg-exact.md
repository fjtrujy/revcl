# November 30: AssembleExprReg exact closure

`AssembleExprReg` at `0x08051cd0` now reproduces all 1315 original bytes
on both GAS-configured GCC 3.3.3 snapshots with `-O2 -frename-registers`.
The canonical recipe is `config/assemble_expr_reg_exact_nov30.json`,
using `src/AssembleExprRegRecoveredOwner.cpp`. The target has 61
verified relocations and the complete object has 500 authenticated literal
bytes. The previous 342-byte strict checkpoint and all earlier diagnostics
remain available, but are no longer selected as partial coverage.

## Recovery sequence

The prior 1314-byte standalone diagnostic recovered the four Assemble,
two Add and one BroadcastMove call sites. In the new round, independent
constant-type dispatch and return ownership restored the shared copy tail.
The successful constant case tests kinds 3 and 4, then 2, followed by an
explicit kind-1 guard and shared fallback. Its two integer-emission returns
and both unary-zero returns let GCC cross-jump the original copy path.
A real provisional general Assemble predecessor provides the shared IR
class declarations and compilation-unit context. It remains match-only;
its separate partial recipe is unchanged.

A 1299-byte standalone candidate first reproduced the common copy tail.
The 1303-byte combined owner improved the initial instruction sequence.
Two genuine branch-likelihood annotations, on the literal-kind test and
scalar-register mask mismatch, produced a new 1314-byte candidate. A
read-only relocated instruction audit authenticated all 365 non-padding
instructions (1306 bytes), including all branch and call destinations.
No changed non-padding instructions or rejected control transfers remained.

| Alignment location | Original | Near candidate |
| --- | ---: | ---: |
| +0x12d | 3 bytes | 3 bytes |
| +0x13a | 6 bytes | absent |
| +0x30c (candidate offset) | absent | 4 bytes |
| +0x45f (candidate offset) | absent | 1 byte |

GCC 3.3's `compute_alignments` in `gcc/final.c` selects jump alignment
using estimated incoming branch frequency and the predecessor frequency.
Removing the outer unlikely annotation from the first unary predicate
restores alignment at +0x13a. The six inserted bytes shift the later
labels beyond the assembler's seven-byte maximum skip, eliminating the
extra four-byte and one-byte alignments naturally. Both snapshots then
emit exactly the original two alignment instructions, at +0x12d and
+0x13a. No inline assembly, forced registers, binary patching, manual
padding, or matcher relaxation was used.

## Experiment ledger

977 recorded source/flag trials across eight families (including rejected
extents, compile failures and duplicate emitted code). 35 strict comparisons
completed. The final unary-frequency trial matched all 1315 bytes.

| Family | Rows | Strict comparisons |
| --- | ---: | ---: |
| Compiler parameters | 84 | 26 |
| Constant scope | 158 | 6 |
| Copy owner | 205 | 0 |
| Guard paths | 198 | 0 |
| Shared copy unit | 64 | 2 |
| Shared copy weights | 198 | 0 |
| Unary frequency | 1 | 1 |
| Unit alignment | 69 | 0 |
| **Total** | **977** | **35** |

Local generators, source seeds, ledgers and independent alignment audits
are preserved in `tmp/vuc-agent77/` and `tmp/vuc-agent77/results/`.
The first unary-frequency generator failed before compilation because its
replacement iterator also matched the first predicate; the corrected run
produced the exact candidate. The canonical source and manifest do not
depend on these research scripts.

## Inventory

281 source-exact functions (80652 bytes), six runtime-exact bodies (234
bytes), 287/298 total exact bodies (80886 bytes), 11 experimental functions,
six strict partials (2703/27021 bytes), five size-independent experiments
(8875/55568 bytes), and zero unresolved symbols. Whole linked ELF remains
unreconstructed. The next smallest strict residual is the 1654-byte
statement assembler, currently 123/1654.

## Final validation

Both configured exact suites pass 57/57 (50888/50888 checked bytes), and
both configured partial suites pass 14/14 (10944/36359 checked bytes),
with zero regressions. The archived period compiler independently matches
this new function at 1315/1315; its complete suite was not rerun. All 252
unit tests, the native CMake build and all 14 CTest checks pass.
