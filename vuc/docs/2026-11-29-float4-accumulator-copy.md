# Float4 assembler accumulator copy

Use the binary expression copy constructor and a named accumulator destination register in the accumulator emitter. Together with the explicit operand, mask and suffix ownership changes, this gives 359/9258 matching complete instruction bytes, authenticating all 444 instruction relocations. The candidate extent is 9253 bytes, five short of the original. Both configured historical GCC builds reproduce the complete verification JSON with `-O2 -frename-registers -falign-jumps=8`.

Selected regional coverage: 7705/55568. The provisional ABI and strict function status are unchanged. Retain the prior recipes for future experiments.
