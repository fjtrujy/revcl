# VUC 2004.1 — genuine source-order negative controls

Date: 2026-11-23. Branch: `vuc`. Reference: the unchanged,
SHA-256-authenticated original VUC Linux i386 ELF. These are strictly
function-scoped comparisons, not evidence of a complete linked VUC.

The positive source-order recoveries in the preceding
`AsmOutput_WritePrologue` and `MLTempString` batches motivated three
additional bounded, source-supported studies. The genuine C++ definitions
are compiled with the recovered January 2004 and/or December 2003 GCC
3.3.3 snapshots and GNU as 2.15. No assembler, forced registers, fabricated
calls, artificial padding, original ELF edits, or production VUC source edits
were used.

## 1. AST function-call printer definition order

Reproducer: `vuc/probes/evaluate_printer_method_order_20261123.py`.

- **36 builds**: all six permutations of genuine `Print(ASTFunCall*)`,
  `Printer_UglyPrint`, and the existing exact AST-list printer templates,
  under three flags sets and both historical GCC snapshots.
- The original function remains **96/98 at best**, with differing offsets
  **+23 and +29**, the EAX-versus-ECX callee pointer register assignment.
- The owner-before-printer variants changed the emitted `.rodata` layout.
  The experiment explicitly remapped all four strings to their *verified
  original ELF addresses*, rather than bypassing literal authentication.
  Original-length bodies were checked with the seven genuine call
  relocations and nine authenticated literal bytes.
- When `Printer_UglyPrint` precedes the target, its best printer candidate
  is **94/98** and its own body regresses from **40/40** to **38/40** under
  the corresponding renamed-register flags. AST expression-list helpers
  remain **80/80** under those flags.

This excludes these three-definition orderings as a path to an admissible
improvement; the larger, unreconstructed printer translation unit may still
have additional genuine register interference.

## 2. SymbolTable method order and Scope vector insertion

Reproducers:

- `vuc/probes/evaluate_vector_prebuilt_source_orders_20261123.py`;
- `vuc/probes/evaluate_symbol_vector_original_flags_20261123.py`.

The first pass re-scored 384 previously compiled genuine method-order
objects. All vector helper bodies were the wrong original length
(745, 743, or 756, versus original 746) because that earlier compiler
matrix had additionally specified label/loop alignment. **None** of those
384 results is an eligible byte partial.

The corrective experiment recompiled **all 24 permutations** of the
four genuine `SymbolTable::{Enter,Find,BeginScope,EndScope}` definitions
with exactly `-O2 -frename-registers -falign-jumps=1` under January GCC.
All 24 produced original-length vector insertion **733/746**, identical
at all mismatch offsets: **+513, +520, +534, +535, +540 through +548**.
All 24 simultaneously preserved the three accepted siblings:

- `SymbolTable::Find` **115/115**;
- `SymbolTable::BeginScope` **140/140**;
- `SymbolTable::EndScope` **27/27**.

The residual vector bytes remain a post-register-allocation scheduling
difference, not one fixed by ordering these four original methods.
The related unresolved Scope uninitialized-copy weak helper was also
inspected across the 24 generated objects. Every version is **145 bytes**,
versus the original **149 bytes**, so none is an eligible strict match.

## 3. Compiler-unit global declaration/definition placement

Reproducer: `vuc/probes/evaluate_script_global_definition_order_20261123.py`.

The earlier VUC script-unit permutations always defined the genuine
`currFileName` global before the nearby functions. This experiment placed
that real definition before `script_lex`, between `script_lex` and
`script_error`, between `script_error` and `main`, or after `main`,
with ordinary forward declarations and no artificial effects.

- **24 historical compilations**: four placements, three flags sets,
  and two recovered GCC snapshots.
- Sixteen candidates retained the original **161-byte** `script_error`
  with **155/161** identical bytes, **15 authentic relocation sites**,
  and all **six** original literal bytes authenticated by their ELF addresses.
  Their mismatch offsets are unchanged:
  **+42, +48, +99, +105, +131, +137**.
- Eight candidates using plain `-O2 -falign-jumps=1` generated a
  **160-byte** body and were correctly rejected instead of scored.
- With the accepted flag sets, the independently exact `script_lex`
  **39/39** and `main` **63/63** bodies were preserved.
- Moving the global after the diagnostic also moves the `.rodata` NUL
  literal. The strict manifest reorders only authenticated original
  strings; no unknown original data bytes are attributed to the candidate.

## Outcome and next discriminator

These experiments produce **no new byte-exact function and no eligible
partial-score improvement**. They preserve the accepted VUC reconstruction,
which still has no complete linked ELF. Original compiler snapshots, source
files and vendor reference archive were not modified. Generated objects and
complete score JSONs stay in the `revcl-oracle` guest under:

- `/tmp/vuc-printer-method-order-20261123/`;
- `/tmp/vuc-symboltable-real-method-orders-20261123/`;
- `/tmp/vuc-symbol-vector-original-flags-20261123/`;
- `/tmp/vuc-script-global-definition-order-20261123/`.

The independent strict historical candidate gate passed unchanged:
**211/211 accepted exact functions and 17,081/17,081 matched instruction
bytes**. The host VUC unit suite passed **207/207 tests** (including a
deliberate negative acceptance fixture).

The remaining near-exact registers require real additional source-unit
ownership or GCC `.24.greg` allocation evidence. The 13 remaining vector
bytes first diverge in GCC `.30.sched2`; repeating lexical method
permutations without another causal dependency is unlikely to help.
