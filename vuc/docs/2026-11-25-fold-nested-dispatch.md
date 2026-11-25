# November 25: fold-expression nested dispatch checkpoint

Both configured historical GCC 3.3.3 snapshots reproduce
Canonize_FoldExpr at 0x080502c0 with 191/410 original-offset
matching bytes, 20 authenticated relocations and 31 verified
literal bytes under -O2 -frename-registers -falign-jumps=8.
The previous legacy checkpoint was 72/410. The new source
uses nested type tests, a shared invalid-operand diagnostic,
live left/right operand references and a single base-kind
constructor initialization. This is a partial source hypothesis,
not exact acceptance or a finalized IR ABI. The original body
keeps the right expression in EBX while the new candidate spills
it to the frame; the first literal copy and subsequent allocation
and return scheduling still differ.

Negative controls in this round: script_error stream numeric
insertion and diagnostic expression variants retain 155/161.
Type stream reader constructor, copy assignment and neighboring
iterator ownership variants did not improve 264/369. Fold
literal-reference, rotate-style operand-reference and inline
case-helper experiments inspected before stopping did not
improve the selected 191/410 candidate. The incomplete sweeps
were stopped; no exhaustive search is claimed. The previous
accepted exact manifests were not modified.

Inventory: 249 exact (34,570 instruction bytes), 22 partials
(13,250/18,335 bytes), 27 unresolved. No new exact function
in this round. Whole executable remains unavailable.
