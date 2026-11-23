# VUC 2004.1 — fresh AST-module translation reconstruction

Date: 2026-11-23, active branch `vuc`.

Original function: `Translate_Translate(ASTModule*)` at `0x0806dd90`,
**673 bytes**. This function had no accepted or selected source candidate
before this experiment. It is still **UNRESOLVED** in the canonical inventory.

## What the original binary proves

- The module's three independent lists begin at AST offsets **+8**,
  **+20** and **+32**.
- Three genuine original `TranslateFragList<T>` instantiations translate
  the imports, variable declarations and other declarations into
  lists of `IR::Fragment_Data*`.
- The latter two lists are appended into the first list. Array capacity
  starts at **16** and doubles as needed. The compiler emits
  `operator new[]` and the authentic inline GNU i386 memory-copy loop.
- The function allocates a **20-byte** `IR::OrdModule_Data` object and
  deep-copies the combined list. The original linked vtable pointer is
  `0x08076040`, whose authenticated symbol is
  `_ZTVN2IR14OrdModule_DataE` at `0x08076038`. This is **not** the
  generic `IR::Module_Data` vtable.
- The C++ exception cleanup retains `operator delete` and
  `_Unwind_Resume` paths.

## Bounded source and compiler controls

The fresh ordinary C++03 source is
`vuc/probes/TranslateModuleFreshNov23.cpp`. It uses authentic list
structure, visible source-level list copying and appending, and a
real `OrdModule_Data` subclass constructor. The first attempt kept
`ASTNodeList` copying and growth out of line (367 bytes), while
legitimate inline method definitions recovered the original
`new[]` and copy instructions within the parent (587 bytes before
scoping).

Scoping the second and third temporary lists separately recovers the
original repeated stack location for the result, rather than keeping
three simultaneous results alive.

Reproducer: `vuc/probes/evaluate_translate_module_first_20261123.py`.

The batch compiled **60** variants: five genuine list/constructor/loop
source layouts under six bounded GCC 3.3.3 flag combinations and both
historical compiler snapshots. Function lengths range from **585 to
599 bytes**. None equals the original 673-byte body. Consequently,
there is **no eligible strict original-length byte score**, no new
accepted partial, and no fabricated relocation matching.

The most promising remaining discriminator is the actual historical
`ASTNodeList` inline copy/append ownership and the
`IR::OrdModule_Data` constructor's precise lifetime/exception
semantics. Further variations require real code-generation evidence:
repeating generic alignment controls will not recover the missing
source-level operations.

All new probes stay in `vuc/probes`, not the accepted CMake owners.
The full original ELF and existing 212 exact functions are unchanged;
the updated strict jump-table verifier and 663-byte IR operator
dispatch remain independently gated.

## Reproduce

```sh
limactl shell revcl-oracle -- python3 \
  /Users/fjtrujy/Projects/revcl/vuc/probes/evaluate_translate_module_first_20261123.py
```

The complete build matrix and object files are saved only in the
`revcl-oracle` VM under
`/tmp/vuc-translate-module-first-20261123/`. Those generated objects
are not copied into the repository or represented as Sony's binaries.
