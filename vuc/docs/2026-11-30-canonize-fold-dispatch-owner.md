# Canonize_FoldExpr: recover the shifted literal, binary and EH tail

## Result (diagnostic only)

The protected 227/410 original-offset partial remains unchanged. This round found a 420-byte source hypothesis, down from the earlier 429-byte structural control. The new probe is `vuc/probes/CanonizeFoldDispatchOwnerNov30.cpp` (dispatch-cases trial 36, shape `[36,4,1,0,0]`). Compile with `-O2 -frename-registers -finline-functions -falign-jumps=1`. Both Jan25 and Dec06 GAS-configured compilers independently emit 420 bytes with all 20 instruction relocations and the 31-byte error literal authenticated. The strict matcher rejects the extent, as intended.

The hypothesis uses signed expression kind and explicit invalid child cases 2 and 6 alongside default, before cases 5 and 7, and the same genuine `LiteralCopy` object from the previous control. It does not imply these explicit cases or exact declarations were present in the original source. No assembly, forced registers, artificial padding or altered acceptance checks.

## Independently audited instruction equivalence

The 429-byte control has the original binary arm at candidate `+0xaf` vs original `+0xaa`. Comparing the 217-byte arm after authenticating the relocation targets yields 53 instructions, 40 identical instruction encodings (147 bytes) and 13 equal direct control-transfer targets (70 instruction bytes). No other differences in that mapped arm.

The new 420-byte control has the original literal arm at candidate `+0x5d` vs original `+0x53`. The binary arm starts at candidate `+0xb4` vs original `+0xaa`. The shared cleanup begins at candidate `+0x18d` vs original `+0x183`. All three regions have the same uniform +10 offset. Comparing the complete original tail `+0x53..+0x19a` (327 bytes) with candidate `+0x5d..+0x1a4` gives 80 instructions: 61 identical instruction encodings after relocation (230 bytes) and 19 relative transfers (97 instruction bytes) with independently checked equivalent destinations. No remaining instruction-level discrepancies in the mapped tail. Both configured compilers reproduce this diagnostic with full headers, including the reformatted committed source.

These are **shifted-region diagnostics**, not original-offset matching bytes or proof of full semantic equivalence. The diagnostic reads the original and compiler object, checks actual instruction boundaries, resolves the existing manifest's relocations, compares opcode/operand encodings and independently computes direct transfer destinations. It does not rewrite either input or modify the strict matcher. Internal destinations in the shifted tail must shift by the same amount; targets outside the tail must remain unchanged.

## Remaining differences

The candidate's error string is loaded into EDI instead of EAX at `+0x1f` and stored through EDI instead of EAX at `+0x24`. The dispatch after the first `cmp eax,5; je` emits two extra comparison/branch pairs (`cmp eax,5; jle` and `cmp eax,6; je`) before `cmp eax,7; jne`. These are the ten excess bytes. Removing the explicit cases changes GCC's register allocation, so simply removing the branches in the source is not sufficient. The previous 429-byte variant's additional delete call and exception value spill are gone. Original IsFoldable is global `T`; FoldExpr and ConcatenateBinOp are local `t` with ordinary C++ mangled names. Deferred inline/-fno-weak trials reproduce local symbol spelling but do not establish original build flags or unit layout.

## Next priority

Use the 420-byte probe as the primary diagnostic, with the 227-byte protected candidate as the acceptance baseline. Recover the exact two-way dispatch and EAX error setup while preserving the tail. Compare CSE/jump simplification RTL and the actual neighboring Canonize functions; do not repeat broad allocation-guard or shared-local grids. Full exact acceptance still requires all 410 bytes at original offsets, normal relocation/literal verification, and both historical configurations. No change to coverage inventory; no whole-ELF score. Unit tests: 250/250 passed. No accepted source or checkpoint was altered, so full exact and partial regression suites were not rerun.

## Reproduction

Build the probe with the flags above and either GAS-configured compiler, then run `vuc/scripts/match_probe.py` with the existing `canonize_fold_pointer_owner_partial_nov30.json` manifest: expected rejection `function lengths differ: 420 vs 410`. The local read-only diagnostic scripts `tmp/vuc-agent73/fold_arm_audit.py` and `fold_420_audit.py` reproduce the shifted comparison from the independently built objects. The exact logs and trial sources are retained locally under `tmp/vuc-agent73/results/` and in the guest `/tmp/vuc-nov30-fold2/`.

## Trial ledger

Trial rows include invalid source, size/relocation rejections, and repeated emitted code. Fast-screen candidates used minimal stream declarations; the 420-byte diagnostic was rebuilt with full headers. Strict-valid trials count successful strict comparisons, not unique machine-code sequences.

| Family | Trial rows | Strict-valid | Best strict score |
| --- | ---: | ---: | ---: |
| checkpoint-refine | 351 | 302 | 227 |
| clone-ctor | 551 | 33 | 203 |
| comma-result | 370 | 19 | 227 |
| cse-controls | 307 | 32 | 227 |
| dispatch-cases | 323 | 20 | 203 |
| dispatch-mix | 455 | 28 | 203 |
| eh | 851 | 6 | 203 |
| exit | 681 | 82 | 211 |
| handle-methods | 551 | 70 | 203 |
| inline-unit | 71 | 8 | 226 |
| inline-unit-mapped | 39 | 8 | 226 |
| pair-factory | 307 | 38 | 219 |
| refine-412 | 600 | 63 | 197 |
| refine-420 | 411 | 4 | 102 |
| rtti-owner | 341 | 79 | 227 |
| scope | 851 | 94 | 203 |
| string-lifetime | 290 | 57 | 227 |
| **Total** | **7350** | **943** | **227** |
