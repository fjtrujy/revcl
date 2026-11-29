# Float4 assembler suffix mask reference

The provisional `Suffix` helper now accepts `const unsigned &mask` instead of `unsigned mask`. Both configured historical GCC builds reproduce 317/9258 complete matching instruction bytes (+14), with all 444 instruction relocations authenticated. Candidate extent increases from 9240 to 9387, so this is a regional score improvement rather than a layout improvement. Keep the 303-byte comparison-operands recipe as the closer-extent alternative. Both use `-O2 -frename-registers -falign-jumps=8`.

The selected regional inventory is 7663/55568 bytes. No strict checkpoint is replaced and the historical signature remains provisional.
