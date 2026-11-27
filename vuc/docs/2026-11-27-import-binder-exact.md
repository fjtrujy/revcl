# Import binder: byte-exact shared Binder owner

`Bind(MLGameString&, SymbolTable&)` at `0x0804cd30` now matches all
2691 instruction bytes (94 relocations, 323 authenticated shared literal
bytes), up from the protected 2405/2691 checkpoint. The recovered
compilation unit is `src/BinderRecoveredOwner.cpp`. The older
`probes/units/Binder.cpp` and its partial manifest remain as historical
research evidence, but are no longer selected as the active checkpoint.

Two source corrections close the entire remaining 286-byte gap:

- The 1024-byte register-name buffer belongs inside the `$` variable-import
  branch, after the Type has been parsed and its parameter flag cleared.
  The old declaration alongside the token buffer placed the reused Type
  temporary and the register-name buffer at different stack offsets.
- The missing-module diagnostic writes its first literal with a standalone
  `std::cout` expression, then inserts the module name and suffix in a
  second expression. The original does not use the first insertion's
  returned stream for the second insertion. This restores the diagnostic
  path and subsequent exception-cleanup offsets.

The first combined targeted trial (`tmp/vuc-agent28/import-target.py`,
oracle `/tmp/vuc-agent28-import-target/0.cpp`) reproduced the body with
no differences. Compiler flags remain `-O2 -frename-registers
-fuse-cxa-atexit -ffunction-sections`. No inline assembly, instruction
patching, synthetic predecessor functions, or matcher modifications are
involved.

The archived Debian compiler with the period assembler, the archived
frontend with GAS 2.15, and both rebuilt historical GAS-configured
frontends independently reproduce this result. The shared Binder
coexistence gate retains all 19 existing function floors and raises the
import binder floor to 2691. Fourteen original function bodies coexist
exactly in this object; other members, including the Type reader and
Binder module entry, retain separate stronger selected manifests.
The original full Binder translation unit is not yet accepted as a
complete linkable unit. The recovered owner therefore stays match-only.

The accepted body is now in `gas_configured_exact_candidates.json`;
its former partial floor is removed from the selected configured
partial list and baseline, not silently lowered. Canonize and scanner
experiments from this round did not yield another exact closure.

Inventory: 273 source-exact functions (68,364 instruction bytes), six
runtime-exact bodies (234 bytes), 279/298 exact in total, 13 selected
partials (4,315/33,190 bytes), six unresolved. No whole-ELF match is
claimed.
