# VUC naming progress

The fixed baseline is the canonical production tree at `3afe8ae3`.
The optional C/libclang 14 audit records source-located declarations, including
separate per-unit type views, declarations without parameter names and short
conventional names. Counts are review queues, not correctness bugs. Real
original ELF symbol names are protected; no goal of renaming every short name.

| Review category | Baseline | Current | Change |
| --- | ---: | ---: | ---: |
| Record definitions | 376 | 189 | -187 |
| Other fields | 795 | 419 | -376 |
| Generic fields | 28 | 2 | -26 |
| Parameters requiring review | 576 | 461 | -115 |
| Variables requiring review | 328 | 322 | -6 |
| Generic enumerators | 22 | 6 | -16 |

The baseline and current declaration inventories are `vuc-naming-baseline.tsv`
and `vuc-naming-declarations.tsv` (category, location, owner, identifier, type).
Evidence-backed resolutions are in `vuc-naming-resolutions.tsv`. Re-run
`sh scripts/ci/vuc-naming-progress.sh --scan` on a Linux development host with
libclang 14 development headers and `llvm-config-14` installed. This regenerates
the inventory and report. Use `--check` to verify report consistency without
requiring Clang libraries; it does not reparse source. The generated parser and
scanner remain in the census, but generator-internal variables are not targeted
blindly. See `VUC_CLEANUP_PLAN.md` for the acceptance rules.
