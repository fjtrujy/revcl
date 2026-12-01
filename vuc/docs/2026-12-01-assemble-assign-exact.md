# AssembleAssign — byte-exact closure

The original local function `_Z14AssembleAssignPN2IR9Stmt_DataER15InstructionList`
at `0x08054da0` is now reproduced in full by genuine GCC 3.3.3 output.
The accepted match-only owner is `vuc/src/AssembleAssignRecoveredOwner.cpp`,
with manifest `vuc/config/assemble_assign_exact_dec01.json`. It retains the
actual neighboring IR2Asm functions in their original order; these contextual
copies are not individually accepted through this manifest or linked into
one executable. The existing independent accepted owners remain authoritative.

| Verification | Result |
| --- | ---: |
| Original and candidate extent | 5110 |
| Strict original-offset matching bytes | 5110/5110 |
| Authenticated named relocations | 214 |
| Authenticated original literal bytes | 885 |
| Original stack frame | 408/408 |
| Original LSDA bytes | 34/34 |
| Exception ranges | 5/5 |
| Audited stack argument slots across 17 calls | 35/35 |
| Previously protected range `[307,873)` | 566/566 |
| Original symbol binding/type | LOCAL FUNC |

All three historical compiler variants (January 25 configured GAS 2.15,
December 6 configured GAS 2.15, and archived period GCC) produce the same
relocated function SHA-256:

```
c070536f6f0012602ebf144fc8fb533761b590bf4bc4cd9f626397c407190ae2
```

## Recovered contracts

The earlier 2458-byte protected checkpoint and 2722-byte scheduling diagnostic
are retained unchanged. The latter differed in six protected spill bytes.
Early indexed integer operand references recovered those bytes, but a
5105-byte intermediate was ineligible for strict scoring. Binding the actual
constant-expression receiver and applying the genuine copy constructor
produced a 5104-byte intermediate with the indexed integer temporary calls
at their original relative offsets. Repeated experiments established that
all three actual indexed-vector fields (type, base and RHS) must survive
both the constant clone and temporary generation as field references.
The two independently computed vector masks are evaluated before generation
of the temporary register, using the actual typed `Type_Data &` query.

The decisive unindexed integer match helper returns pointers to the three
actual matched fields. It validates the cast first, and preserves their
references across the expression assembler calls. The mask is obtained
from the left memory type while the suffix queries the retained type field.
This produces 5080/5110 bytes with the original frame, all 34 LSDA bytes,
all 566 protected instruction bytes, and exact original-offset bodies of
all four memory regions (boundaries 1446, 2119, 2994, 3616 and 4432).

Restoring the original neighboring IR2Asm compilation-unit context resolves
the 24 differing bytes in the `.equ` temporary-string scheduling region
`[280,304)`. The remaining six bytes `[971,977)` are recovered by the actual
two-field vector copy constructor: both channel and width are bound as
const unsigned references before assigning the fields, and the clone helper
retains its typed source reference. The result is 5110/5110 at the unchanged
`-O2 -frename-registers` flags, without inline assembly, artificial padding,
forced register allocation or altered scoring.

The original LSDA call-site rows (start, length, landing pad, action) are
`[307,436,0,0]`, `[774,5,5092,0]`, `[798,194,0,0]`,
`[1017,5,5092,0]`, `[1041,4069,0,0]`. The exact manifest retains the
structural guard from the protected checkpoint. The call-slot audit is a
linear disassembly check rather than a runtime equivalence proof.

## Acceptance

The source is in the match-only historical source list, not the native
linkable object target. The configured exact suite gains one function and
5110 bytes; the corresponding partial identity is removed from the selected
partial suite. There are now 285 source-exact function symbols and six
independently verified runtime symbols, 291 of 298 in total. Seven named
functions remain experimental. No whole-executable byte-match score is
available; the original linker layout and common translation units remain
necessary for a complete executable.

The source search recorded 1176 compilation attempts, 315 distinct relocated
code digests and 205 original-length comparisons. The three historical
compiler variants independently verified the final owner; the host tests
passed 262/262 and native tests passed 14/14.

The January 25 and December 6 configured exact suites each passed all 61
candidates, matching 64745/64745 bytes. Both remaining-partial
suites passed all 10 checkpoints, 9104/22502 strict bytes with no regressions.
The later [general assembler follow-up](2026-12-01-assemble-general-operand-followup.md)
raised that partial floor independently.
