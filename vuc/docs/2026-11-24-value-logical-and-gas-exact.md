# Value logical conjunction exact

The early value_logical.cpp reconstruction already expresses the original
lane-paired conjunction. Both properly GAS-configured GCC 3.3.3 snapshots
produce 325/325 bytes at 0x0806f340 using -O2 -frename-registers -ffast-math,
including the original TypeConvert relocation. The previous selected
192/325 experiment used a different comparison order and explicit alignment.
The accepted conjunction is integrated before the genuine disjunction in
ValueLogicalOr.cpp. The existing legacy 309/309 disjunction recipe still
passes. No compiler or comparator changes were used.
