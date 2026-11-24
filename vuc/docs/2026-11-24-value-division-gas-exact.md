# Value division exact with configured GAS

Value::operator/ at 0x0806ec50 now matches 235/235 instruction bytes,
including the original TypeConvert relocation, using both historical
GCC snapshots configured with GAS 2.15 and -O2 -frename-registers.
The previously retained ValueDivisionUnit.cpp candidate already contained
the genuine signed integer division, scalar division and vector
reciprocal multiplication in lane order 0,1,2,3. The correct assembler
feature detection restores the original alignment without padding hacks.
The division body is now integrated into ValueArithmeticUnit.cpp.
The configured addition and legacy multiplication recipes remain exact.
