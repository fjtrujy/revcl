# Declaration printer: exact neighboring source context

Print(ASTDecl*, std::ostream&) at 0x0805c7f0 now matches 844/844
instruction bytes (previously 833/844), with 53 authenticated relocations,
13 literal bytes and five original jump-table destinations (20 bytes).
Both GAS-configured GCC 3.3.3 snapshots reproduce the accepted recipe
-O2 -frename-registers -ffunction-sections.

The original lvalue printer followed by the function-call printer
provides the compilation context needed for the declaration printer.
The declaration body is unchanged from the earlier partial source.
The experiment initially lacked the direct original jump-table section
mapping; supplying the authenticated original address 0x08072ff0
allowed the unchanged strict comparator to check all five destinations.

PrintASTDeclOwner.cpp retains these genuine predecessors as a match-only
source owner. They overlap separately verified printer units, so this
does not establish a single unified linkable printer translation unit.
The previously accepted exact recipes remain unchanged. Other candidate
owners and the fold-expression and inline-assembly scanner variants
did not improve their protected checkpoints.

Combined inventory: 236/298 exact named functions, 26,067 exact
instruction bytes, 24 authenticated partials (11,332/14,590 bytes),
38 unresolved symbols. The full ELF remains unverified.
