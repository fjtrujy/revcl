# Unresolved predicate, growth and host-width controls — November 26

The six remaining unresolved source functions are unchanged. This round
completed 278 compiler trials without a protected partial or exact match.
No candidate was promoted solely because its extent or selected dispatch
entries were close to the original.

## Completed trials

| Scratch driver (`tmp/`) | Completed | Status |
| --- | ---: | --- |
| `vuc_stmt_growth_owner_nov26l.py` | 67 | Complete |
| `vuc_bin_pattern_probability_nov26l.py` | 71 | Interrupted |
| `vuc_stmt_diagnostic_data_nov26l.py` | 32 | Complete |
| `vuc_unresolved_elision_nov26l.py` | 36 | Complete |
| `vuc_unresolved_host_width_nov26l.py` | 30 | Complete |
| `vuc_stmt_cse_ownership_nov26l.py` | 21 | Interrupted |
| `vuc_bin_cse_value_nov26l.py` | 12 | Interrupted |
| `vuc_stmt_assign_call_owner_nov26l.py` | 9 | Interrupted |

All recorded trials compiled successfully. The generated objects, sources
and recorded result rows are in the corresponding hyphenated directories
under `/tmp` in the Lima guest. No unfinished trial is included in the
count. These are exploratory controls, not regression manifests.

## Findings

- **Statement checker:** the original-size 6119-byte model still has
  relative dispatch differences `[0,0,0,0,0,0,-1,0,-1,0]`. The growth
  method/reference/inline ownership controls, Type stream/member formatting,
  explicit last-node access, and result ownership did not resolve them.
  Direct diagnostic comparison (excluding relocation slots, not byte
  credit) finds the first three statement bodies very close to the original.
  In the assignment case the original argument setup at offset `0x3a9`
  computes the left Type address before the right; the candidate reverses
  those operations. At `0x3ec` and `0x3f3` the original initializes the
  result component and parameter through `edi`, whereas the candidate uses
  direct frame-relative stores. The remainder of the merge is structurally
  close. The stream diagnostic and subsequent register choices remain
  important. GCC's register renaming tracks per-function register usage,
  so changes to earlier natural ownership can affect later block lengths.
- **Statement checker CSE:** `-fno-cse-follow-jumps` yields 6119 bytes
  with `[0,0,0,0,0,2,1,2,1,2]`; additionally disabling CSE skip blocks
  yields `[0,0,0,0,0,1,0,1,0,1]`. These are evidence that real compiler
  optimization influences the accumulated displacement, not improvements
  under the protected gate. The sampled combinations of CSE controls and
  source variants did not reproduce all ten entries.
- **Integer/float binary assemblers:** historical GCC's i386 backend
  selects the mov-based prologue when the target supports it and its
  estimated active instruction count is below the expensive-function
  threshold. `__builtin_expect` is already present in an authenticated
  accumulator predicate, so real expression-kind/operator-kind/complete
  pattern probability variants were evaluated. None of the 71 completed
  trials reproduced the original mov prologue or an authenticated match.
  The existing 7587/7588 and 9255/9258 candidates remain provisional.
- **Member initializer and elision controls:** no exact extent was
  authenticated by changing real copy-elision, implicit inline template
  or constant merging policies. The allocation-first model remains
  preferable for studying the original instruction order despite its
  larger extent discrepancy. Avoid treating the 4536-byte candidate's
  length as evidence of correct ordering.
- **Host-width control:** replaying five current source models with the
  independent 32-bit-host GCC 3.3.3 build and Debian GCC 3.3.5, each with
  default/4/8 jump alignment, did not authenticate any new function.
  The expression checker reaches 19292 bytes with jump alignment 4 but
  still differs from the original 19262-byte extent; this is not credit.
- **Parser:** the remaining unexplained allocation is a 40-byte
  `ASTFuncDecl` versus the current 36-byte source layout. The extra member
  must be identified from real behavior rather than adding speculative
  padding. The original constructor zeroes the result pointer at `+0x20`;
  the existing layout models that field. The independent grammar/table
  checkpoint remains unchanged.

The protected counts remain 253 exact source functions, six exact runtime
bodies, 33 authenticated partials, and six unresolved functions. No
comparator, production source, accepted manifest or generated inventory
has changed. Continue with new semantic evidence, not repetitions of
these controls.
