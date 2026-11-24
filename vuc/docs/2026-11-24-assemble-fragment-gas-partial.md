# Fragment assembler: original-length authenticated recovery

Assemble(IR::Fragment_Data*, InstructionList&) at 0x08054550 now matches
408 of its 457 original instruction bytes. The configured GAS Jan25
compiler reproduces the original extent with ordinary -O2
-frename-registers. All 25 code relocations and 51 read-only literal
bytes are independently authenticated.

The original macro path reads the argument list, body, ending label
and name through their actual field lifetimes. Keeping these genuine
references alive before checking the body, and using descending
kind guards, recovers the original dispatch and macro-building shape.
The selected source is vuc/probes/AssembleFragmentGasNov24.cpp.

The replay evaluator evaluate_fragment_call_info_gas_nov24.py compiles
prior source hypotheses against the corrected toolchain. The two
original-length fragment candidates matched 370 and 408 bytes.
The call-information translation remains a structural hypothesis;
no wrong-sized candidate is counted. Results:
 /tmp/vuc-fragment-call-info-gas-nov24/results.json (oracle guest).

The separate partial regression suite passes five functions,
4564/4750 bytes, with no regressions.
