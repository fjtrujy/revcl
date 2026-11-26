# Statement binding and parser grammar recovery

## Bind(ASTStmt*, SymbolTable&)

Previously unresolved at 0x0804ac00 (3119 bytes). The source-level candidate
`vuc/probes/BindASTStmtScopedNov26.cpp` reproduces 3095 instruction bytes,
180 relocations, 29 literal bytes and the 44-byte (11-entry) jump table
on both configured GCC 3.3.3 snapshots.

The ten statement cases follow the original AST member accesses. Reusing
the existing MatchStack and ScopedNode ownership and moving the last case's
return outside the scope of the diagnostic object recovered the original
function extent and all switch destinations. The remaining 24 differences
are in two diagnostic stack-index sequences (offsets 2250–2257, 2263–2266,
2651–2658, 2664–2667). No comparator changes are involved.

## Parser grammar

The original ELF retains grammar and automaton data. Reconstructing the
productions, token ordering, precedence and associativity in
`vuc/probes/ScriptGrammarRecoveredNov26.y` regenerates all twelve numeric
Bison tables, 4247 bytes in total, using GNU Bison 1.35. The original rule
line numbers are preserved; relational operators are non-associative, and
logical negation uses the T_NEG precedence. One dangling-else conflict
remains, as expected for this grammar. All 82 symbol names match as well
(the linked pointer table itself is not counted as numeric bytes).

Run `vuc/scripts/bootstrap_bison135.sh` in the Linux oracle guest to install
the pinned archived Bison package, then
`python3 vuc/scripts/verify_script_grammar.py` to regenerate and compare the
tables to the canonical ELF. The recorded report is
`vuc/config/script_grammar_verification.json`.

This is independently verified parser **data**, not an instruction match
for script_parse (14922 bytes). Semantic actions remain unrecovered and the
function remains UNRESOLVED. No parser instruction bytes have been credited.

## Other unresolved functions

Initial size/dispatch controls for AssembleExprReg and AddFloat4Members did
not yield an authenticated partial: nearest candidates 1319 versus 1315
and 4536 versus 4538 bytes respectively. The subsequent 282-case register
dispatch sweep also failed the extent gate. Do not count these candidates
as verified matches. Binder and parser work should continue before
repeating the same spelling controls.

## Bind(ASTDecl*, SymbolTable&)

Previously unresolved at 0x0804bf80 (2726 bytes). The reconstructed
declaration cases bind a scalar or array symbol, bind a function signature
in a temporary scope, or bind a function body and its return register.
The initial genuine C++ candidate was 2694 bytes; constructing an explicit
Type copy from the function symbol's returnType in the final case recovered
the full 2726-byte extent, including the original five jump destinations.
Both configured GCC snapshots reproduce 2508/2726 instruction bytes,
142 relocations, 42 literal bytes and 20 jump-table bytes. The protected
candidate is BindASTDeclCopyNov26.cpp. The remaining 218 differing bytes
are not credited as recovered.
