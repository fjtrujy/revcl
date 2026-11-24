# TranslateConst: original boolean and float temporary lifetimes

The 290-byte original function at 0x0806bdd0 is now exact under the
separately configured Jan25 GCC 3.3.3 and GAS 2.15 candidate, with
-O2 -frename-registers. The original 17 code relocations, 13 literal
bytes and ConstLit_Data vtable identity are authenticated.

The key difference is comparing directly to a temporary MLGameString
constructed from "true", then constructing a single result string from
the conditional "1"/"0" expression. The original boolean temporary
shares the float arm's stack slot. Four different real float result
lifetimes reproduce the complete function, both with and without
constant merging. The accepted source uses a nested MLTempString
temporary and a standard strtod fallback for portable object builds;
the historical compiler uses its original glibc __strtod_internal ABI.

The 120 controls are reproducible with
vuc/probes/evaluate_translate_const_gas_nov24.py; the result file in
the oracle guest is /tmp/vuc-translate-const-gas-nov24/results.json.
Eight variants are exact, all using the direct temporary comparison
and shared conditional constructor.

The new accepted source is vuc/src/TranslateConst.cpp. The alternative
exact suite passes 4/4 functions and 1292/1292 bytes. Combined with
the unchanged default suite, 218 distinct original functions and
20,603 bytes are fully exact. Native macOS CMake and CTest 14/14 pass.
No whole linked VUC executable is claimed.
