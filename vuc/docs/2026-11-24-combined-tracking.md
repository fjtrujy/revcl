# Combined VUC tracking checkpoint — 2026-11-24

The project-wide status previously read only the legacy exact manifest.
That excluded the 17 additional original identities recovered with correctly
configured GAS 2.15 feature detection, and left promoted legacy partials
in the current work queues.

## Current verified inventory

| Scope | Exact functions | Exact bytes |
| --- | ---: | ---: |
| Legacy compiler configuration | 214 | 19,311 |
| GAS-configured compiler | 17 | 4,315 |
| Combined (disjoint identities) | 231 | 23,626 |

The 298 named symbols consist of 231 exact, 29 authenticated partial and
38 unresolved symbols (six zero-sized). Partial functions contribute
13,597/17,031 original-offset bytes, counted once by original identity.
The exact named-function extent ratio is 23,626/163,241 (14.5%), distinct
from the function-count ratio (77.52%). Neither is a whole-ELF score.

The existing legacy partial regression suite remains 37/38 authenticated
(10,586/15,304 bytes). The configured partial suite is 8/8
(5,609/6,044 bytes). Their raw totals overlap; do not add them together
or count already-promoted identities as still pending.

## Newly protected partial improvement

`AssembleFunCall`, original address 0x080541b0, matches 644/919
instruction bytes with the GAS-configured January GCC and
`-O2 -frename-registers -fno-merge-constants`.
All 28 relocations and 11 literal bytes authenticate. This improves the
legacy 607/919 checkpoint by 37 bytes without changing its source or recipe.
The improvement is registered in the configured partial manifest and
checkpoint baseline.

## Tracking and future workflow

- `coverage.py` combines both compiler-specific exact lists and selects
  the strongest protected partial per original identity.
- `function_status.tsv` and `FUNCTION_BYTE_MATCH_STATUS.md` are regenerated
  from that combined inventory.
- `smallest_first.py`, `nonexact_work_queue.py` and
  `recheck_pending_probes.py` recognize both exact suites.
- The native CMake source-manifest check verifies both suites and rejects
  duplicate original addresses.
- The report renderer requires both passed partial reports and verifies
  current source hashes, compiler flags and protected checkpoints.
- The current README and resume prompt document the combined workflow.
  Older dated research notes remain historical evidence, not live totals.

Update both tracking files, the README and the corresponding dated notes
in the same commit as verified progress. Keep original compiler recipes
separate, preserve all comparator checks, and never infer linked executable
equality from function-level matching.
