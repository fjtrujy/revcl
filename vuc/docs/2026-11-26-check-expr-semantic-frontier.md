# Expression checker semantic frontier

The provisional C++03 model in `probes/CheckASTExprFreshNov26.cpp`
reconstructs the five expression categories at 0x08063c60: binary,
unary, constant, lvalue and function call. It includes array arithmetic,
operator-class dispatch, the original diagnostic strings, type merging,
boolean comparisons and the conversion cases. The merge constructor
normalizes an unqualified float4 flag to 0x3c04 as observed in the
original branch at 0x08064a77.

The configured January 25 and December 6 GCC 3.3.3/GAS 2.15 snapshots
both emit 19027 bytes with -O2 -frename-registers, versus the original
19262. The earlier non-normalizing version emitted 19011 bytes. These
are extents, not matched byte counts. The switch targets still differ,
especially the default return. The source remains provisional; no
execution-equivalence claim is made.

Both compilers reproduce two local read-only tables exactly:

| Original address | Purpose | Verified bytes |
|---|---|---:|
| 0x08075eb4 | 14 binary operator names (12 pointers, 2 nulls) | 56 |
| 0x08075eec | 14 binary operator classifications | 56 |

The verifier authenticates numeric bytes and each string relocation
against the original ELF (not a copied address table). These 112 data
bytes are independent of the instruction inventory and existing parser
grammar and shared type-name tables. Reproduce using:

```sh
for c in jan25 dec06; do
    python3 vuc/scripts/probe_check_expr_semantics.py \
        --compiler /tmp/vuc-gcc333-$c-gas215-configured/g++-$c-gas215-configured
done
```

The initial compiled model matched the original counts for 160
MLTempString constructions, 128 appends, 28 signed and 28 unsigned
ostream insertions, five stack allocations, three recursive expression
checks, two lvalue checks, one list check, one actual-parameter check,
and one exception unwind. The original has 12 endl and 156 C-string
stream insertions; the first candidate has 11 and 155 respectively.
The missing diagnostic-tail distinction, type-return ownership and
switch layout remain the next source-level clues.

## Other unresolved controls

The completed previous combined assembler (144), operand field binding
(144), and normalization-before-fields (72) grids produced no accepted
extent. Further reusable-Type tests, enum/signed type layouts, captured
assignment patterns, and statement-checker suffix/return ownership
experiments did not produce a new authenticated instruction match.
The retained 6103-byte statement checker constructor candidate has
switch differences [0,0,0,0,0,-3,-4,0,-1,-1]. The 6119-byte alternative
still has different destinations. Do not repeatedly sweep those same
source shapes without new evidence.

The function inventory stays at 259 exact, 31 authenticated partials,
8 unresolved. All eight now have experimental C++ bodies.

### Statement checker result lifetime follow-up

`probes/CheckASTStmtResultOwnerNov26.cpp` moves the assignment's merged
Type into an explicit local whose lifetime begins before the left and right
operand checks. Both configured compiler snapshots emit 6103 bytes, with
switch differences [0,0,0,0,0,0,-1,0,-1,0] relative to the original.
Eight of ten destinations are now identical; the two remaining entries
are each one byte early. In the block case the capacity write uses the
five-byte accumulator store instead of the original six-byte register
store. The return case compensates with the opposite encoding choice.
The last case still shares an epilogue where the original decrements and
exits directly; its exception cleanup begins 16 bytes early. This candidate
is deliberately not admitted to the partial manifest. The extent and all
switch destinations must still pass the existing authentication rules.
