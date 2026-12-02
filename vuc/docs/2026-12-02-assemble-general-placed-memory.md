# General Assemble: placed shared-memory temporary diagnostic

This diagnostic starts from protected source checkpoint `bb266baf`
(3852/7990 strict matching bytes). Apply
`vuc/docs/diagnostics/IR2Asm.placed-memory-dec02.patch` to an isolated
checkout, not the protected source. The patch is not an accepted
reconstruction or a member of the partial acceptance manifest.

Build the patched IR2Asm.cpp in the full unit using the historical
compiler and `-O2 -frename-registers -fuse-cxa-atexit -ffunction-sections`.
Run the existing call-sequence diagnostic:

```sh
python3 vuc/scripts/match_call_sequence_diagnostic.py --object IR2Asm.o \
  --config vuc/config/assemble_expr_general_placed_memory_diagnostic_dec02.json
```

All three period, Jan25 configured and Dec06 configured compilers
independently reproduce relocated SHA256
`f20a75bb84bb8f01baa4d267b647fb09dc186c81e025c592b76b1a26bae17d40`.
Original function extent 7990, frame 588 and all 252 ordered direct calls
are preserved. The diagnostic has only 1800 equal-offset bytes;
its LSDA and previously exact negation regions regress. The branch hints
and late reread of the scalar memory type are not established original
source contracts.

The new optional audit checks actual outgoing call arguments using
instruction-level symbolic ownership, invalidating caller-clobbered
registers at each call. Both indexed and unindexed memory loads reuse
the -0x58 generated-name, -0x38 target-register and -0x68 result-register
slots. The mask survives in EBX for indexed and EDI for unindexed.
The unindexed range [0xdb,0x12b) is exactly 80 original-position bytes;
the indexed range is structurally verified, not byte-exact or placed.

The original independent kind recheck changes the estimated fallback
block frequency from 1429 to 415 in the earlier nested/independent
comparison. A fallback likelihood hint restores EBX ownership and all
three original unindexed setup call offsets, but introduces a duplicated
logical-not return copy and an extra Int allocation spill. Sharing the
logical-not return removes the extra call. In global allocation traces
the first Int pointer (pseudo 227) is initially assigned EBX and skipped
at rank 65; the general memory field pointer (pseudo 736) evicts it at
rank 69, too late to retry it in the main allocation order. Reducing
the negation predicate's likelihood restores the frame. Sharing the
recursive negation/unary-plus return restores the original extent.
These are experimental control-flow choices, not proof of original
compiler invocation or source.

The next discrepancy is shared formatted-return alignment: in the
diagnostic GCC assigns the channel-zero return label total incoming
frequency 2730, of which 1265 is unindexed fallthrough and 1465 is other
incoming branches. The branch frequency is insufficient for the
compiler's jump alignment condition (greater than twice fallthrough).
The original block begins at 0x240; diagnostic 0x238. No explicit padding
is used.

The original unindexed scalar integer cast separately retains checked
memory node and checked type pointer (-0x1e4, -0x1e8), reads the address
after temporary construction, then reads the width after AssembleExprReg.
Using this correct ownership in the diagnostic often merges three
formatted conversion tails and changes global allocation. The diagnostic
late type reread is therefore not a final reconstruction. Future trials
must recover checked-type and address lifetimes together, including
the original exception table, and preserve the protected checkpoints.
