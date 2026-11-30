# November 30: statement assembler byte-exact closure

`Assemble(IR::Stmt_Data*, InstructionList&)` at 0x08054720 now reproduces
1654/1654 bytes on the January and December GAS-configured GCC snapshots
and the archived period frontend. The accepted recipe is
`config/assemble_stmt_exact_nov30.json`, using
`src/AssembleStmtRecoveredOwner.cpp` and `-O2 -frename-registers`.
All 83 relocations and 173 compilation-unit literal bytes authenticate.
Both original padding regions (19 bytes total) match. The previous
protected floor was 1448/1654. No matcher changes were made.

## Argument scheduling and the winning source shape

The strongest previous diagnostic had 1655 bytes and 1566 mapped
non-padding bytes. Historical RTL dumps in `/tmp/vuc-nov30-asmstmt7/rtl/`
showed that Do reused one stack-address pseudo (146) for GenTmp and the
string copy, whereas the original recalculated GenTmp's address in EAX
while retaining EBX for the copy. Runtime If cached the condition too
early, and reloaded the target address instead of keeping it live.

A read-only local ranking of 238 distinct previously generated bodies
isolated the straight-line call preparation from AddLineComment through
Assemble or AssembleExprReg. It compares complete instruction encodings
and resolved direct call targets, without changing the strict matcher.
The original Do window is 80 bytes; the runtime If window is 127 bytes.
Earlier `strict-branch-order` trial 7 (`tmp/vuc-agent81/results/`) matched
all 127 runtime If bytes at their original offsets, and indeed the entire
336-byte runtime If arm, despite a 1394/1654 whole-function score.
It used the following genuine source structure:

- An unlikely constant-expression guard with an early return.
- Narrow scopes for the constant and runtime If destination/result objects.
- Direct temporary construction passed to AssembleExprReg, with its
  result bound to a const Register reference.

The final merge combines this If structure with a genuine Do helper:

```cpp
static inline __attribute__((always_inline)) IR::Register AssembleDoCondition(
    IR::Expr_Data *const &expr, InstructionList &out)
{
    using namespace IR;
    const Register &target=Register(InstructionList::GenTmp("tmp"),0);
    Register result=Assemble(target,expr,out);
    return result;
}
```

The caller binds `AssembleDoCondition(s->condition.Get(),out)` to a const
Register reference. The pointer reference is the actual condition field,
not an artificial lifetime or stack object. This lets GCC reproduce the
original argument stores, address calculations, and shared return slots.
Winning trial `if-exact-merge/11` has shape `[8,1,2,0,0,0]`. All three
compilers reproduce its full instruction stream at the permanent source
path. No source-spelling or original class-name claim is made.

The genuine preceding Fragment assembler is needed for compilation-unit
context. In the combined object it verifies 447/457 bytes on all three
compilers, so its independent 457-byte exact recipe remains protected.
The new source is historical match-only and must not be linked together
with overlapping owners. The original statement FDE has a null LSDA
pointer; each candidate lacks LSDA augmentation and reproduces all
normalized decoded unwind rules (relative PC advances and saved registers).
Raw linked `.eh_frame` bytes are not claimed exact.

## Experiment ledger

689 generated source/flag trials across ten families, including rejected
extents, failed compilations and repeated emitted code; 226 strict
comparisons completed. Local generators and results are in
`tmp/vuc-agent84/` and `tmp/vuc-agent84/results/`.

| Family | Trials | Strict comparisons |
| --- | ---: | ---: |
| aggregate-owners | 82 | 0 |
| argument-receiver | 104 | 48 |
| ctor-address | 64 | 35 |
| if-exact-merge | 12 | 9 |
| if-shape-controls | 54 | 27 |
| inlined-branch-owner | 96 | 27 |
| label-owner | 59 | 0 |
| parameter-contract | 104 | 39 |
| real-owners | 30 | 21 |
| temporary-constructor | 84 | 20 |
| **Total** | **689** | **226** |

No forced registers, inline assembly, artificial padding, dummy locals,
binary patching or matcher relaxation was used. Older statement probes
and manifests remain as research history. Exact inventory is now
282 source functions (82306 bytes) plus six runtime bodies (234 bytes),
288/298 total exact bodies. Five strict partials remain, matching
2580/25367 bytes, and five size-independent region experiments remain.
No whole linked ELF score exists.

## Validation

Both complete GAS-configured exact suites pass 58/58 functions,
52542/52542 bytes. Both configured partial suites pass 13/13 experiments,
10821/34705 original-offset bytes, zero unverified candidates and zero
regressions. All 253 unit tests pass. The new function is independently
verified with the archived compiler as well; the complete legacy and
archived suites were not rerun. The accepted recipe retains historical
match-only ownership pending compilation-unit consolidation.
