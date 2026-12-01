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

## Common compiler flags

An independent Jan25 flag audit rebuilt the established exact neighboring sources, including the actual full-unit function-call assembler. BroadcastMove (416 bytes), AssembleExprReg (1315 bytes) and AssembleAssign (5110 bytes) remain exact with either default loop alignment or `-falign-loops=1`. They cannot establish the historical loop-alignment choice. AssembleModule, however, changes from its exact 89 bytes to 76 when loop alignment is disabled. The genuine AssembleFunCall in the full unit is exact at 919 bytes under the ordinary flags and changes to 894 with loop alignment disabled. Consequently the latter option was an exploratory workaround rather than an independently justified common translation-unit setting.

The retained DefaultFlags diagnostic applies `-O2 -frename-registers` to the 3704-byte source unchanged: its function has 3605 strict bytes, exact extent, both placed negation regions and all 21 exception bytes. All three historical compilers reproduce SHA-256 `2c95f503912116b4822496a6a712925e22e951d0d920715472b8d0d473f1d9a9`. Its compiler-generated alignment before the shared cleanup shifts early code by five bytes until later alignment compensates; offsets from call 86 at 2908 onward are unchanged.

The selected CanonicalFlags source removes the earlier likelihood hint from the actual final function-call/fallback predicate, allowing the ordinary compiler flags to produce **the identical relocated SHA-256 and 3704/7990 score as ExactReturn**. The original loop-alignment override is no longer needed. This is a genuine source-level correction, not binary padding. All three wrappers independently reproduce the result. The ordinary flags are compatible with established exact neighboring functions; recovering their exact source and layout in a single common translation unit remains separate unfinished work.

## Scalar first-bit ownership

In the generated-zero scalar suffix formatter, own the actual first channel bit
before constructing the temporary string and retain the individual component
text operands. The resulting source is
`AssembleExprGeneralSharedFloatScalarFirstBitDec01.cpp`. This improves the
strict match from 3704 to **3715/7990** with ordinary `-O2 -frename-registers`.
Jan25, Dec06 and period wrappers independently produce relocated SHA-256
`a1c99a03fb1de152fa08d38a21350abff90d3dc6be22a693e48990687f6e2fab`.
All 252 direct calls, the original 588-byte frame, 21-byte LSDA, 227-byte
integer and 767-byte Float4 regions, both shared continuation setups, and 54
of 57 floating-point call offsets remain intact. This is a local source
ownership hypothesis, not proof of the complete original compilation unit.

## Checked register receiver ownership

A genuine checked register match exposes the name and type fields separately.
Capturing the component string before converting the formatted register name
increases the ordinary-flags match to 3800/7990 alone, or **3811/7990** when
combined with the scalar first-bit hypothesis. The full-unit source
`AssembleExprGeneralSharedFloatCheckedRegisterDec01.cpp` independently reproduces
relocated SHA-256 `bfef9cdb8862e86b3cc0f185caf770d5db9e69cde8a6091fb0d7a79a0f1b589b`
with all three historical wrappers. The original function extent, frame, 252
ordered direct calls, exact integer and Float4 regions, both shared continuation
setups and complete LSDA are preserved.

The original ELF's four DWARF compilation units describe start.S, init.c,
crti.S and crtn.S from the startup/runtime, not IR2Asm. Their producer records
do not establish the application's compilation flags.
