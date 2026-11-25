# November 25: Type vector insertion in the Binder unit

The protected checkpoint for the original 525-byte Type vector
_M_insert_aux at 0x0804ee10 improves from 489 to 516 matching bytes,
with nine authenticated relocations. Both configured historical GCC
snapshots reproduce it using -O2 -frename-registers. The two independent
iterator-copy bodies remain exactly 79/79 and 86/86 in the same objects.

The genuine AddFloat4Members and Binder_Bind bodies precede the
template instantiations. The provisional 16-byte Type layout supports
four qualifier bytes and the previously recovered copy constructor
delegating to assignment. This source owner is an evidence-based
compilation-context hypothesis, not an authenticated original Type ABI.
The previously accepted Binder and iterator-copy sources remain
independently protected.

Remaining offsets: 376, 385, 387, 477, 480, 488, 491, 494, 497.
The first cluster is register selection when publishing reallocated
storage; the second is register selection in exception cleanup.
The in-place insertion instructions are exact. No matcher changes,
register binding, padding injection or machine-code substitutions.

Additional constructor/initializer forms, earlier Bind and TryOpenFile
context, lifetime and assignment declarations did not improve the
verified checkpoint in the inspected experiments. The incomplete
sweeps were stopped. Local reports:
- /tmp/vuc-type-vector-binder-context-nov25/results.json
- /tmp/vuc-type-vector-binder-final-nov25/results.json
- /tmp/vuc-type-vector-binder-preceding-nov25/results.json
- /tmp/vuc-type-vector-lifetime-context-nov25/results.json

Inventory: 251 exact (36,096 bytes), 20 authenticated partials
(12,209/16,809), 27 unresolved including six zero-sized symbols.
Whole executable remains unreconstructed.
