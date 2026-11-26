# Unresolved ownership controls — November 26 follow-up

This round focused on the remaining unresolved Binder member initializer,
statement checker and float4 binary assembler. The integer assembler and
expression checker had independent experiments running in the same checkout;
those were deliberately left alone. No candidate passed the protected partial
gate. The inventory remains 253 exact application/source functions, six
exact runtime bodies, 33 partials and six unresolved functions.

## Completed and interrupted trials

All counts below are completed compiler trials, not inferred successes.
The constructor grid completed; the other grids were stopped after the
listed number of results. Historical GCC 3.3.3 January 25 with GAS 2.15 was
used for exploration, with `-O2 -frename-registers` and recorded controls.

| Scratch script (under `tmp/`) | Completed | Outcome |
| --- | ---: | --- |
| `vuc_float4_ctor_lifetime_nov26k.py` | 84 | No original extent; best diagnostic prefix unchanged at 284 bytes |
| `vuc_check_stmt_case_ownership_nov26k.py` | 42 | Original length, two destinations still one byte early |
| `vuc_check_stmt_dispatch_shared_nov26k.py` | 6 | Shared declaration/parameter checker context did not resolve the table |
| `vuc_float_bin_guard_result_nov26k.py` | 16 | Best extent remained 9255/9258 |
| `vuc_float_near_pass_nov26k.py` | 6 | Peephole control did not reach either target extent |

The 154 completed trials yielded no authenticated instruction-byte gains.
Generated sources, objects and JSON result rows remain in the corresponding
`/tmp/vuc-*-nov26k/` directories in the Lima guest. The scratch scripts are
not production source or accepted manifest entries.

## Specific evidence for the next round

- **AddFloat4Members:** the allocation-first model with explicit Type copy
  ownership and an empty MLGameString destructor emits 4305/4538 bytes.
  Comparing the first 284 bytes while excluding candidate relocation fields
  finds no mismatch; this is only an unverified diagnostic prefix, not byte
  credit. The first divergence is at `0x0804d8dc`, where the original compares
  the reused stack temporary's flags against 4. The original retains this
  normalization branch for the thirteen middle members, but not the first
  and last. Constructor/setter and lifetime variants failed to recover that
  asymmetry. The earlier 4536-byte candidate is closer in extent but has
  a different allocation/string construction order. Do not select by extent
  alone. Investigate Type temporary aliasing and genuine inline ownership.
- **Check(ASTStmt*):** in the block case at original offset `0xc81`, the
  capacity store uses `edx` (six-byte absolute store); the 6119-byte model
  uses `eax` (five-byte accumulator store). The analogous declaration case
  has the same one-byte issue. The relative table differences remain
  `[0,0,0,0,0,0,-1,0,-1,0]`. Typed pointer/reference case helpers, scoped
  node constructor variants, and the sampled shared translation-unit
  contexts did not fix register selection. Do not credit eight of ten
  entries as an authenticated partial; continue investigating genuine
  MatchStack growth ownership and adjacent real functions.
- **AssembleBinOpFloat4:** original frame size is 0x308 with mov-based
  callee-save slots; the 9255-byte candidate uses push-based saves and a
  0x2ac allocation. Original dispatch tests the first operator before
  entering the cold accumulator branch. Comparison emission shares tails;
  original Add/AddB/AddL counts are 11/2/3 versus the candidate's 12/3/5.
  Sampled early guards, reciprocal return ownership and cached comparison
  names did not resolve the original extent. Target actual expression and
  result ownership, rather than choosing an alignment solely to match size.

No production sources, manifests, comparator or generated inventory were
changed. The whole executable remains unverified.
