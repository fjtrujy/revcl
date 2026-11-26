# Assembly output emission exact and lvalue binder improvement

`AsmOutput_Emit(InstructionList&)` (0x08049e70) is byte-exact on both
GAS-configured GCC 3.3.3 snapshots, using -O2 -frename-registers.
The previous selected candidate was 2160/2168. The new recovered owner
preserves the original stream lifetimes, write-protection check and
source-comment / export-mode control flow. Its genuine neighboring
instruction printer retains the three token-search results as
`const char *` values instead of immediately converting them to bool.
That source-level ownership changes the compiler's exception-path register
and store choices in the emission function; all eight differences vanish.

| Function | Original | Previous | Current | Relocations | Literals |
| --- | ---: | ---: | ---: | ---: | ---: |
| AsmOutput_Emit | 2168 | 2160 | 2168 | 128 | 412 |
| Bind(ASTLValExpr*, SymbolTable&) | 911 | 449 | 461 | 61 | 28 |

The new exact historical owner is `src/AsmOutputEmitRecoveredOwner.cpp`.
It is intentionally excluded from the native object library because it
duplicates other independently accepted AsmOutput functions. Its neighboring
printer compiles to 366 bytes rather than the original 382; the independently
protected 347/382 printer checkpoint is unchanged. This is not a complete
exact AsmOutput source unit.

The lvalue binder uses the same diagnostic stack Size()/operator[] contract
as the exact call and statement binders. Both legacy GCC snapshots verify
461/911. The old model used the direct fields and folded the index into
a displacement. The source remains an experimental partial: the main
remaining mismatch is the mov-based register-saving prologue versus the
original push-based one, which shifts much of the first half of the body.
The protected source is `probes/BindASTLValAccessNov26.cpp`.

No changes to the matcher, toolchain, forced registers, inline assembly,
padding, or binary substitution were used.

## Completed source trials

These are completed cases, not necessarily distinct code sequences.
Guest results are retained in the corresponding /tmp/vuc-... directories;
drivers are local scratch files under tmp/. Some grids were stopped.

| Driver | Cases | Result |
| --- | ---: | --- |
| vuc_accessors_batch_nov26o.py | 12 | Bind lvalue 461/911; Check lvalue unchanged |
| vuc_bind_lval_prologue_nov26o.py | 45 | 461/911; push-prologue cases at most 448/911 |
| vuc_script_error_literal_owner_nov26o.py | 58 | 155/161 unchanged |
| vuc_translate_decl_stmt_owner_nov26o.py | 24 | 1164/1170 unchanged |
| vuc_asmoutput_classification_owner_nov26p.py | 7 inspected | Emit 2168/2168 |
| vuc_bind_lval_scope_probability_nov26p.py | 64 | 461/911 unchanged |
| vuc_asmoutput_mixed_predicates_nov26p.py | 32 | Printer remains 347/382 |
| vuc_script_error_lexer_owner_nov26p.py | 8 | Wrong extent (174); two invalid duplicate declarations |
| vuc_script_error_lexer_owner_fixed_nov26p.py | 4 | 155/161 unchanged after correcting alignment and declarations |

The pointer-retaining classification is an independently verified source
hypothesis for the Emit owner, not evidence that the original printer
itself used those exact declarations.

Inventory: 255 exact source functions (44,264 instruction bytes),
six exact runtime bodies (234 bytes), 31 authenticated partials
(24,995/57,290), six unresolved symbols. Total 261/298 exact bodies
(87.58%). The whole executable remains unlinked.

The full January and December configured exact suites (41/41 each, 24,953 bytes),
legacy and configured partial checkpoint suites, all 225 unit tests and
the native CMake object build passed. Both compiler snapshots individually
verify the new Emit and lvalue binder sources.
