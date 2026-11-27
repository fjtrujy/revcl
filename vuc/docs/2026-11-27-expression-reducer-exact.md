# Expression reducer exact closure — November 27, 2026

`Canonize_Reduce(IR::Expr_Data*)` at `0x0804f690` is now 955/955
instruction bytes on both the January 25 and December 6 historical GCC
3.3.3 snapshots configured against GAS 2.15. Both validate 50 relocation
sites and 221 literal bytes. The previous selected floor was 693/955.

The recovered shared owner is `src/CanonizeReduceRecoveredOwner.cpp`.
The successful changes relative to the preceding partial are:

- Use a positive indirect-register constant-index guard and fall through
  to the common unchanged-expression return when the index is not constant.
- Construct each copied `ConstExpr_Data` in a separate statement before
  calling `Canonize_TryReduceExpr`. This restores the original exception
  cleanup and the signed/unsigned reduction block alignment (799/955).
- Let the memory-expression arm fall through to the common return after
  reducing its address, eliminating a redundant register move and
  restoring the following blocks and branch displacements.

The historical flags are `-O2 -frename-registers -finline-functions
-fuse-cxa-atexit -falign-jumps=8`. The original-size candidate passed the
unmodified strict matcher with no differing offsets. No inline assembly,
manual instruction bytes or synthetic padding were added. The overlapping
canonicalization definitions are genuine source context, but the owner
remains match-only until the full translation unit is reconciled.

`BindInlineAsm` also improves from 44/450 to 65/450 (22 relocation sites)
on both compiler snapshots by modeling operand-loop branch frequency
with `__builtin_expect`. This is a partial compiler-behavior hypothesis,
not evidence for the original source spelling. File-local scanner-owner,
fold-expression constructor/local lifetime and binder switch/diagnostic
experiments did not close another function. Trial scripts and captured
results are retained locally under `tmp/vuc-agent34/`.

The reducer has been promoted into the configured exact manifest; the
previous selected partial floor is removed as superseded, not lowered.
The inventory is 275 source-exact functions (70,096 bytes), six runtime
bodies (234 bytes), 281/298 total exact, 11 selected partials
(3,477/31,458 bytes), and six unresolved functions. No whole-executable
match is claimed.
