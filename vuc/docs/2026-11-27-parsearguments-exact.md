# Argument parser: exact original text unit

`ParseArguments(int, char**)` at `0x0805b3e0` now reproduces all 777
instruction bytes with 50 relocations and 413 shared literal bytes.
The previous protected checkpoint was 207/777. The winning source is
`src/ParseArgumentsRecoveredOwner.cpp`, accepted in the archived exact
suite by `config/parseargs_exact_nov27.json`.

The original option loop already matched closely. The implicit output
filename must be reloaded from `argv[options + 1]` rather than the
previously loaded local input pointer. The output selection condition
is `argc > options + 3`, without the artificial prediction hint from
the partial probe. The unhinted condition restores the original branch
ordering and implicit-output block alignment. Trial 16 of
`tmp/vuc-agent29/parse-branch.py` verified the entire function with the
archived frontend and ordinary `-O2 -frename-registers -finline-functions`.
Earlier trials reached 567, 569 and 593 bytes; the remaining mismatch
was primarily the three-byte placement difference at offset 0x19d.
No code-byte edits or comparator modifications were used.

The original compilation unit also owns the three initialized pathname
buffers and three uninitialized option flags. Their genuine definitions
restore the original `_GLOBAL__I_inputFileName` wrapper name. The final
recipe adds `-fno-zero-initialized-in-bss` for the file-backed pathname
buffers, preserving the code match. The exact suite verifies the three
256-byte data objects against the SAME compiled object. Their offsets
are 0, 0x100, 0x200 in .data, and the iostream initializer plus three
option flags occupy consecutive offsets 0 through 3 in .bss. These
relative positions agree with the original named objects.

## Complete text unit gate

`config/units/ParseArguments.json` verifies the original contiguous
text range 0x0805b390 through 0x0805b71e inclusive:

| Body | Bytes |
| --- | ---: |
| Static iostream initializer | 66 |
| ParseArguments | 777 |
| Iostream cleanup | 16 |
| Global initialization wrapper | 31 |
| Inter-function alignment | 21 |
| Total | 911 |

Both archived frontend recipes (period GAS and GAS 2.15) pass this
complete text gate. Both rebuilt snapshots emit a 748-byte parser
before the final global-owner consolidation, even with period libc
headers. The archived frontend is therefore required for this closure.
The older configured partial remains protected. Complete object/ELF
section equality, unwind metadata, and final link remain outstanding;
the owner stays match-only until overlapping declarations are reconciled.

The lvalue binder trials did not improve its protected 461/911 floor.
Scratch experiments are retained under `tmp/vuc-agent29/`; the prior
partial probe has not been overwritten.

Inventory: 274 source-exact functions (69,141 bytes), six runtime-exact
bodies (234 bytes), 280/298 total exact, 12 partials (4,108/32,413 bytes),
and six unresolved functions. No whole-executable score is claimed.
