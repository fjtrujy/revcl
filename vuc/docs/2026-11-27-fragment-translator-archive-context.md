# Fragment translator: four remaining instruction bytes

The historical GCC 3.3.3 Debian frontend, using the common options
`-O2 -frename-registers -finline-functions`, now reproduces 2655 of the
2659 instruction bytes in `TranslateFrag(ASTDecl*)` at `0x0806d2c0`.
The previous protected checkpoint was 2545 bytes (+110 bytes recovered).

The new source is `probes/TranslateFragmentArchiveOwnerNov27.cpp` and its
manifest is `config/translate_frag_archive_owner_partial_nov27.json`.
The source is intentionally a partial translator ownership probe, not a
complete original translation unit. In particular, the incomplete lvalue
translator is not defined in this probe. The previous probe remains available.

## Source changes and verification

- Retain the genuine neighboring translator bodies, including CallInfo,
  the real vector member and iostream context.
- Use the parameter-name factory's guarded `i < decls.Size()` iteration.
- Take the function-name reference before forming the temporary string.
- Retain the newly constructed function fragment in a typed local result
  before returning it, preserving the original cleanup lifetime.

These changes produced successive scores of 2574, 2631, 2651 and 2655.
The final candidate verifies all 98 relocations and 128 shared jump-table
bytes, with 39 verified literal bytes (the previous probe verified 42 in a
different literal-owner context). Both archived assembler wrappers and
both configured rebuilt GCC snapshots reproduced the 2655-byte result.
The independent `Translate(ASTDecl*)` body still scores 1164/1170 in this
context. No comparator changes, inline assembly, or binary modifications
were made.

The remaining mismatches are at zero-based offsets 404, 407, 2602, 2605
(0x194, 0x197, 0xa2a, 0xa2d). They are two register-encoding pairs in
scope cleanup: the normal-return decrement/store and exception-path
decrement/store use different registers. The control flow is not missing.

The concurrent hash-copy list-owner checkpoint (commit `0aa21861`) has
three unmatched instruction bytes, 163/166. The archived compiler
independently reproduced that score, but additional real owner,
constructor, parameter and copy-contract experiments did not close it.

At checkpoint time, 664 recorded candidate trials had been inspected across
the fragment, declaration, hash-copy and Type-reader searches (including
rejected, repeated and interrupted variants). No new exact function was
found. Both configured partial suites pass 20/20 with 14,293/43,531
verified instruction bytes and no regressions. The combined inventory
selects 11,610/41,164 bytes across 19 partial functions. All 235 unit tests
and the CMake candidate-manifest check pass.
