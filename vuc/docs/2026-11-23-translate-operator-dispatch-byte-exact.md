# VUC 2004.1 — byte-exact 14-way IR operator dispatch

Date: 2026-11-23, branch `vuc`.

## Result

Original function: `Translate(ASTBinExpr::Operator, Type, unsigned int, unsigned int)`
at **0x0806e310**, original **663-byte** function.

The genuine C++03 reconstruction in `vuc/src/TranslateOperatorDispatch.cpp`
is **663/663 byte-exact** when compiled using the recovered January 2004
GCC 3.3.3 and GNU as 2.15 with `-O2 -frename-registers`.

The strong authentication gates independently verify:

- all **663** relocated instruction bytes, at their original offsets;
- all **39** external relocations, including original `operator new(unsigned
  int)`, `Translate(Type const&, unsigned int, int)`, and the 14 original IR
  operator-class C++ vtable symbols;
- all **56 bytes** of the **14-entry relocated jump table** at original
  `.rodata` address `0x08076000`, including *each* destination within this
  exact original function;
- the original addresses, sections and sizes of all 14 vtable objects,
  authenticated directly against the original ELF symbol table.

The candidate is listed in the strict
`vuc/config/exact_candidates.json` manifest, with its complete source,
flags and relocation provenance declared in
`vuc/config/translate_operator_dispatch_exact_probe.json`. It is also a
portable CMake OBJECT target source, without linking its incomplete VUC
dependencies into an executable.

## Reconstruction insight

The binary's original case indices, verified by its jump table and 14
independent vtable references, are:

| Input operator | IR constructor | IR kind | Operand |
|---|---|---:|---|
| 0 | `Add_Data` | 13 | recursive `Translate(Type,...)` |
| 1 | `Sub_Data` | 12 | recursive |
| 2 | `Mul_Data` | 11 | recursive |
| 3 | `Div_Data` | 10 | recursive |
| 4 | `Eq_Data` | 7 | recursive |
| 5 | `NEq_Data` | 6 | recursive |
| 6 | `Gt_Data` | 5 | recursive |
| 7 | `Lt_Data` | 4 | recursive |
| 8 | `Gte_Data` | 3 | recursive |
| 9 | `Lte_Data` | 2 | recursive |
| 10 | `And_Data` | 1 | no operand |
| 11 | `Or_Data` | 0 | no operand |
| 12 | `BitwiseAnd_Data` | 9 | no operand |
| 13 | `BitwiseOr_Data` | 8 | no operand |

There were two decisive C++03 source-order choices:

1. Evaluate `Translate(type, channels, allocation)` *before* entering
   `operator new`, using a genuine local operand value instead of the
   nested `new Data(Translate(...))` expression. This reproduces the
   original call order and enables the original single EBX save.
2. Initialize the IR kind in the real `Operator_Data(unsigned)` base
   constructor, **before** initializing the derived operand pointer. The
   compiler naturally emits the exact original `kind`, `vtable`,
   `operand` store ordering and shares the original case tails.

The first version that initialized `kind` in each derived constructor's
body had a **703-byte** function even though it implemented the correct
switch. Moving this real ownership to the base constructor produced
**663 bytes**, with all offsets exact. The resulting source is ordinary
object-oriented C++03: no inline ASM, no fixed-register variables,
no patched instructions, no artificial GCC dependency and no copied
original binary bytes.

## Strict handling of switch tables

The existing `match_probe.py` authenticated whole `.rodata` literal
sections as raw strings. A compiler-generated jump table is different:
the object file contains *section-relative code offsets* with 14
`R_386_32` relocations, while the original linked ELF contains their
absolute target addresses.

The dedicated `relocation_jump_tables` verification resolves each
candidate entry from its authentic `.rel.rodata` relocation to the
function's original address and compares it with the original linked
entry. It rejects unexpected section sizes, missing entries, wrong
relocation types, out-of-function targets, mismatched destinations or
unmapped vtables. The extra table verifier never changes or masks any
instruction byte and leaves the previous literal string authentication
unchanged.

The original source and archive remain untouched. This is a
**function-level byte-exact milestone, not full linked-ELF parity**.

## Reproduce

Inside the existing `revcl-oracle` Linux guest:

```sh
compiler=/tmp/vuc-binutils215/g++-jan25-as215
repo=/Users/fjtrujy/Projects/revcl
"$compiler" -O2 -frename-registers \
  -c "$repo/vuc/src/TranslateOperatorDispatch.cpp" \
  -o /tmp/vuc-translate-operator-promoted.o
python3 "$repo/vuc/scripts/match_probe.py" \
  --object /tmp/vuc-translate-operator-promoted.o \
  --config "$repo/vuc/config/translate_operator_dispatch_exact_probe.json"
python3 "$repo/vuc/probes/evaluate_translate_operator_switch_20261123.py"
```

The special investigative probe tests both historical GCC snapshots and
additional alignment control variants; its outputs are in the VM's
`/tmp/vuc-translate-operator-switch-20261123/`.

The independent full exact-candidate acceptance suite and native CMake
compilation must pass before any branch promotion or eventual whole-binary
release. VUC still has many unresolved functions and cannot yet be linked
as a complete Sony VUC replacement.
