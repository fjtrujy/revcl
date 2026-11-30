# Experimental region alignment controls (2026-11-30)

The existing source candidates were compiled with explicitly pinned, per-probe
GCC 3.3.3 alignment options. Both historical Jan25 and Dec06 GAS-configured
compilers independently reproduce identical complete verification records.
No accepted source, global compiler setting, scoring rule, or strict acceptance
criterion was changed.

| Function | Added option | Previous region bytes | New region bytes | Gained offsets | Lost offsets | Candidate extent |
| --- | --- | ---: | ---: | ---: | ---: | ---: |
| Check(ASTExpr*) | `-falign-loops=8` | 2695 | 2717 | 27 | 5 | 18520/19262 |
| AddFloat4Members | `-falign-labels=16` | 329 | 346 | 34 | 17 | 4789/4538 |

The first result reproduces the separate recovery worktree's observation on
this branch. The second is a new alignment control, not a reconstruction of
additional member semantics. Its extent grows from 4369 to 4789, so the
previous closer-sized candidate remains available for source-level work.
The net gain of 39 is not a monotonic superset of matched offsets; no padding
or unverified dispatch instruction receives special credit. Both old manifests
are preserved. The selected five regional experiments now cover 8875/55568
bytes. Strict partial and exact counts are unchanged.

Reproduce with `verify_experimental_regions.py --compiler <wrapper> --check
--out <dir>` for each configured compiler. The checker variant explicitly
binds the existing source to its new flags; the original variant retains its
original recipe. The region records do not constitute whole-function acceptance.
