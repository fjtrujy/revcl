# Assignment assembler partial

The previously unresolved AssembleAssign at 0x08054da0 is protected by
an original-length checkpoint in AssembleAssignCapturedTypeNov26.cpp.
The source selects the array destination Type before evaluating the
operands, obtains the source and destination name strings in the order
observed in the ELF, then reads the selected array width. The vector
register move retains the destination Float4_Data pointer throughout
the operation rather than re-reading the register's type.

Both configured historical GCC 3.3.3 snapshots (January 25 and December
6, GAS 2.15) emit 5110 bytes with -O2 -frename-registers -falign-jumps=4.
The unchanged comparator verifies 254 instruction bytes, 214
relocations and 216 literal bytes. This is a provisional source model;
the remaining 4856 instruction bytes differ. No whole-ELF equivalence
or execution-equivalence claim is made.

The inventory becomes 259 exact, 32 partial and seven unresolved,
with 27205/58828 bytes verified in the partial functions.
