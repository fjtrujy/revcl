# General assembler: captured operand and return ownership

Follow-up to `AssembleExprGeneralMemoryOwnershipDec01.cpp` for the general
`Assemble(IR::Register const&, IR::Expr_Data*, InstructionList&)` at
`0x08052200`. Preserve the original function extent (7990) and frame (588)
for selected strict partials. Do not equate heuristic ordered instruction
mapping with original-offset byte matching.

## Selected strict checkpoint

`AssembleExprGeneralCapturedOwnershipDec01.cpp` increases the authenticated
strict score from 720 to **1008/7990** (+288), with 441 named relocations and
410 verified literal bytes. The cleanup pad is at its original offset 7972.
The original 252 ordered direct calls are retained with one excess string
copy, versus two in the starting memory-ownership diagnostic. The exception
table is not exact: 16/21 bytes agree. This is a partial, not exact acceptance.

Changes use ordinary C++ operand and result ownership: capture the integer
negation child before allocation; group unary opcode matches; share the
actual fallback target and recursive result paths; bind the mtir temporary
by const reference; construct floating literal register names directly;
retain the initial memory type pointer separately from the live type field;
and evaluate memory text/component operands before formatting. These choices
are reconstruction hypotheses, not a proof of full semantic equivalence.
The earlier selected fallback and memory diagnostic remain available.

All three historical wrappers (January 25, December 6, archived period)
reproduce the selected relocated body SHA-256:

```
fc336b9e6fba2f2bdb4fb9b9b870ee351cf9e6826565826cf29bce8a3ba27a0a
```

## Independently reproduced alternatives

Each suffix below refers to `AssembleExprGeneral<Suffix>Dec01.cpp` and its
own manifest. All have frame 588 and one excess ordered call, except the
starting MemoryOwnership diagnostic which has two. All three new alternatives
were reproduced on all three historical wrappers. None replaces the selected
strict checkpoint. The ordered mapping excludes alignment NOPs and rejects
mapped transfers with differing destinations; it is a diagnostic heuristic.

| Suffix | Extent | Strict bytes | Mapped bytes | LSDA bytes | Negation extent |
| --- | ---: | ---: | ---: | ---: | ---: |
| MemoryOwnership | 8100 | ineligible | 5283 | 12/21 | 241 |
| GroupedOwnership | 8052 | ineligible | 5616 | 13/21 | 241 |
| NegationExtent | 7984 | ineligible | 4777 | 16/21 | 227 |
| SharedRecursive | 7990 | 627 | 5296 | 15/21 | 220 |
| CapturedOwnership | 7990 | 1008 | 4517 | 16/21 | 231 |
| Original | 7990 | 7990 | — | 21/21 | 227 |

SHA-256 of relocated alternatives, in the same order excluding the starting
and selected probes:

```
2027575a2fec7c5f920601967ea2b2b6abfa682899c2573efef816534b82f471
01b5e494344f8c969c29912a6b7f7e6446cbfdf8b2ed871495b6fb67bad29b25
1a9adfe6e58ec1b0a91e45eaa21c34413549c9f72d924c92a52518d0b6578ef8
```

## Remaining structural mismatches

Original exception rows: `[76,6137,0,0]`, `[6241,5,7972,0]`,
`[6262,1728,0,0]`. Selected rows: `[76,6154,0,0]`, `[6255,5,7972,0]`,
`[6270,1720,0,0]`. The protected constructor is 14 bytes late; the original
pre/post protected-call gaps of 28/16 bytes are 25/10 in this candidate.
NegationExtent instead has protected constructor 6244 and pad 7966;
its negation region has the original total extent, not the original bytes.

The original unary dispatch groups opcodes 3/4/2 and 2/1/0. Shared target
return eliminates the excess copy after mtir. The remaining excess copy
belongs to the unindexed `lq` result: direct formatter conversion eliminates
that copy but also causes GCC to merge two originally distinct memory
formatter/conversion tails, with further call mismatches and often frame
604. Preserve the genuine distinct result lifetimes rather than disabling
cross-jumping. The original unindexed type field is spilled at -0x22c and
its address field is held in EBX across temporary generation. Its suffix
text survives the target `c_str` call. The original indexed memory branch
has independent temporary slots. This is the next ownership boundary.

For negation the original first Int allocation is held in EBX, the Sub
node is spilled at -0x1c4, and the second Int at -0x1c8. Candidate allocation
ordering still differs. Typed field-match helpers can recover those spill
relationships and improve local mapping (177/227 in one exploratory variant),
but that variant changes the global frame to 572 and introduces additional
call mismatches. Do not select it. Named mtir temporary and checked constant
receiver capture give the NegationExtent alternative above. The original
shared recursive continuation is preserved in SharedRecursive and the
selected CapturedOwnership source.

No instruction padding, forced registers, inline assembly, production
source changes, or strict comparator changes were introduced. The exact
assignment owner remains unchanged. Trial drivers and raw measurements are
local under `tmp/vuc-agent104/` and the Linux oracle's
`/tmp/vuc-dec01-general/agent104-*` directories.

## Validation

Both configured partial suites pass 10/10 with 9452/22502 original-offset
bytes, no unverified entries, and no regression failures. The host Python
suite passes 263/263 and the native CTest suite passes 14/14. The exact
assignment owner is independently rechecked with the January 25 wrapper.
The current selected strict inventory is 1211/13164 across two unfinished
functions; all 291 previously exact bodies remain unchanged.
