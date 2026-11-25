# November 25: inline assembly generation byte-exact closure

GenInlineAsm at 0x08050f00 now reproduces 711/711 bytes,
23 authenticated relocations and 3 read-only literal bytes with
both configured historical GCC 3.3.3 snapshots (-O2 -frename-registers).

The original line-copy loop tests one loaded character at the
loop header rather than repeating the load/test at the latch.
This raised the existing 642/711 partial to 707/711. Remaining
differences at offsets 262, 273, 295 and 301 were scratch-register
choices in the final strcpy and instruction emission. Compiling
the preceding provisional BindInlineAsm body with shared scanner
helpers and unsigned AsmVariable offsets eliminated all four.
BindInlineAsm itself is not newly accepted, and this source
owner is match-only until the overlapping ABI declarations are
unified. No matcher or machine-code modifications were needed.

Negative control: inline prologue/epilogue and AlignConstant
ownership in AsmOutput_Emit did not improve the 2160/2168 checkpoint.
The exact GenInlineAsm owner supersedes its historical partial.

Inventory: 244 exact (32,534 bytes), 27 partials (14,048/20,371
bytes), 27 unresolved including six zero-sized symbols.
The complete executable is still unavailable.
