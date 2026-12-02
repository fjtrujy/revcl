# Shared memory temporary ownership: allocator evidence

Protected checkpoint: `1ee6e5308a4ab5f50c7ec592050a4c273aa75f75`.
The selected unit and all strict floors remain unchanged. The new
[diagnostic source patch](diagnostics/IR2Asm.memory-field-owner-dec02.patch)
is deliberately **not** an accepted reconstruction or a build target.
It can be applied to an isolated checkout of that checkpoint with
`git apply` and compiled using the common IR2Asm unit recipe.

## Original operand contracts

The i386 general Assemble begins at `0x08052200`. In its unindexed
memory path, the independent kind recheck is at `+0xad` (`cmp edx,1`),
with the false branch returning to `+0x3b`. The original retains the
address of `Mem_Data::type` in `-0x22c(ebp)` and the address of
`Mem_Data::address` in EBX. It evaluates the channel mask into EDI
before generating the temporary name. Its name, target register and
result slots are `-0x58`, `-0x38`, and `-0x68` respectively. The
three calls occur at `+0xed` (GenTmp), `+0xff` (string copy), and
`+0x126` (AssembleExprReg). EBX survives the first two calls; the
address field is dereferenced at `+0x116`, not loaded early. The
stack address of the name is rematerialized instead of being held
in another preserved register.

The MIPS original independently confirms the shared temporary contract.
The indexed path at `0x004133a0` and unindexed path at `0x00413754`
use the same stack slots sp+80, sp+64 and sp+48 for name, target and
result. Its GenTmp and copy precede evaluation of the mask, consistent
with a direct call argument expression under a different compiler ABI;
this is evidence against an explicitly precomputed mask as the original
source-level contract, not proof of a unique source spelling.

Do not conflate the two indexed constant factories. The general load
captures independent field addresses for the memory type, lhs,
constant type and constant expression (i386 slots `-0x20c`, `-0x210`,
`-0x214`, `-0x218`); the allocated object is saved at `-0x21c`.
The indexed scalar integer-cast path instead retains the whole constant
node (ESI at `0x08053662`) and reads its two fields after allocation
at `0x0805367b`. The MIPS original shows the same distinction at
`0x004133b4..0x004134b4` and `0x004126d4..0x00412764`.
The scalar unindexed cast retains the checked memory node and checked
type pointer independently (i386 `0x08053440..0x080534f0`, MIPS
`0x0041299c..0x00412a28`), reading the address after temporary construction
and the width after AssembleExprReg. A late reread of the type field is
therefore only an allocator diagnostic, not established original semantics.

## Why the direct temporary regresses

Direct construction in both general memory branches restores the mask
order and the target/result slot ownership, but the uncomplicated direct
variant compiles to 7644 bytes, a 572-byte frame and 248 calls. Historical
GCC `-da` dumps show 261 call instructions through postreload in both
protected and direct forms. The flow2 pass retains 252 in the protected
form and 248 in the direct form. In particular three formatted-register
conversions merge into one. Both forms already allocate the distinct
formatter slots `-0x130`, `-0x164`, `-0x198`; the direct form uses the
same EBX-based hard-register tail for each, allowing cross-jump merging.
Changing storage declarations alone is not the solution.

In the direct RTL dump, local pseudo 750 (temporary-name address) gets
EBX and pseudo 748 (destination address) gets ESI; mask pseudo 746 gets
EDI. The global address-field pseudo 743 spans two calls, but spills.
This is the opposite of the original EBX ownership. The existing
trace-only GCC diagnostic was independently checked against the untouched
Jan25 configured compiler: the complete objects for protected, direct,
and the earlier near seed compare identically with `cmp` under the two
compilers. Its global allocator traces show that the protected and near
forms evict local EBX allocations for pseudo 377 (scalar-memory receiver,
four uses across twenty insns and two calls; global density 16.5,
local density 10.510855683); the direct form has no such eviction.
Pseudo numbers are specific to those builds. This is nonlocal allocation
interaction, not an instruction in the original binary, and eviction
alone is not sufficient to recover the original general path.

## New field-owner diagnostic

The linked patch retains the separate-field constant factory and the
nested direct temporary form. In the scalar cast fallback it intentionally
uses the member directly instead of retaining the checked type pointer.
This is an experimental lifetime substitution; its semantics are not
accepted as the original. All three historical compilers independently
produce the same relocated digest:

```
ffc554a587171d675b4c67a74e581b6df046600d668dc1e7ec6c2b9743939134
```

| Property | Original | Protected | Field-owner diagnostic |
| --- | ---: | ---: | ---: |
| Function extent | 7990 | 7990 | 8006 |
| Stack frame | 588 | 588 | 588 |
| Ordered direct calls | 252 | 252 | 252 |
| Strict instruction bytes | 7990 | 3852 | Not eligible |
| LSDA | 21 bytes | Exact | Different |
| Placed integer and Float4 negations | Exact | Exact | Different |

The complete temporary setup is recovered locally: original
`[+0xdb,+0x12b)` and diagnostic `[+0xd6,+0x126)` are both 80 bytes.
After authentic relocation, 77 bytes agree; the only differences are
three PC-relative call displacement bytes caused by the uniform five-byte
shift. All 68 bytes outside the three four-byte call operands agree.
The call targets are identical and ordered. This includes the EDI mask,
EBX-held address-field reference, ESI target/result ownership and all
three shared stack slots. The diagnostic is missing the independent
five-byte kind recheck and other paths differ; it is **not** an original
position byte match. Local instruction subsequence comparison gives
28/36 before and through the first recursive call (branch displacements
normalized only for exploratory ranking). Neither this score nor the
shifted block is included in the strict project total.

The independent guard with the same lifetime hypothesis expands the
frame or reintroduces the address spill. A field-based mask alternative
can reach 31/36 local instructions, but has a 604-byte frame and an extra
call, so it is weaker on the protected invariants. Correct checked-node
and checked-type scalar captures are separately tested and do not yet
retain the recovered general temporary sequence. The next step is to
reconcile these ownership contracts within the same full compilation
unit without forced registers, inline assembly, added padding, modified
compiler code generation or a weakened comparator.

### Guard-sensitive global allocation

The trace-only GCC build reproduces the normal Jan25 configured objects byte for byte. In the nested diagnostic, the address-field pseudo (738) has two references across 24 instructions and crosses two calls. Its global density of 23.666666667 exceeds local EBX density 10.553001277, and the global allocator evicts local EBX occupants for it. With the independent kind recheck, the corresponding address-field pseudo is 739 (not 738), with the same reference count, instruction span and call count. The allocator instead evicts local EBX occupants for an unrelated integer-negation allocation pseudo (250). Thus the guard changes global allocation decisions even without changing the address pseudo's measured live span. This is diagnostic evidence from reconstructed sources, not a trace of the original compiler invocation. Further work should recover the original control-flow and operand ownership together, rather than force a hard register or change compiler passes.
