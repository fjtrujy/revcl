# November 28: actual parameter checker Type copy ownership

`CheckActualParamList` at 0x08061a20 advances from 698/2510 to
758/2510 original-offset instruction bytes on both GAS-configured
GCC 3.3.3 snapshots, using the original `-O2 -frename-registers`
recipe. The 167 relocations and 144 read-only literal bytes still
verify. This is a protected partial, not an exact closure.

The selected `CheckActualParamListTypeCopyNov28.cpp` models the
16-byte `Type` with a user-defined copy constructor delegating to
assignment, and initializes `actual` directly from `Check(args[i])`
before selecting the expected parameter. This represents a possible
source ownership contract, not authenticated original header spelling.
An intermediate comparison-operator/array-boolean variant reproduced
725/2510 on both snapshots; the copy-owner candidate supersedes it.
The diagnostic formatting and error paths remain provisional.

The inline assembly scanner remains 430/450. RTL comparison of the
selected reset and early-buffer-alias variants shows identical lookup
operands before register renaming, but different scratch-register
histories from the preceding reset. The early alias fixes the first
lookup sequence at the cost of the original reset and frame layout.
Further class/temporary/reset/owner/flag experiments did not close the
remaining 20 bytes. A shared translation-unit control emits the four
previously exact generator, word scanner and vector helpers together,
but the binder scores only 392/450; this is not new exact credit.
The fold remains 226/410.

The local scripts and 1478 recorded trial rows (including failed
compiles and stopped grids) are retained in `tmp/vuc-agent54/`.
No explicit hardware-register binding, assembly, padding, compiler
modification, or comparator relaxation was used.

Selected protected partials total 3,351/29,196 bytes. The exact
inventory remains 283/298, and the complete linked ELF remains
unreconstructed.
