# November 25: near-exact stream cleanup negative controls

No new function is accepted in this pass. The existing exact and partial
manifests remain unchanged.

The AsmOutput_Emit checkpoint is still 2160/2168. Its eight differences
remain at offsets 1895, 1900, 1902, 1906, 1907, 1908, 2124 and 2152.
The first six belong to a basic_ios vtable store and address calculation
in an exception landing path. The last two select the destinations of
zero-valued streambuf fields in another cleanup path. Do not replace
these instructions or bind registers to force a match.

The original AlignConstant is externally emitted and also inlined in the
printer. The printer's original normal indentation path keeps the
indentation string live across AlignString. The recovered inline helper
and original function order are still hypotheses: none of the inspected
variants improve the independently protected 347/382 printer score.

The following local experiment reports were inspected before stopping the
sweeps. Counts are processed candidates, not necessarily distinct
generated instruction sequences. A dash means no authenticated candidate
of the required extent in the inspected subset.

| Oracle /tmp/vuc-...-nov25/results.json | Processed | Best relevant score |
| --- | ---: | --- |
| asmoutput-emit-indent-owner | 78 | Emit 2160/2168; printer 347/382 |
| asmoutput-header-owner | 21 | Emit 2160/2168 |
| asmoutput-authentic-inline-policy | 12 | Emit 2080/2168; printer 347/382 |
| asmoutput-protection-read-owner | 27 | Emit 2160/2168 |
| asmoutput-protection-path-owner | 14 | Emit 2160/2168 |
| hash-copy-link-constructor | 108 | 71/166 (existing protected 80/166) |
| check-decl-type-copy-owner | 18 | 1174/1183 |
| fold-copy-literal-owner | 30 | — (existing protected 191/410) |

The new hash copy hypotheses move intrusive link publication into the
node constructor and pass the payload by const reference. They did not
improve the existing checkpoint. The declaration checker experiments
transferred genuine Type copy and vector instantiation ownership; they
did not change the nine residual stack-displacement bytes. Direct
ConstLit_Data copy construction did not yield a stronger fold checkpoint.

The incomplete sweeps were deliberately stopped. No exhaustive search
is claimed. Preserve the existing strict matcher, original extents,
relocations and literal checks.

Next: investigate the actual source-unit ownership of the original
stream cleanup and the real Type/AST declaration headers rather than
repeat the same inline wrappers and declaration-order grids.

Inventory unchanged: 249 exact (34,570 bytes), 22 partials
(13,250/18,335 bytes), 27 unresolved, including six zero-sized
symbols. Whole executable not yet reconstructed.
