# Expression reduction and function-call assembly — 2026-11-24

## AssembleFunCall — authenticated partial

Original symbol:
`_Z15AssembleFunCallRKN2IR11FunCallInfoERKNS_8RegisterERK12MLGameStringR11ASTNodeListIPNS_9Expr_DataEER15InstructionList`
at `0x080541b0`, size 919 bytes.

The provisional source reconstructs the two parameter assembly paths,
temporary register construction, list growth (initial capacity 16, doubling),
the optional output register, and formatted call emission. The original
register layout has an MLGameString followed by a channel-mask word. The
function-call information contains a byte flag followed by two 12-byte lists.
These layouts are provisional, not canonical shared headers.

The important source-level improvements are to inline the real list append,
use a reference-returning subscript operator, bind the argument reference
before constructing the temporary register, and bind the destination list
slot before assigning the assembled value. The slot reference, slot pointer
and post-increment forms produce the same 607-byte score. The selected
reference form with jump alignment 8 reproduces **607/919** original-offset
bytes, all 28 code relocations and 11 literal bytes (tmp, %s%s, space).
The remaining 312 differing bytes are not accepted.

| Experiment | Compilations | Result |
| --- | ---: | --- |
| List append inlining and parameter ownership | 48 | 760–901 bytes |
| Temporary and list lifetimes | 48 | 866–901 bytes |
| Returned register and subscript operator | 48 | 850–933 bytes |
| Internal jump and loop alignment | 48 | 898–936 bytes; closest 918/920 |
| Formatted call string lifetimes | 30 | 917/918/933 bytes |
| Destination slot ownership and actual branch likelihood | 30 | 607/919 authenticated |

The selected candidate is deliberately experimental:

```sh
/tmp/vuc-binutils215/g++-jan25-as215 -O2 -frename-registers -falign-jumps=8 \
    -c vuc/probes/AssembleFunCallPartialNov24.cpp -o /tmp/vuc-assemble-fun-call.o
python3 vuc/scripts/match_probe.py --object /tmp/vuc-assemble-fun-call.o \
    --config vuc/config/assemble_fun_call_partial_nov24.json
```

The six evaluate_assemble_fun_call_*_nov24.py scripts reproduce the
experiments, including the failed alternatives. Further work should compare
the exact original and candidate instruction blocks and recover the remaining
register allocation and branch-layout differences, not repeat this matrix.

## Canonize_Reduce(IR::Expr_Data*) — unverified size-only progress

Original symbol `_Z15Canonize_ReducePN2IR9Expr_DataE` at `0x0804f690`,
955 bytes. The source models recursive expression reduction, constant folding,
commutative swapping and conversion of constant-index register expressions
into named registers. The original references the ConstExpr_Data, Reg_Data
and UnOp_Data vtables; the probe manifests identify those actual objects
and the original error flag and literal strings.

The baseline is 927 bytes. Moving the argument index increment before the
recursive call reproduces the original push-register prologue and 0x4c
stack allocation in the appropriate variants. This is a useful compiler
clue: the historical GCC i386 prologue choice depends on estimated
execution frequency. The branch/constructor/lifetime investigations also
correct the channel-mask field to an unsigned word.

| Experiment | Compilations | Generated lengths |
| --- | ---: | --- |
| Initial constructor and branch variants | 80 | 903–934 |
| Loop and object lifetimes | 48 | 931–975 |
| Nested register and constructor layout | 48 | 919–959 |
| Final alignment controls on two source forms | 18 | 941–970; closest 954 |

The closest source is preserved separately in
`vuc/probes/CanonizeExprClosestNov24.cpp`:

```sh
/tmp/vuc-binutils215/g++-jan25-as215 -O2 -frename-registers \
    -falign-jumps=16 -falign-labels=4 -falign-loops=4 \
    -c vuc/probes/CanonizeExprClosestNov24.cpp -o /tmp/vuc-canonize-expr.o
```

The three evaluate_canonize_expr_*_nov24.py scripts reconstruct the main
experiment matrices. The final alignment controls use the two generated
sources n0-s0-f0-b1-a0.cpp and n1-s1-f0-b0-a0.cpp, jump alignment 16,
label alignments 1/2/4 and loop alignments 4/8/16. No variant reached the
original extent, so there is no authenticated partial score or manifest
promotion for the expression reducer. A 954-byte output is not 954
matching bytes.

## Scope

446 completed compilation controls (194 expression, 252 call assembly),
excluding the initial manual builds and corrected failed invocations.
Some equivalent source forms compile identically. No generated instructions,
binary patches, or artificial padding were used. No complete VUC executable
is claimed.

## Validation

The complete historical exact suite passes 213/213 functions and 18,352
accepted bytes. The partial suite passes with zero regressions: 33 authenticated
original-length partials matching 7,464/11,695 bytes, including the new 607-byte
checkpoint. Native CMake and all 14 CTest checks pass; 210 Python unit tests pass.
