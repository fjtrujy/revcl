# November 27 — declaration translator shared peephole context

The protected `Translate(ASTDecl*)` checkpoint remains **1164/1170**
at original address 0x0806ce20. Fresh compilation with both configured
GCC 3.3.3 snapshots gives exactly the same six mismatching offsets:
366, 369, 879, 886, 1154, 1157. Each verifies 61 relocations,
two literal bytes and all five original jump-table entries.

## Cross-function state

The previous declaration binder closure showed that the static
`search_ofs` in GCC 3.3.3's `peep2_find_free_register` survives
between emitted functions, even though `regrename_optimize` resets
its own ticks. Reconstructed the translator in original address order:
Type, CallInfo, statement list, expression list, statement, constant,
expression, provisional lvalue, declaration. Both the latest CallInfo
owner and the shared fragment owner were used as starting points.

The full preceding unit emits a valid 1170-byte declaration with
61 authenticated relocations and complete shared table verification,
but matches only 1133 bytes. Omitting the provisional lvalue body
recovers the exact protected six-offset pattern (1164). This is
direct evidence that the earlier functions affect peephole allocation,
not evidence that the full original translation unit is recovered.

In the 1133-byte variant, the allocation byte-count register becomes
the correct ECX, but the two diagnostic-stack cleanup pairs still
differ and 33 additional offsets differ relative to the protected
mismatch set. Neither candidate is an improvement.

RTL dumps:
- `/tmp/vuc-decl-rtl-final/` (protected standalone)
- `/tmp/vuc-decl-context-rtl-agent5-0/` (full predecessor context)
- `/tmp/vuc-decl-context-rtl-agent5-7/` (no lvalue predecessor)

## One causal register-renaming frontier

The protected dump's basic blocks 53, 55, 58 and 63 contain the
following relevant chains, identified by their final instruction UID:

| Basic block | Chain UID | Pre-rename | Selected | Required |
| --- | ---: | --- | --- | --- |
| 53 | 819 | ECX | EBX | EBX |
| 55 | 785 | ECX | EDI | EDX |
| 58 | 736 | ECX | ESI | EDI |
| 63 | 899 | EAX | EDX | ECX |

Immediately before block 55, the last-renamed-register ticks are
EAX=11, EDX=36, ECX=37, EBX=39, ESI=38, EDI=24. EAX is the
input and ECX the existing output. EDI is the oldest eligible
destination, so the renamer selects it. If authentic source/liveness
evidence made EDI ineligible at that decision, EDX would be the
next oldest eligible register. This would leave EDI old enough
for block 58 and ECX old enough for block 63, consistent with the
original three choices. This is a causal hypothesis, not a verified
source fix.

The cleanup blocks share pseudo-register 357, introduced during
GCSE/PRE of diagnostic-stack length loads. This helps explain why
equivalent source spelling and changing the earlier peephole scratch
state alone have not closed the gap. Future work should investigate
a genuine distinct cleanup-result lifetime or shared-list contract
that affects the first cleanup decision without forcing a register.
Do not modify the compiler or invent dummy predecessor functions.

## Trial ledger

387 recorded trial rows (including rejected compiles, wrong extents,
duplicate emissions and interrupted grids). Guest scratch reports:
`/tmp/vuc-decl-*-agent5/results.json`; source harnesses:
`tmp/vuc_decl_*agent5.py`.

| Experiment | Recorded rows | Best strict declaration score |
| --- | ---: | --- |
| First full predecessor integration (constructor mismatch) | 12 | Rejected |
| Corrected complete predecessor owner | 60 | 1164 |
| Exact CallInfo predecessor source and TU boundaries | 22 | 1164 |
| Lvalue predecessor dispatch/factory contracts | 34 | 1164 |
| Stack ownership / scope access | 100 | 1164 |
| Stack-size alias/base ownership | 80 | 1164 |
| GCSE and related optimization controls | 37 | 1164 |
| Explicit RAII scope release | 26 | Rejected |
| Stack Pop return-value contract | 16 | 1164 |

No source or accepted manifest was changed for this investigation,
and no inline assembly, compiler modifications, artificial padding,
forced registers or comparison-rule changes were used. The existing
declaration binder promotion and fragment partial remain intact.
All trial processes started for this investigation were stopped.
Inventory unchanged: 262 source-exact functions, six runtime exact
bodies, 24 partials, six unresolved. Whole-ELF equality remains open.
