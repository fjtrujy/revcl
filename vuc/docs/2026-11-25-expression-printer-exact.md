# Expression printer: exact neighboring source context

Print(ASTExpr*, std::ostream&) at 0x0805c0a0 now matches 1089/1089
instruction bytes (previously 1081/1089). Both GAS-configured GCC
3.3.3 snapshots authenticate all 70 relocations, 20 literal bytes,
and 44 bytes of switch tables. The exact source owner uses
-O2 -frename-registers -ffunction-sections -finline-functions.

The successful retained object was discovered by rescanning compiler
outputs for matching non-relocated instruction bytes, not by counting
those preliminary matches as exact. Its genuine source order is lvalue
printer, declaration printer, function-call printer, expression printer.
The call printer uses a const reference to its callee pointer.

GCC emitted two adjacent switch tables in one .rodata section, in the
reverse order of the original executable. The declaration table has
five entries (original address 0x08072ff0), and the expression table
has six (original address 0x08072fd8). Both tables' original destination
offsets match independently. The shared-table verifier requires every
word to have exactly one genuine R_386_32 relocation to its canonical
named function owner, checks original destination addresses and full
disjoint section coverage, and resolves text references only after
successful verification. No instructions, original bytes or compiler
objects are patched. The legacy single-table verification path is
unchanged. Negative tests cover wrong destinations (including the
neighbor's table), ownership, relocation type and coverage.

The accepted source remains match-only, with overlapping printer
definitions in other verified source owners. It is not a unified
linkable translation unit. Other tested printer arrangements changed
inlining decisions or failed to improve the existing checkpoint.

Combined inventory: 238/298 exact functions (29,387 instruction bytes),
22 partials (8,047/11,270 bytes), 38 unresolved symbols.
Whole executable equality is not established.
