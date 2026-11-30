# BindInlineAsm: exact scanner-buffer owner recovery (2026-11-30)

## Result

`BindInlineAsm` at `0x08050d30`, 450 bytes, is now 450/450 exact. The previous protected checkpoint was 430/450. The successful candidate is `vuc/src/BindInlineAsmRecoveredOwner.cpp`, configured by `vuc/config/bind_inline_asm_exact_nov30.json`. The normal strict matcher independently verifies all 450 bytes, 22 relocations, the three-byte `%s` literal and the two 1,024-byte initialized scanner data objects, using each of the Jan25 GAS-configured, Dec06 GAS-configured and archived period compilers. Flags: `-O2 -frename-registers -fno-zero-initialized-in-bss`.

## Discovery

The previous owner had raw `char line[1024]` and `char word[1024]` objects. The unmatched function-relative offsets were `0xe2..0xf1`, `0xf5`, `0xf7`, `0x10b`, `0x10d`. The original clears EBX before GetNextWord, loads the word address in EDX after that call and zeros EAX for Find; the old candidate hoists the word address into EBX and uses ECX/EDX for the false arguments. The rest of the scanner loops, insertion and epilogue were already correct. Baseline GCC RTL confirmed a register-renaming/scheduling mismatch, not a missing semantic branch.

The winning experiment (buffer-class trial 38, parameters `[0,2,2,0,0,0]`) uses an ordinary same-size object containing the character array and const/non-const pointer conversion operators. Clear the complete object via `memset(&line, 0, sizeof(line))` and `memset(&word, 0, sizeof(word))`; use `line.bytes[0]` for the end check and `static_cast<const char*>(word)` for the string constructor. This source representation preserves the logical operations and changes the compiler's register allocation to reproduce the original call sequence exactly. No inline assembly, explicit hard registers, forced byte emission or matcher modification is involved.

## Search ledger

Started at approximately 11:58 CET; exact candidate found at 12:12 CET (about 14 minutes, before the 30-minute search limit). Recorded cases include rejected compilations and strict-validation failures; the strict-valid column counts successfully compared cases, not distinct code sequences.

| Experiment family | Recorded cases | Strict-valid | Best bytes |
| --- | ---: | ---: | ---: |
| API contracts and declarations | 341 | 325 | 430 |
| Compiler flags | 216 | 128 | 430 |
| Reset ownership and placement | 281 | 194 | 430 |
| Value ownership / temporary lifetimes | 229 | 128 | 430 |
| Shared translation-unit context | 58 | 58 | 430 |
| Control flow / statement order | 52 | 22 | 430 |
| Scanner buffer representation | 39 | 25 | **450** |
| Total | **1216** | **880** | **450** |

Earlier aliasing controls could reproduce the first two call setups but regressed the stack frame/prologue and Find setup (387/450; stack-boundary control 389/450). API, flags, reset placement, lifetime and control-order searches did not exceed the protected baseline. The shared-unit controls separately demonstrated simultaneous 711/711 GenInlineAsm and 135/135 GetNextWord with 392/450 BindInlineAsm, but not a fully exact unit. Rejects included changed function sizes, extra relocations and invalid source variants. None were promoted. Stop all exploratory jobs after the exact discovery.

Local reproduction evidence: `tmp/vuc-agent71/bind_*.py`, `tmp/vuc-agent71/results/*/results.json`, `tmp/vuc-agent71/results/buffer-class/38.cpp`, `tmp/vuc-agent71/results/exact-*/candidate_summary.json`. Historical guest retains raw RTL and objects under `/tmp/vuc-nov30-bind/`.

## Scope and caveats

The scanner-object class is a successful source hypothesis, not proof of the original class name or declaration. The original `line` and `word` have local linkage; this candidate has global definitions, and the original local GetNextWord linkage has not yet been recovered in the same exact unit. The candidate is therefore a historical match-only owner, not a portable link input. It overlaps existing scanner globals and contains a neighboring generator hypothesis; the previously accepted GenInlineAsm and GetNextWord recipes remain untouched. Data manifests authenticate the same object’s 2,048 scanner bytes without double-counting data identities in the aggregate data inventory. Full translation-unit and linked-ELF equivalence are still separate tasks.

Promotion removes this function from the protected partial suite while retaining the historical partial source and manifest. Next nearest protected partial: Canonize_FoldExpr, 226/410 bytes.

The winning candidate's fresh Jan25 RTL dump (`/tmp/vuc-nov30-bind/exact-rtl/`) confirms that basic block 20 renames the false lookup argument into EAX, the word address into EDX and the false constructor argument into EBX. Independent disassembly confirms that all three are scheduled at the original offsets. This supports the register-lifetime explanation rather than a change in scanner semantics.

## Regression validation

- Both complete GAS-configured exact suites: 55/55 functions, 49,163/49,163 bytes.
- Both configured partial suites: 16/16 authenticated checkpoints, 11,347/38,084 bytes, zero regressions. These suites also retain older recipes for promoted functions and are not the unique-function inventory.
- Native CMake build and CTest: 14/14; Python unit tests: 250/250.
- New binder recipe also verified independently using the archived compiler. Full legacy and archived suites were not rerun.

Full configured regression reports are retained under `tmp/vuc-agent71/results/full-*`.
