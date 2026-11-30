# Experimental follow-up controls (2026-11-30)

Following the regional gains recorded in `2026-11-30-region-alignment-controls.md`, the selected statement assembler gains four strictly authenticated bytes by adding `-falign-jumps=4` to its original `-O2 -frename-registers` recipe. The old manifest is retained. The new `assemble_stmt_copy_base_alignment_partial_nov30.json` independently matches 123/1654 on both GAS-configured Jan25 and Dec06 compilers (84 relocations and 122 literal bytes). Both full configured partial suites pass 18/18 with 17882/44653 bytes (including historical checkpoints for now-exact functions). The combined selected inventory counts only 9641/35315 strict partial bytes. All five region checks pass at 8875/55568; 53/53 configured exact candidates pass at 42594/42594 on both compilers.

## Recorded control sweeps

| Family | Trials | Result |
| --- | ---: | --- |
| Four regional alignment sweeps | 138 | Two selected improvements, +39 net |
| Parser list ownership | 15 | Best 3609, below 5259 |
| Statement-checker genuine context | 18 | Best 6088 regional bytes; no strict gain |
| Expression checker aligned Type methods | 24 | Best 2717, ties selected checkpoint |
| Member ownership and alignment | 36 | Best 339, below 346 |
| Shared Type lifetime models | 24 | Best 263; no second-member normalization comparison |
| Original-size strict alignment controls | 76 | Statement assembler +4; no other gain |
| Total | 331 | Three selected improvements |

The rejected controls are not promoted; some strict trials failed the original-size requirement. The Type-normalization discrepancy in the second Float4 member remains unresolved. The original parser's separate dispatch case 42 is also unresolved; avoid repeating the same list-result or identity-action grids without new evidence. No inline assembly, artificial padding, compiler modifications, or scoring relaxation were used. The regional alignment selection for AddFloat4Members increases candidate extent from 4369 to 4789 against original 4538; preserve the former recipe as a source-layout alternative. No whole-executable score is available.

Trial scripts and complete result ledgers are retained locally under `tmp/vuc-agent69/`, with independent verification reports in `results/`. The older legacy compiler wrapper is absent from the current guest, so only the affected rows in the combined status report were updated from newly verified configured reports; unrelated legacy rows were not rerun.
