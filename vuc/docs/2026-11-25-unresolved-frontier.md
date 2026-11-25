# VUC unresolved frontier: four newly authenticated partial functions

The user requested coverage of every unresolved function before spending
further extended rounds exclusively on near-exact candidates. Continue
reconstructing genuine C++03 source and protect strictly authenticated
partials as soon as they meet the existing original-length and relocation,
literal and jump-table verification requirements. Partial acceptance does
not imply exact acceptance, runtime equivalence, or whole-ELF completion.

## Newly protected original identities

| Address | Function | Instruction bytes | Relocations |
| --- | --- | ---: | ---: |
| 0x08050d30 | BindInlineAsm | 44/450 | 22 |
| 0x08050f00 | GenInlineAsm | 642/711 | 23 |
| 0x08069be0 | Check(ASTDecl*) | 1174/1183 | 50 |
| 0x0806ab10 | TranslateCallInfo | 76/644 | 6 |

All four results reproduce independently using both recovered configured-GAS
GCC 3.3.3 snapshots. GenInlineAsm also authenticates the three bytes of
its format literal at 0x080730bb. Check authenticates all 20 bytes of the
original five-entry dispatch table at 0x08075f50.

For Check, the initial parameter count is retained for the first loop and
for the second loop's initial test, then refreshed from the actual list
after each insertion. The previous candidate's single displaced dispatch
target is now correct. The remaining nine bytes (offsets 709, 745, 845,
852, 865, 868, 897, 935, 938) are stack-slot displacements for the cached
parameter count and the final case's diagnostic-list growth temporaries.
The complete source is CheckASTDeclLiveCountNov25.cpp.

GenInlineAsm recovers the shared whitespace scanner's explicit NUL/default
exit. The remaining 69 differences occur mainly in the line scanner,
followed by five register/branch differences. BindInlineAsm is still an
early source reconstruction with separate scanner helpers and actual
line/word buffer ownership. The 44-byte score is modest, not a claim that
its behavior has been comprehensively verified. TranslateCallInfo's earlier
76/644 candidate from Nov 23 is now admitted after dual-compiler replay.

## Other attempts and next steps

The same-length and reference-data gates remain unchanged. Source-level
probes for ParseArguments, Canonize_Reduce(IR::Expr_Data*) and
Translate(ASTDecl*) remain exploratory. Continue with these and the larger
unresolved assembler, binder and checker functions. Reuse genuine
shared types, source-unit context and helpers rather than artificial
padding or machine-code injection. The six original symbols with size zero
need separate extent/provenance research, not invented instruction counts.

Current combined inventory: 240 exact, 25 authenticated partials, 33
unresolved. Partial bytes: 10,287/14,581, an increase of 1,936 verified
instruction bytes. Exact instruction bytes remain 29,737. No complete
linked executable has been reconstructed.
