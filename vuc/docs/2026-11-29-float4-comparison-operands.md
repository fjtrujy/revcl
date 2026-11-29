# Float4 assembler comparison operands

The provisional comparison emitter now accepts two expression pointers by value rather than a binary node and reversal flag. The callers select the operands in the original comparison order. A named const temporary destination register is constructed before calling `Assemble`.

The configured Jan25 and Dec06 GCC builds reproduce 303/9258 complete matching instruction bytes and authenticate all 444 instruction relocations with `-O2 -frename-registers -falign-jumps=8`. The candidate extent is 9240, versus 9288 for the preceding 254-byte channel-reference checkpoint, and 9300 for the 247-byte alignment checkpoint. Both older candidates remain available. Neither original constructor ABI nor complete function equivalence has been established.

Selected regional coverage is 7649/55568. The change does not affect the strict function checkpoints.
