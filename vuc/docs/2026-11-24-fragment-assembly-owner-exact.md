# Exact fragment assembly in the recovered module owner

The 457-byte fragment assembler at 0x08054550 previously matched 447
instruction bytes. The ten remaining differences were register choices
in the import, constant and function-fragment paths.

The genuine AssembleModule predecessor restores the original code
generation with ordinary -O2 -frename-registers. Both historical
GAS-configured snapshots reproduce 457/457 bytes, all 25 relocations
and all 51 literal bytes. The experimental function-call assembler also
provides a matching predecessor, but is unnecessary: the already exact
module assembler is sufficient. Integrate the fragment into its existing
AssembleModule.cpp source unit instead of retaining another duplicate
owner. The existing 89-byte AssembleModule remains exact with both
configured snapshots and the legacy January compiler.

The original standalone partial manifest remains historical evidence,
but is removed from the active configured partial suite. No comparator
or compiler changes were made.

Current checkpoint: 235/298 exact named functions, 25,223 exact
instruction bytes, 25 authenticated partials (12,029/15,434 bytes)
and 38 unresolved symbols. The complete ELF remains unverified.
