# Value string conversion exact with configured GAS

Value::ToString at 0x0806f6f0 now matches 221/221 original
instruction bytes, eight relocations and all 82 bytes of its
literal section. Both historical GCC snapshots reproduce it with
-O2 -frename-registers -fno-merge-constants. The earlier 159/221
candidate used explicit jump alignment; the assembler feature checks
restore the original scalar/vector branch alignment. Constant merging
remains disabled for the authenticated original 64-byte buffer
initializer and format-string layout.

The recovered method is integrated into ValueArithmeticUnit.cpp,
retaining the genuine arithmetic predecessors. Existing legacy
recipes are unchanged.
