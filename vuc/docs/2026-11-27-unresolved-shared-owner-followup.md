# November 27 — unresolved-function shared ownership follow-up

No new authenticated partial or exact function. The protected inventory
remains 262 source-exact functions, six runtime-exact bodies, 24 partials
and six unresolved. No matcher or production source changes.

## Statement checker

The 6119-byte Check(ASTStmt*) candidate still has two one-byte-early
switch targets (relative offsets 0xcbe and 0x164d instead of 0xcbf
and 0x164e). The other eight destinations agree. In the block case
the original reloads the stack capacity from ebp-0x174 into EDX and
stores it through a six-byte absolute store. The candidate selects EAX
and its five-byte absolute store. The relevant pre-rename chain in
BB245 (UIDs 6543 and 2619) uses ECX; the renamer selects EAX.
The original block also uses EDX for the node, ESI for the list and
EDI for the diagnostic-stack entries, unlike the candidate.

Real preceding parameter-list and function-call checker definitions
do not resolve these two destinations. With -finline-functions the
out-of-line function-call checker emits its original 118-byte extent
while its body is inlined into the statement checker. This is an
extent observation, not an independent exact-byte claim.
Four const type-name-table variants place the jump table after a
28-byte string-pointer table; manual relocation inspection confirms
the same two mismatches. Replacing case -1 with default omits a switch
entry and cannot qualify. Case order, stack Pop return contracts,
independent case ownership and scope variants did not close the gap.

RTL evidence: /tmp/vuc-check-stmt-rtl-agent6/. Next investigate the
actual stack capacity/store and node/list lifetime at BB245, rather
than more equivalent case order or Pop spellings.

## Float4 member initializer

Combining the recovered binder bodies, import binder and initializer
in their original order, with the explicit empty string destructor
hypothesis, produces a 4305-byte candidate with the same 284-byte
diagnostic prefix as the previous allocation-first probe. The prefix
ignores relocation fields and is not authenticated byte credit.
The old 4536-byte candidate remains closer in size but has the wrong
allocation/name order.

The original retains normalization comparisons in thirteen middle
entries. The allocation-first probe's early RTL includes the compares,
but by .09.cse the first compare (insn 69) no longer controls a
conditional branch, and .11.gcse records the constant comparison.
The genuine normalization comparison has disappeared by .19.combine;
the later compare-to-four pattern is from vector destruction, not Type
normalization. Do not attribute this to post-reload register allocation.
See /tmp/vuc-float4-type-rtl-agent6/. Next reconstruct the genuine
constructor/alias lifetime that prevents early constant propagation.

## Binary assemblers

The integer model still emits 7587/7588 bytes with
-O2 -frename-registers -falign-jumps=4. Extents are not scores.
A real combined float4/integer assembler unit emits 9255 bytes for
float4 with -falign-jumps=8, still short of 9258. The integer extent in
that configuration is 7642 or 7567 depending on the ownership model.
The empty MLGameString destructor hypothesis increases the integer
extent rather than closing its gap.

The integer original/candidate external call counts show a concrete
shared-tail frontier: MLGameString copy 32/35, Add 22/27, c_str 77/80,
AddL 3/5. GenTmp (37), GenLabel (14), AssembleExprReg (22), Assemble (9),
allocations (16), MLTempString (13) and AddB (4) agree. The original
comparison emitter joins a common Add at 0x08058fab and a later
logical tail at 0x08058dc9. Equality paths also share emission tails.
Recover those real source-level shared lifetimes before further
register-copy and alignment grids.

## Trial ledger

208 recorded rows (205 successful compiles, three rejected compiles;
includes interrupted grids and duplicate emissions). Local harnesses:
tmp/vuc_*_agent6.py; oracle reports: /tmp/vuc-*-agent6/results.json.

| Experiment | Recorded rows |
| --- | ---: |
| Adjacent real binary assembler unit | 22 |
| Binary assembler string lifetime | 16 |
| Statement checker predecessor unit | 41 |
| Float4 member binder predecessor unit | 31 |
| Integer assembler register contract | 33 |
| Statement checker call emission | 11 |
| Statement checker case order | 15 |
| Statement checker independent case owner | 11 |
| Statement checker stack scope contract | 28 |

The two largest unresolved functions, script_parse and Check(ASTExpr*),
were not recompiled in this round. Their previous provisional extents
are 14922 and 19027 bytes respectively (originals 14922 and 19262);
the parser still has only 2/90 correct reduction destinations.

No artificial padding, forced registers, inline assembly, compiler
modifications or relaxed comparison rules were used. All experiments
from this round were stopped before returning.
