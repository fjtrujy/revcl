# Fragment-list translation: two exact template instantiations

The real pointer-list Resize/Add implementation recovered earlier from
the expression binder also reproduces both declaration fragment-list
instantiations:

| Address | Instantiation | Exact bytes | Relocations |
| --- | --- | ---: | ---: |
| 0x0806e0a0 | TranslateFragList<ASTVarDecl *> | 240/240 | 2 |
| 0x0806e190 | TranslateFragList<ASTDecl *> | 240/240 | 2 |

The earlier legacy-compiler partials were each 110/240. The key changes
are a genuine Resize method that publishes the new allocation before
copying the previous contents, restores capacity and length, and
Add(const T &) with post-increment of the length. The ordinary for loop
calls Add directly with the result of TranslateFrag. No assembly, forced
registers, fake dependencies or byte patching are used.

The accepted source is vuc/src/TranslateFragLists.cpp, a separate
compilable reconstruction owner. Both historical GCC snapshots configured
against GAS 2.15 reproduce all six configured exact manifests using the
recorded flags (1772/1772 bytes); the original 214-function exact suite
remains unchanged. Combined: 220 disjoint exact identities, 21083 bytes.
The older partial entries are retained for the old compiler only and
must not be counted as additional partially recovered identities.

Reproduction:
    python3 vuc/scripts/match_candidates.py --compiler /tmp/vuc-gcc333-jan25-gas215-configured/g++-jan25-gas215-configured --manifest vuc/config/gas_configured_exact_candidates.json --out /tmp/vuc-gas-exact-fraglists-nov24

The evaluator evaluate_translate_frag_list_resize_nov24.py also tests
other real growth, append and loop ownership variants. Its first
ordinary configuration recovered both functions. An independent
statement-list control batch did not improve the prior 60/119 checkpoint.
Native CMake compilation and 14/14 CTest tests passed.
The complete linked executable is not yet verified.
