# November 27: near-exact owner and cleanup controls

This round did not improve an accepted function or partial. The protected
inventory is unchanged: 256 source-exact functions, six independently
recovered exact runtime bodies, 30 authenticated partials, six unresolved.

## Findings

- `Translate(ASTDecl*)` retains 1164/1170. Actual declaration-kind enums,
  Type declarations and SymbolTableEntry/vector ownership reproduce the
  protected floor. Typed RAII diagnostic guards instead change the extent;
  none of the tested variants passes the original-length gate.
- `ParseFile()` retains 1947/2059. Comparing the relocated candidate against
  the original confirms that the first mismatch is at offset 0x50f, not
  in the compilation pipeline. The first pair of cleanup differences
  exchanges stack slots at ebp-0x124 and ebp-0x128 (also at 0x528).
  The remaining substantial differences are concentrated in stream
  construction exception cleanup (0x5d1–0x630 and later landing pads).
  Real InstructionList constructor/destructor ownership and stream aliases
  do not improve the floor. Some of these same units retain exact
  script_error and script_lex bodies.
- Combining the corrected boolean argument-format and non-array float4
  mask from TranslateCallInfo with the full translator preserves the best
  prior declaration, fragment, expression and statement scores across
  the tested configurations, without improving any of them. These are
  individual maximum scores, not a claim that one unit passes all gates.
- The real AST inheritance and SymbolTableEntry layout also reproduce
  TranslateCallInfo's 144/644. Passing the mask via a return helper or
  temporary instead of its original-style local changes the function
  extent. The direct frame access and growth-path lifetimes remain open.
- Low historical inlining limits (100, 150, 200) create out-of-line calls,
  extent changes or jump-table ownership failures. Only these sampled
  settings were tested; this is not an exhaustive compiler option search.

## Trial ledger

Scratch harnesses are in the checkout's tmp/ directory, named
vuc_*_nov27b.py. Reports are in /tmp/vuc-*-nov27b/results.json in
revcl-oracle. The counts include rejected extents, compilation failures,
repeated emitted bodies and interrupted grids, not unique valid candidates.

| Experiment | Recorded attempts | Best eligible score |
| --- | ---: | --- |
| CallInfo mask temporary | 98 | None (extent) |
| CallInfo actual class ownership | 95 | 144/644 |
| Declaration enum and Type ownership | 100 | 1164/1170 |
| Declaration typed scope guards | 112 | None (extent) |
| Historical inline policy | 19 | None |
| Inline assembler actual unit | 31 | 41/450 (below floor 44) |
| Module RTTI and list ownership | 100 | 649/673 |
| Full ParseFile cleanup owner | 18 | 1947/2059 |
| Printer semantic literals | 71 | 347/382 |
| Translator corrected CallInfo context | 12 | 1164/1170 declaration; 2100/2659 fragment; 2335/2501 expression; 2997/3749 statement |
| Type input flag union | 66 | 264/369 |
| Type vector copy contract | 13 | 516/525 |
| **Total** | **735** | **No protected improvement** |

Do not replay these source-shape grids without new evidence. In particular,
the six missing declaration bytes are still three register-choice pairs;
recovering a pair while losing other bytes is not progress. The stream
cleanup instruction ordering and concrete allocation/commit lifetimes are
better targets than further equivalent spelling changes. No acceptance
manifest, protected floor, production source or comparison rule was changed.
