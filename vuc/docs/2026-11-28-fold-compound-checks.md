# November 28: compound fold checks and scanner allocation experiments

`Canonize_FoldExpr` (0x080502c0) improves from 203/410 to 219/410
original-offset instruction bytes. The new provisional source is
`vuc/probes/CanonizeFoldCompoundChecksNov28.cpp`. Separating the folded
right operand assignment, combining the left-literal/right-constant tests,
and retaining base expression pointers for the allocated literals changes
the register and branch schedule. Both configured GCC 3.3.3 snapshots
reproduce 219 bytes at the existing optimization settings. The explicit
case-zero dispatch still generates a redundant comparison absent from the
original; this remains a byte-count improvement rather than exact closure.
The earlier probe remains available for comparison.

`BindInlineAsm` remains 430/450. Reconstructing the generator alongside the
scanner, changing owner order, class and temporary lifetimes, and varying
the actual scanner and symbol lookup helpers did not close the final 20
bytes. An early word-buffer alias recovers the first lookup setup but
changes the prologue and the second lookup setup. GCC's per-function
register renaming and persistent peephole scratch-register selection are
relevant to the mismatch. No compiler modification or artificial register
constraint was used. Some shared-unit variants reproduce the generator
exactly but reduce scanner coverage; these do not replace accepted bodies.

The local experimental scripts and 863 recorded trials are preserved in
`tmp/vuc-agent39/` (including stopped searches and rejected candidates).
No exact function was added. The exact inventory remains 283/298 bodies;
selected authenticated partials now account for 3,284/29,196 bytes.
The original executable remains unreconstructed as a complete linked ELF.
