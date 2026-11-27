# Unresolved frontier: relocation-verified Float4 prefix

The allocation-first `AddFloat4Members(SymbolTable&)` probe from the
shared binder predecessor experiment now has independently verified prefix
evidence. This is diagnostic only: the accepted full-function matcher and
inventory remain unchanged.

Original: 0x0804d7c0, 4538 bytes. The 4305-byte candidate matches all
284 bytes through offset 0x11b, after resolving all 138 function relocations
against original named symbols, PLT entries and unique referenced string
contents. Ten relocations fall within the matching prefix. No relocation
fields were excluded from the comparison. The first complete scalar member
insertion and the beginning of the second allocation are included.

Reproduced with the January 25 and December 6 configured GCC 3.3.3/GAS
2.15 toolchains and the archived Debian compiler object, all using
`-O2 -frename-registers -ffunction-sections`. The first difference is
at 0x0804d8dc (offset 0x11c): candidate `31 d2` (`xor edx,edx`),
original `83 7d d8 04` (`cmp DWORD PTR [ebp-0x28],4`). The next task is
recovering the genuine Type construction/alias lifetime that retains the
normalization comparison in the middle entries, rather than forcing
registers or inserting artificial instructions.

Local preserved research: `tmp/vuc-agent40/results/prefix-source.cpp`
(SHA-256 `08e6f35132ed5b1b42b0a7db8d396e2d29178dfe766c47e26aca545cff1b8062`),
`tmp/vuc-agent40/verify-prefix.py`, `tmp/vuc-agent40/results/prefix-verification.txt`.
The diagnostic script uses the existing relocation preparation helper but
is not part of the accepted match suite. Its source is the prior shared
binder candidate, not a new whole-function reconstruction.

## New trial ledger

482 recorded trials, including interrupted grids and duplicate emissions.
Local harnesses and JSON reports are preserved under `tmp/vuc-agent40/`.

| Experiment | Recorded rows |
| --- | ---: |
| Float4 constructor/source variants | 132 |
| Float4 nested Enter/width setter | 48 |
| Archived/configured compiler controls | 20 |
| Historical alignment controls | 96 |
| Integer assembler dispatch | 76 |
| Integer grouped guards and captured operands | 46 |
| Statement checker block ownership | 64 |

No new equal-extent authenticated candidate resulted. The previous closest
Float4 and integer assembler extents remain 4536/4538 and 7587/7588.
The statement checker still emits 6119 bytes with two one-byte-early jump
table destinations. The other three unresolved functions were not targeted
in this round. No artificial padding, forced registers, assembly, modified
compiler or acceptance-rule relaxation was used.

Inventory remains 283 exact (277 source, six runtime), nine partial,
six unresolved. The prefix is not included in the partial or exact totals.
