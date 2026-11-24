# ListFile::Generate original-length recovery

The original function at 0x0805a610 has a bool result, an input stream
failure check and an EOF-controlled loop. Each iteration initializes a
256-byte character buffer to the empty string, reads a newline-delimited
line and appends a named std::string to the line vector. Success and
failure have separate stream destruction paths.

The original constant at 0x08072cd0 contains exactly 256 zero bytes.
The selected candidate contains this real initialized array, not
synthetic padding. All 256 bytes and 58 code relocations authenticate
with the strict comparator. The selected candidate matches 1104/1206
bytes using -O2 -frename-registers and the GAS-configured Jan25 GCC.

Source: vuc/probes/ListFileGenerateGasNov24.cpp.
Experiment: vuc/probes/evaluate_listfile_generate_gas_nov24.py.
The genuine existing source unit remains unchanged to preserve exact
ListFile siblings. This provisional source is not exact acceptance.

The separate configured-GAS partial regression suite passes 4/4
checkpoints, 4156/4293 bytes, with zero regressions.
