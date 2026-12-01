# General expression assembler: original placements and exception table

Recovered from the interrupted follow-up to [recursive placement](2026-12-01-assemble-general-recursive-placement.md).

The original-length MaskLifetime source compiled with the historical compiler options `-O2 -frename-registers -falign-loops=1` yields 2921/7990 strict bytes. This is retained as OriginalPlacement. The flag choice was found by a compiler-option audit, not by padding or modifying object code. The neighboring functions in the diagnostic unit do not yet match under this configuration, so this is a function-level compilation hypothesis, not proof of the original translation-unit flags.

The stronger ExactException checkpoint binds the scalar negation result by const reference and preserves the live target-channel field through a reference-taking emission helper. It raises the strict count to 2955/7990 and restores the scalar late mask read, with 52/57 original floating-point call offsets. All 252 ordered direct calls, the original 588-byte frame, 440 authenticated relocations and 885 authenticated literal bytes are preserved.

| Property | Original | RegisterReturn | ExactException |
| --- | ---: | ---: | ---: |
| Extent | 7990 | 7990 | 7990 |
| Shared recursive setup | 4102 | 4103 | 4102 |
| Protected constructor | 6241 | 6240 | 6241 |
| Shared float setup | 6539 | 6539 | 6539 |
| Cleanup landing pad | 7972 | 7972 | 7972 |
| Exception-table bytes | 21 | 17 | 21 |

The complete original LSDA rows are recovered: `[76,6137,0,0]`, `[6241,5,7972,0]`, `[6262,1728,0,0]`. The entire 227-byte integer negation region, including its shared-continuation jump, and the 767-byte Float4 region are byte-exact at original offsets. Both actual shared setup sequences and both vf00 predecessor prefixes are retained. The strict comparison is unchanged, and the complete function is still not exact.

The Jan25, Dec06 and period historical compiler wrappers reproduce the OriginalPlacement SHA-256 `5c541554a3febf79ce813bbcad4ed1496e4d715a7cd6be4908203e809f184f24` and ExactException SHA-256 `8719b8e4f506aa32c60b217a9a4a096556df2f43e2488cee72f5995b4299e264`. The latter was rebuilt from the complete translation unit rather than the reduced scratch search.

## Exact return checkpoint

`AssembleExprGeneralSharedFloatExactReturnDec01.cpp` uses a direct target return after logical-not label emission rather than a goto to the fallback copy block, and classifies the scalar generated-zero predicate as unlikely. The latter is a reconstruction hypothesis, not a confirmed original annotation. This raises the strict count to 3704/7990 (previously 2955), retaining original extent, both exact original-position typed negation regions, both shared continuation setups, the complete 21-byte LSDA, and 54/57 original floating-point call offsets. All three historical wrappers independently reproduce relocated SHA-256 `9c40ccdd5fa4a153de5c2e4f38ff81b0dcc27c92d03951ac4a94d1a99e58553b`, 440 authenticated relocations and 885 authenticated literal bytes. The other checkpoints remain independently available.
