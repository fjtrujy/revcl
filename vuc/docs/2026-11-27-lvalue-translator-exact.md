# Lvalue translator exact closure — November 27, 2026

`Translate(ASTLValExpr*, unsigned int, int, Type const*)` at
`0x0806c8d0` now reproduces all **1351/1351 instruction bytes** with
both January 25 and December 6 GCC 3.3.3 snapshots configured against
GAS 2.15. The strict matcher authenticates 72 relocations and 20 shared
literal bytes, with no different instruction offsets. The previous
selected checkpoint was 119/1351.

## Recovery path

- The explicit invalid/default switch exit and reference-bound translated
  type/index temporaries recovered 802/1351 bytes.
- Reference-taking IR constructors with inline by-value register and
  indexed-register factories, called directly with translated operands,
  recovered 1271/1351 bytes in the isolated owner. The remaining
  differences were register allocation and scheduling, not missing paths.
- Preserving the neighboring statement, expression and module translator
  bodies in their recovered source order, with the lvalue translator
  between the expression and module translators, closed all remaining
  differences. Merely appending the same function to the shared owner
  did not close the match (1298/1351).

The selected source is `src/TranslateLValRecoveredOwner.cpp` and the
recipe is `config/translate_lval_exact_nov27.json`, with flags
`-O2 -frename-registers`. The exact candidate was independently rebuilt
from the formatted tracked source with both historical compilers. It is
retained as a match-only owner: overlapping translator bodies are not
newly accepted by this recipe and must be reconciled before final link.
No register constraints, instruction patches, synthetic padding, or
matcher changes were used.

## Additional partial gains

`BindInlineAsm(ASTAsmStmt*, SymbolTable&)` at `0x08050d30` advances
from 65/450 to **391/450**, with 22 authenticated relocations on both
configured snapshots. An inline word-binding helper and a bottom-tested
operand loop replace the prior branch-likelihood hypothesis. The selected
recipe uses `-O2 -frename-registers -fno-zero-initialized-in-bss` without
a special loop-alignment flag. 59 instruction bytes remain unmatched.

`Canonize_FoldExpr(IR::Expr_Data*)` at `0x080502c0` advances from
197/410 to **203/410**, with 20 authenticated relocations and 31 literal
bytes on both snapshots. The alternative switch explicitly shares the
invalid case with the default and retains the recursive right operand in
a separate local. Neither partial is claimed exact.

Local exploration scripts and reports are under `tmp/vuc-agent36/` and
`/tmp/vuc-agent36-*` in the historical build guest; the winning shared
owner was trial 9 of `translate-owner.py`, the scanner was trial 226 of
`inline-ref.py`, and folding was trial 160 of `fold-switch.py`.

## Inventory

277 source-exact functions (72,358 bytes), six independently verified
runtime bodies (234 bytes), 283/298 exact bodies overall (72,592 bytes),
nine selected partials (3,229/29,196 bytes) and six unresolved functions.
The total of exact and selected partial instruction matches increases by
1,564 bytes compared with the previous checkpoint. No complete linked ELF
or whole-binary match percentage is claimed.
