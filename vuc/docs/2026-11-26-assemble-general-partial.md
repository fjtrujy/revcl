# General expression assembler — authenticated partial

The original `Assemble(IR::Register const&, IR::Expr_Data*, InstructionList&)`
at 0x08052200 is now classified as EXPERIMENTAL rather than UNRESOLVED.

| Check | Result |
| --- | ---: |
| Original and candidate symbol extent | 7990 |
| Exact instruction bytes at original offsets | 660 |
| Named relocations resolved | 436 |
| Verified original literal bytes | 410 |
| Jan 25 / Dec 06 GCC 3.3.3 configured builds | Identical scores |

Source: `vuc/probes/AssembleExprGeneralCopyOwnerNov26.cpp`.
Manifest: `vuc/config/assemble_expr_general_copy_owner_partial_nov26.json`.
Flags: `-O2 -frename-registers -falign-jumps=2`.

The original disassembly and independently generated decompiler evidence
establish the unary negation and cast paths, integer memory loads, constant
literal and constant-expression handling, register references, vector memory
loads, and function-call dispatch. The selected candidate separates the
constant expression pattern checks and explicitly copies the expression base
when reconstructing ConstExpr_Data. All literal targets are recovered from
references within the original function. Vtable references are checked
against their original named symbols. This is genuine compiler output, not
binary padding, inline assembly or a relaxed comparison.

The source is provisional: repeated float-constant emission and some
register lifetimes still differ, and the compiled call counts are not yet
identical to the original. This is not a claim of full semantic equivalence
or a runnable VUC. The whole function has the original extent; the byte
score measures strict positional equality after relocation.

The preceding independent-return/constructor, operand-reference, branch
shape and compiler-flag sweeps failed to authenticate the body. The
selected explicit base-copy and flat-pattern reconstruction changes the
compiler's generated extent without changing the underlying IR copy
operation. The previous 7988-byte candidate was not eligible for scoring.

The total inventory becomes 259 exact bodies (including six runtime
bodies), 30 authenticated partials and nine unresolved symbols. No prior
partial score has been optimized.
