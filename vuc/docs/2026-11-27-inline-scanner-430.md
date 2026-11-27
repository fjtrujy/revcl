# Inline scanner: 430 of 450 instruction bytes

`BindInlineAsm(ASTAsmStmt*, SymbolTable&)` at `0x08050d30` now reproduces
430/450 bytes with the January 25 and December 6 GCC 3.3.3 snapshots
configured with GAS. This is a partial checkpoint, not an exact closure.

The selected source is `vuc/probes/BindInlineAsmSharedTemporaryNov27.cpp`;
its manifest is `vuc/config/bind_inline_asm_shared_temporary_partial_nov27.json`.
The compile flags are `-O2 -frename-registers -fno-zero-initialized-in-bss`.
The strict matcher authenticates 22 relocations and the three-byte shared
`%s` literal. No matcher changes are required.

## Findings

- The preceding standalone word-helper checkpoint matched 391/450.
- Including a neighboring `GenInlineAsm` reconstruction before the binder
  recovered 422/450. This is a compilation-context hypothesis, not proof
  of original source ordering. The existing accepted exact generator
  remains unchanged; the neighboring generator in the probe is not promoted.
- Testing the mnemonic loop explicitly at its backedge recovered 423/450.
- Passing an `AsmVariable(wordPosition, entry)` temporary directly to
  `push_back`, rather than initializing a named aggregate, recovered the
  complete insertion sequence and increased the score to 430/450.
- Reconstructing the local scanner globals and static `GetNextWord` with
  authenticated relocation targets also attained 430/450, but did not close
  the remaining instruction differences.

## Remaining differences

All 20 mismatched bytes are inside the symbol lookup call setup, at
function-relative offsets `0xe2..0xf1`, `0xf5`, `0xf7`, `0x10b`, `0x10d`.
The original clears EBX before the `GetNextWord` call and loads the word
address into EDX after the call. The candidate instead hoists the word
address into EBX before the call and uses ECX for the zero argument.
The later `Find` boolean argument is zeroed in EDX rather than EAX.
The constructor, calls, vector insertion, loops and epilogue otherwise
match after the authenticated relocations are applied.

GCC RTL dumps show that register renaming and the second scheduler
produce the different call setup. The relevant dumps are under
`/tmp/vuc-agent37-rtl` in the historical build VM. Source-level lookup,
constructor, scanner, neighboring-function, and lifetime variations were
investigated without forcing hardware registers or altering the compiler.
Further work should target the register-renaming history of the preceding
basic blocks, not rewrite the already-matching vector insertion.

## Validation

Both GAS-configured snapshots independently reproduce 430/450. Both
17-candidate partial checkpoint suites pass with no regressions.
The project-wide exact count is unchanged at 283/298; selected partials
now match 3,268/29,196 bytes. Full executable equality remains unverified.
