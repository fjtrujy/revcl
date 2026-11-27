# Unresolved statement checker: instruction-region evidence

`Check(ASTStmt*)` at 0x08062470 has a 6119-byte source candidate in
`vuc/probes/CheckASTStmtDispatchOwnerNov26.cpp`. The existing whole-function
acceptance gate still rejects it: the ten switch destinations differ by
`[0,0,0,0,0,0,-1,0,-1,0]` bytes. No new protected partial or exact function
has been added.

This round separately authenticated complete instructions at identical
original offsets, using real named symbols, PLT entries and unique referenced
literal contents. The existing named-data comparator independently verifies
all 28 bytes (seven relocations) of the shared Type name table. The indirect
switch instruction is excluded in full, because its referenced table is not
identical. The diagnostic is not imported by the acceptance suite and does
not change its rules. It establishes local instruction equality, not semantic
or control-flow equivalence of the entire function.

Fresh builds using each configured January 25 and December 6 GCC 3.3.3/GAS
2.15 toolchain with `-O2 -frename-registers` reproduce the same results:

- Candidate extent 6119 bytes, identical to the original extent.
- 360 function relocations processed, including the excluded dispatch reference.
- 3121 bytes in complete matching instructions at their original offsets.
- Longest contiguous matching range: offsets [269,937), 668 bytes.
- Further matching ranges: [2282,2589), [2705,3012), [5152,5459),
  [5884,6119), [49,260), [1015,1168).
- Original type-name table: 28/28 bytes, seven resolved relocations.

The first mismatched switch destination is one byte early because the
candidate uses the shorter EAX absolute-store encoding in the block-check
path. The declaration-check path also introduces a one-byte difference;
other paths compensate so that the complete extent is unchanged. The
remaining work is to reproduce the actual register-lifetime/ownership
choices, not add padding or ignore the table mismatch.

## Trial ledger

331 recorded rows, including interrupted grids and duplicate emissions.
Local harnesses and JSON reports are preserved under `tmp/vuc-agent41/`.

| Experiment | Recorded rows |
| --- | ---: |
| Statement stack and allocation ownership | 41 |
| Statement independent switch-case ordering | 66 |
| Statement null/default guard ownership | 31 |
| Float4 shared binder context | 50 |
| Float4 reference-taking component mask | 18 |
| Float4 family-separated constructor ownership | 39 |
| Integer assembler constructor/reference contracts | 26 |
| Float4 assembler constructor/reference contracts | 40 |
| Historical compiler pass controls | 20 |

A family-separated `AddFloat4Members` candidate emits 4539 bytes (target
4538) in a shared binder owner with `-fno-gcse`; its prologue is wrong
and its verified prefix is only four bytes. This is a length experiment,
not an improvement over the 284-byte prefix documented previously. The
integer and float4 binary assembler candidates did not pass the equal-extent
gate. The parser and expression checker were not targeted this round.

Local diagnostic verifier: `tmp/vuc-agent41/verify-stmt-regions.py`.
Rebuild evidence: `tmp/vuc-agent41/results/stmt-regions.txt`.
All round-specific compilation jobs were stopped. No artificial padding,
register constraints, inline assembly, compiler modification or matcher
relaxation was used. Inventory remains 283 exact (277 source + six runtime),
nine partials and six unresolved functions. The 3121 instruction-region
bytes are not included in the protected totals.
