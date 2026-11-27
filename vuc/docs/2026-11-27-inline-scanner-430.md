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

## Follow-up: compiler history and early word-buffer alias

The archived Debian compiler independently reproduces the selected
430/450-byte checkpoint with exactly the same 20 differing offsets,
22 authenticated relocations and 3 verified literal bytes. This rules
out a difference between the two configured snapshots and the archived
compiler for this particular candidate.

An additional source-level control introduces `const char *name = word`
immediately after obtaining `stmt->Text()`, before scanner initialization,
and passes that pointer as a third argument to the inlined `BindWord`
helper. The helper constructs `MLGameString(name, false)`. This produces
an original-size 450-byte body, with all bytes at offsets 226 through 257
matching, including both the word-scanning call and string constructor.
However, the overall score regresses to 387/450: the stack frame changes
from 0x4c to 0x3c, initialization scheduling changes, and the final lookup
setup still differs. The vector insertion sequence remains exact. Moving
that alias after the first buffer reset returns to the 430/450 shape.
Neither variant is a new exact closure.

GCC 3.3.3's `recog.c:peep2_find_free_register` retains a static
`search_ofs` across functions. It rotates the scratch-register search
starting point and resets it on failure. The i386 `TARGET_SPLIT_LONG_MOVES`
peepholes use this mechanism for immediate-to-memory stores. This is a
concrete explanation for why genuine neighboring source bodies can alter
register allocation even if the scanner itself is unchanged. The later
register-renaming and scheduling passes also matter. No compiler state
was altered to obtain a match.

The follow-up tested source-level aliases, helper parameters, constructor
forms, initialization ownership, actual neighboring function definitions,
and historical compiler flags. The best accepted score remains 430/450.
The partial `Canonize_FoldExpr` checkpoint likewise remains 203/410;
unequal-size diagnostic alignments are not strict matches. The local
trial scripts and recorded results are retained in `tmp/vuc-agent38/`.
No accepted source, manifest or exact-function count was changed.
