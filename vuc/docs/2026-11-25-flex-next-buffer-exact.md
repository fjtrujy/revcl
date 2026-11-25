# November 25: Flex buffer growth byte-exact closure

The generated scanner's yyFlexLexer::yy_get_next_buffer() at
0x080611c0 now reproduces 550/550 bytes, four authenticated
relocations and 149 verified literal bytes under both configured
historical GCC 3.3.3 snapshots with -O2 -frename-registers.

The previous legacy partial matched 430/550. Using the current
buffer member (rather than the local buffer alias) to recalculate
num_to_read after growth, with the configured compiler's default
alignment, increased this to 462/550. Restoring a genuine static
inline yy_flex_realloc(void *, unsigned) wrapper and passing
b->yy_ch_buf directly eliminated all remaining differences.
The compiler-emitted 120-byte long-string section corresponds
exactly to the original contiguous string span, including its
alignment zeros. The short input-failure string is independently
authenticated. No matcher relaxation, artificial padding, or
machine-code replacement was used.

The overlapping Flex class ABI view remains match-only. The
legacy partial remains historical evidence and is no longer
counted as a partial in the combined inventory.

Negative controls: the full declaration-case order sweep left
Check(ASTDecl*) at 1174/1183; the diagnostic ostream-template
experiments left script_error at 155/161. Direct realloc and
buffer alias alternatives did not close the Flex growth loop.

Inventory: 245 exact (33,084 bytes), 26 authenticated partials
(13,618/19,821 bytes), 27 unresolved including six zero-sized.
Whole executable remains unavailable.
