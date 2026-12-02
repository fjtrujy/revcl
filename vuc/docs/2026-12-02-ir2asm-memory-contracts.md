# IR2Asm memory-expression contracts

Starting checkpoint: c7077327 (3841/7990 relocated general Assemble bytes).
The tests use the shared IR2Asm source, not a reduced standalone function,
with the same historical GCC 3.3.3 compiler and flags
`-O2 -frename-registers -fuse-cxa-atexit -ffunction-sections`.

## Independent MIPS evidence

The original PS2 Linux VUC archive, `ps2linux_vuc2004_1.zip` member `vuc`,
has SHA-256 `ecf9eb207eb2b1fbdc1569862287a41c02b157973cffc28653ad81c83c445857`.
Its named symbols include:

- `Assemble__FRCQ22IR8RegisterPQ22IR9Expr_DataR15InstructionList`
  at 0x00411ab8 (8216 bytes).
- `AssembleExprReg` at 0x00411000 (1664 bytes).
- Local `BCStr__Fi` at 0x00410b80 (488 bytes).

The installed PS2 cross-objdump disassembles BCStr as a signed-int mask
formatter returning the string pointer (the final load into v0 at 0x00410d48),
not an MLTempString returned by hidden destination. Its indexed memory path
(0x00413360 onward) checks the expression and constant-add pattern, captures
the actual fields, then generates and assembles the address. It constructs
the constant expression after the second temporary-name generation, initializing
its kind and vtable before retrieving the captured fields. The unindexed
fallback rechecks the memory kind. These are source-contract clues, not an
i386 instruction or exception-layout oracle: the MIPS compiler, argument
evaluation order and ABI differ.

## Selected pointer-return contract

ComponentSuffix now returns the backing text pointer with an int mask, and
its four call sites capture that pointer directly. This source-level change
increases the original-offset score to 3842/7990 without changing extent,
the 588-byte stack frame, 252 ordered direct calls, all 21 original LSDA bytes,
the 227-byte integer and 767-byte Float4 negation regions or either shared
continuation. All ten previously checked unit floors pass, including the
seven exact neighbors. The relocated body SHA-256 is
`8ba00cb748b754c91e4ef3ba49427b0be8efa67ab40243c2648d7e49640b1b9e`.
The archived period, Jan25 configured and Dec06 configured wrappers reproduce
that digest. The remaining general function has 4148 unmatched bytes.

## Diagnostic results

The initial 100 unindexed and 75 indexed ownership trials preserve the best
starting score but do not improve it. In particular, computing the unindexed
mask before GenTmp restores the original temporary/result slot direction
but usually expands the frame from 588 to 604 bytes. The original holds the
address-field pointer in EBX and the mask in EDI across GenTmp and the
string copy; a direct argument reconstruction instead spills the field
pointer, reusing EBX for the temporary string address. The original also
contains a separate memory-kind check, which a combined branch removes.

The 60 MIPS-contract variants independently confirm that pointer-return
component formatting is compatible with the original protected structure.
Putting the new constant expression directly into the recursive call with
reference parameters improves allocation ordering but shortens the function
to 7978 bytes with the original frame and ordered calls. Combining it with
direct unindexed temporary construction gives 7994 bytes, frame 588 and
252 ordered calls, but adds an allocation cleanup region and shifts the
original protected negation code. Neither is eligible for strict credit.

Some source alternatives reorder unchanged pooled strings. For diagnostic
comparisons we remap only the existing authenticated complete NUL-terminated
strings with unique original addresses from the baseline manifest. The
multiset of bytes must be identical and the original matcher must verify
all 885 literal bytes. The aligned literal section is unchanged. No new
addresses are inferred, no mismatch is waived and no scorer is modified.

A compilation-context experiment moving AssembleExprReg after the general
Assemble yields 1315/1315 for that previously wrong-length neighbor, with
all seven existing exact neighbors still exact. However, the general function
then has 7974 bytes and 250 ordered calls: GCC merges the indexed memory
conversion at original +0x6d8 and the floating literal construction at
+0xd7d. This is diagnostic only and does not replace the protected unit.
The original i386 global linked order is BroadcastMove, AssembleExprReg,
Assemble, AssembleModule. The source definition order and complete
compilation-unit options are not independently established.

The whole executable remains unlinked. These results do not imply an
overall byte-match percentage or an increase in the exact-function inventory.

## Function-call field ownership follow-up

Capturing `args`, `name`, then `info` in the final FunCall expression
(instead of `name`, `args`, `info`) changes GCC's allocation without changing
the expression or return semantics. Both pointer and reference capture
variants produce the same relocated digest. The reference version is retained.
This increases the strict general score from 3842 to 3851/7990 (4139 bytes
remaining). The relocated SHA-256 is
`bb2562631064d5278babcc141462179199c309cf6ef861487a0185fa43dc2039`.
The archived period, Jan25 configured and Dec06 configured compilers agree;
the exact frame, LSDA, ordered calls and both negation slices remain intact.
All ten IR2Asm floors, the period partial-checkpoint suite, and 269 host tests
pass. This is a source-ownership hypothesis supported by generated code,
not proof that the original source used these declarations.

The offset audit of the field-capture change shows 12 newly matching bytes
and three previously matching bytes lost, all in the final FunCall setup
at offsets 0x67..0x8c. The entire body from offset 0xa0 onward is unchanged.
The preceding component-helper change gained one matching byte at 0x6ab
and lost none. These are net original-offset scores, not newly exact slices.

## Channel-mask contract follow-up

A pointer-based `MemoryChannels(Type_Data *)` implementation with a switch
on the type kind preserves the original semantic cases and gives 3852/7990.
The equivalent signed and unsigned return variants agree in the period
compiler. Retain the unsigned return contract. The relocated digest is
`a343e7b7444829936fee4a49485274c09ffb8971e47776bf23ad748649bf5a32`.
The direct unindexed temporary alternative instead changes the frame and
extent and is not retained. The channel mask still needs to be evaluated
before GenTmp with the original target/result stack-slot reuse; this small
improvement does not resolve that larger mismatch.

The further composed-capture, branch-guard, mixed reference/pointer capture,
and channel-helper grids are diagnostic only. Source order and compiler
configuration hypotheses remain distinct from established original evidence.
The original i386 global order is known from the ELF symbols; the original
source definition order and complete compilation-unit options remain unknown.
All three historical compiler variants reproduce this digest, and the ten
shared-unit floors, partial-checkpoint suite (zero regression failures),
and 269 host tests pass.
