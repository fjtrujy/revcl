# Type stream input: exact body and local type-name table

The stream reader at `0x0804f2a0`, `_ZrsRSiR4Type`, is now 369/369
instruction bytes, with all ten relocations and 48 literal bytes verified.
Its real local static pointer table at `0x0807700c` also matches all 28
bytes with seven authenticated data relocations. The tracked sources and
manifests are `src/TypeStreamInputRecoveredOwner.cpp`,
`config/type_stream_input_exact_nov27.json`, and
`config/type_stream_input_names_exact_nov27.json`.

The previous selected score was 264/369. Trial 37 of the real initializer
ownership search (`tmp/vuc-agent26/type-context.py`) recovered 349/369:
`Type::SetKind(unsigned)` returns `Type&`, and assigning that reference
from the initialized local Type reproduces the original initialization and
aggregate-copy sequence. The last 20 mismatches are at offsets 221–238,
246, and 254 in the array dimension parser. Trial 30 of
`tmp/vuc-agent26/type-final.py` closes them by calling `std::atoi(left+1)`.
The archived glibc header inlines atoi via strtol to __strtol_internal,
with the proper historical declaration attributes. Calling the internal
function directly does not produce the same register allocation/schedule.
No code-byte edits or forced registers were used.

## Compiler/header provenance

All four independently compiled clean-source recipes matched the body
and data table: archived Debian GCC with period GAS, archived frontend
with GAS 2.15, and Jan25/Dec06 rebuilt GCC with GAS 2.15. All require
period libc headers for this function. The earlier archive wrapper
`g++-original-headers` used historical C++ headers but fell back to the
host libc header for atoi, yielding an external atoi relocation rather
than the original __strtol_internal. That configuration is not accepted
for the expanded archive suite. Do not repair this with a relocation
alias or a manually copied inline libc implementation. Use the actual
recovered period headers, as documented in the period link toolchain
notes. In the existing oracle, use `/tmp/vuc-period-link-smoke/g++-period`
or `/tmp/vuc-debian-0pre3/g++-period-libc` for the two archive recipes.

```
python3 vuc/scripts/match_candidates.py \
  --compiler /tmp/vuc-period-link-smoke/g++-period \
  --manifest vuc/config/archived_exact_candidates.json \
  --out /tmp/type-stream-archived-exact
```

The exact candidate suite now authenticates referenced data manifests
against the same compiled object and rejects a different data recipe or
a non-exact referenced object. The old partial checkpoint remains intact.
The shared Type ABI and original Binder unit remain provisional; the
new source is match-only. Other source trials for fold, call assembly,
Type layout, and inline assembly did not produce further exact closures.
The small call-assembly trial gain (646/919) is not promoted here.

Inventory: 271 source-exact bodies (64,754 bytes), six runtime-exact
bodies (234 bytes), 277/298 total exact, 15 partials (7,364/36,800 bytes),
six unresolved. Whole-ELF equivalence remains unestablished.
