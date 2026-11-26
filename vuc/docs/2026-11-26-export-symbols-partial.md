# ExportSymbols: first authenticated partial

The unresolved export writer at 0x08070340 now reproduces its full 4583-byte
extent from C++03, with 567 matching original-offset instruction bytes,
257 resolved code relocations and 131 verified literal bytes. Its source is
`vuc/probes/ExportSymbolsStreamSwitchNov26.cpp`, using the existing historical
recipe -O2 -frename-registers -falign-jumps=4. Both configured GCC snapshots
produce the same results.

The source reconstructs filename extension replacement, stream construction
and open lifetime, per-variable and per-function declaration dispatch, array
dimension formatting (signed integer), channel suffixes and parameter lists.
A separate strict named-data manifest verifies the original 28-byte
_ZZlsRSo4TypeE2tn table with seven independently authenticated string-pointer
relocations in the very same compiled object. The partial regression suite
requires this data verification and protects its byte count separately from
instruction bytes.

The switch-based loops and separately opened stream produce a 4577-byte
candidate with the default alignment; the already-used jump alignment of 4
produces the original extent. This is only a partial and does not prove exact
semantics or whole-executable equality. The remaining unresolved functions take
priority over improving this partial score.
