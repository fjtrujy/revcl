# November 25: declaration translation near-exact closure

Translate(ASTDecl*) at 0x0806ce20 improves from 1077/1170 to 1164/1170
original-offset instruction bytes (87 new bytes). Both GAS-configured
historical GCC 3.3.3 snapshots independently reproduce this result using
-O2 -frename-registers, including all 61 relocations, two original literal
bytes and all five original jump-table destinations (20 bytes).

The progressive source changes were:

- Use a register-name pointer while retaining the symbol table entry as
  the assignment owner: 1147/1170.
- Use the by-value GetType() result directly in the conditional expression:
  1160/1170.
- Move generated register-name preparation into a genuine inline helper
  taking MLGameString by value and returning the conditional name:
  1164/1170.

The selected source is case 21 of the generated-register experiment,
subsequently formatted and rebuilt on both compilers. The tracked source
is probes/TranslateASTDeclNearExactNov25.cpp; the existing strict manifest
config/translate_ast_decl_partial_nov25.json now points to it. The
earlier 1077-byte source is retained as historical evidence.

Remaining differences are at offsets 366, 369, 879, 886, 1154 and 1157:
register encodings in null-result scope cleanup, scope allocation, and
exception cleanup. No original instruction-length, literal, relocation
or jump-table check was relaxed. No forced registers or assembly were used.

## Focused experiment ledger

Reports under /tmp/ in the historical oracle:

| Report directory (vuc- prefix, -nov25 suffix) | Processed | Best score |
| --- | ---: | --- |
| module-append-helper | 64 | 649/673 |
| asmoutput-emit-body-helper | 28 | 2160/2168 |
| decl-register-helper | 45 | 1077/1170 |
| asmoutput-printer-format-helper | 44 | printer 347/382 |
| decl-type-accessor | 120 | 1147/1170 |
| script-error-diagnostic-owner | 47 | 155/161 |
| decl-shared-type | 90 | 1147/1170 |
| decl-temporary-type | 48 | 1160/1170 |
| decl-name-lifetime | 80 | 1160/1170 |
| decl-stack-owner | 48 | 1160/1170 |
| decl-generated-register | 32 | 1164/1170 |
| decl-final-cleanup | 100 | 1164/1170 |

Some sweeps were stopped once their inspected results ceased improving
the protected score. Do not repeat these grids without new evidence.
The remaining six differences warrant genuine neighboring source-unit
context rather than further equivalent cleanup spellings.

Combined inventory: 252 exact (37,279 instruction bytes), 24 partials
(18,945/26,164 instruction bytes), 22 unresolved including six
zero-sized symbols. Total verified original-offset instruction bytes:
56,224. Whole executable remains unreconstructed.
