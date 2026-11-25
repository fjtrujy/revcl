# November 25: previously unresolved Flex scanner body

yyFlexLexer::yylex at 0x08060810 is promoted from unresolved to an
authenticated partial: 1617/1698 instruction bytes, 55 relocations,
115 original literal bytes, and 260 independently authenticated
jump-table bytes (65 entries). Both GAS-configured historical GCC
3.3.3 snapshots reproduce the checkpoint using -O2 -frename-registers.

The C++03 match-only candidate reconstructs the scanner initialization,
compressed DFA traversal, last accepting state, token dispatch,
inline assembly text capture, identifier/literal string actions,
nested comments and Flex NUL/end-of-buffer handling. The DFA tables
are referenced through their existing original data symbols, not
substituted for executable code. The complete scanner and its shared
class ABI remain provisional; this is not a runnable lexer acceptance.

The first complete candidate produced 1696 instruction bytes.
Recovering nested comments as an ordered conditional chain rather
than a switch restored the original first 64 of 65 table destinations.
Assigning the cursor before the text start in the last-match
end-of-buffer case restored the 1698-byte extent and the final
table destination. The manifest maps the pure relocated .rodata
switch table explicitly; no matcher change was needed.

Remaining 81 instruction bytes concentrate in asmBuffer cursor updates,
four lexeme string construction actions, nested-comment temporaries,
output and buffer recovery registers. The exact state-machine prefix
is substantially recovered. Preserve the full table authentication.

Experiments: declaration translation shared result (96), real copy
result (108), return layout (432), and expression register shared
owner (432) did not yield authenticated original-length candidates.
The scanner comment-action (55), EOF ownership (30), real neighbors
(21), and lexeme lifetime (9) reports were inspected; incomplete
sweeps were stopped. The corrected manifest authenticated the
selected EOF ownership case 3 without relaxing any checks.

Inventory: 251 exact (36,096 instruction bytes), 21 authenticated
partials (13,826/18,507 bytes), 26 unresolved including six
zero-sized symbols. No complete linked ELF is available.
