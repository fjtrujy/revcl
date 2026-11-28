# Unresolved frontier: period compiler recovery and source-contract controls

No newly protected function resulted from this round. The existing matcher,
manifest and inventory were not relaxed or modified.

## Persistent historical compiler

The stopped `revcl-oracle` Lima guest was restarted. Its temporary `/tmp`
contained neither rebuilt GCC snapshots nor the previous trial objects after
restart. Recovered the archived Debian GCC 3.3.3 20040125 (prerelease) and
GNU assembler 2.14.90.0.7 20031029 (Debian) from the existing local Knoppix
extraction into persistent guest storage at `$HOME/revcl-toolchain/period`.
The original executable was restored to `/tmp/revcl-orig-nov25` from
`archive/upstream/vuc/downloads/X86linux_vuc2004_1/vuc`.

The local source archives are `tmp/knoppix-gcc333-0pre3` (driver, cc1plus,
specs, libstdc++ headers and libc headers) and `tmp/knoppix-vuc-link/usr`
(period assembler, libbfd and libstdc++5). The actual restored wrapper is
preserved in `tmp/vuc-agent42/results/g++-period`. It uses the period C++
headers and libc headers, with host GCC private and kernel header fallback.
Use `$HOME/revcl-toolchain/period/g++-period` inside the guest, not a
nonexistent compiler under `/tmp`. The two configured snapshots were not
rebuilt in this round; do not claim new dual-snapshot verification.

## Results

The recovered period toolchain independently reproduces the previous
`Check(ASTStmt*)` result: 6119-byte extent, 3121 matching complete instruction
bytes, 360 resolved relocations including the excluded dispatch reference,
and 28/28 authenticated Type-name data bytes. The two one-byte-early switch
entries remain the blocker. Twenty additional instruction-region rescoring
trials did not exceed 3121 bytes.

The 7587-byte integer assembler candidate was independently decoded and
relocated against the 7588-byte original. All 380 function relocations
resolve, but only 69 bytes in complete instructions at identical offsets
match (longest run 12 bytes). This is diagnostic only: a nearly identical
extent is not evidence of near-identical instructions. The actual libc
`atoi`/conversion path and independent emitter lifetime models did not
produce an equal-extent candidate. The original still uses a different
prologue/frame allocation.

The scalar/swizzle initialization controls retain the prior 4536-byte
candidate for `AddFloat4Members`, against 4538 original bytes; none passed
the equal-extent gate. The earlier 284-byte allocation-first prefix remains
unchanged. Full semantic checker ownership and target-CPU/optimization
controls did not produce an accepted candidate either.

## Trial ledger

688 recorded rows, including interrupted grids and duplicate emissions.
Local harnesses and JSON results are preserved under `tmp/vuc-agent42/`.

| Experiment | Recorded rows |
| --- | ---: |
| Float4 member ownership | 110 |
| Float4 normalization/copy/factory | 79 |
| Float4 default constructor arguments | 75 |
| Complete checker translation unit | 10 |
| Integer emitter ownership | 51 |
| Period libc integer conversion | 54 |
| Historical target/pass options | 22 |
| Statement instruction-region rescoring | 20 |
| Statement shared-list ownership | 120 |
| Statement stream/formatter control flow | 101 |
| Typed Check overloads | 46 |

All round-specific compilation jobs were stopped. No artificial padding,
register constraints, inline assembly, compiler modification or matcher
relaxation was used. Inventory remains 283 exact (277 source + six runtime),
nine partials and six unresolved functions. Diagnostic instruction regions
are not credited to the protected totals. Do not repeat the same broad
ownership grids: use actual original basic-block and allocation data to
identify a new source-level discrepancy before running further trials.
