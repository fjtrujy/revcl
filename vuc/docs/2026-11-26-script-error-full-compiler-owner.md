# script_error: full compiler owner closure (2026-11-26)

`script_error(const char*)` (0x0806fa80, 161 bytes) is now exact on both
configured historical GCC 3.3.3 snapshots (January 25 and December 6).
The promoted source is `src/VucCompilerRecoveredOwner.cpp`, compiled with
`-O2 -frename-registers`. The strict matcher verifies 161/161 instruction
bytes, 15 relocations and 284 bytes of literal sections, with no mismatches.
The archived Debian January frontend also produced the exact function.

The previous selected candidate scored 155/161. Its diagnostic expression
was already correct. The new source includes the real compiler pipeline
context (`script_lex`, `ParseFile`, `script_error`, `main`) and reconstructs
the older FlexLexer inheritance and virtual method declarations. Placing
`ParseFile` before `script_error` in this candidate provides the missing
register allocation context. This is a compilation hypothesis, not proof
of the original source order (the original ELF has the opposite symbol
order). Neighboring functions are not promoted by this manifest.

## Historical header control

The December 2003 Debian `flex-old_2.5.4a-6_i386.deb` was retrieved from
`https://archive.debian.org/debian/pool/main/f/flex-old/flex-old_2.5.4a-6_i386.deb`.
Observed SHA-256: `fe0a40e8966dbbcc1346bf430dc54ff14f609c18a47b5cbadd947bb26c222022`.
Extracted `FlexLexer.h` SHA-256:
`24922112c36bb63172e37b8fe9e8c0a23fc5e07957da5df06858a4667dd3509c`.
These are observed hashes, not independently authenticated package checksums.
The earlier Flex layout contains `yy_current_buffer`, unlike the newer
buffer-stack layout. The successful header-based experiment was reproduced
using self-contained reconstructed declarations; no downloaded header or
binary is added to the repository. The provisional class declarations are
historical match-only, not a new portable runtime implementation.

## Other experiments

- Full translator owner: 48 corrected trials (14 initial invalid trials
  were discarded); best strict declaration result remains 1164/1170.
  The actual original function order produced 1133/1170 with all three
  jump tables authenticated. Independent rescoring of other translator
  bodies did not improve the protected checkpoints.
- Full Binder owner with import reader, list templates, and original
  ordering: 41 recorded trials, best TryOpenFile 685/754, Type vector
  insertion 516/525. Protected scores remain 716 and 516 respectively.
- Fragment/module shared owner: 32 trials, no protected improvement.
- Full compiler owner: five recorded variants, one exact diagnostic
  result; the successful variant also reproduced the existing ParseFile
  floor of 1947/2059 and script_lex 39/39 in the archived frontend.
- ParseFile with historical lexer and real InstructionList declarations:
  no protected improvement over 1947/2059.

Scratch harnesses use the suffix `nov26t` and raw results remain in the
oracle guest. No machine-code edits, artificial padding, forced registers,
or matching-rule changes were used. The whole executable remains unlinked.

## Promotion verification

- Both configured exact suites: 42/42, 25,114/25,114 instruction bytes.
- Refreshed legacy partial suite: 36/37 authenticated (one pre-existing
  superseded SymbolTable::Enter experiment remains unverified), no regression.
- Native CMake VUC target and manifest verification passed.
- Unit tests: 227/227 passed.

## Follow-up fragment checkpoint

The complete strict shared-section rescore found 2100/2659 bytes for
`TranslateFrag(ASTDecl*)` in variants 28 and 30 of the fragment/module
owner, four more than the earlier selected 2096/2659. Variant 28 was
independently rebuilt with both configured GCC snapshots, then preserved as
`probes/TranslateFullFragmentOwnerNov26.cpp`. The new manifest authenticates
98 relocations, 42 literal bytes, and all 128 shared jump-table bytes for
four genuine translator functions. The selected fragment body remains
partial; the independent acceptance of other bodies is unchanged.
