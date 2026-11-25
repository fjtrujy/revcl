# ListFile stream context recovery

Correctly configured GAS and genuine neighboring ListFile methods improve
WriteToFile (0x0805abc0) from 875/1071 to 1001/1071 original-offset bytes
with 58 authenticated relocations and six literal bytes. Generate
(0x0805a610) improves from 1104/1206 to 1114/1206 when compiled after the
stream writer, with all 58 relocations and the original zero-filled array
authenticated. Both use ordinary -O2 -frename-registers. The two selected
contexts remain distinct experimental probes; no claim of exact source-unit
ownership or complete ELF equivalence is made.

All six configured partial checkpoints pass. Combined coverage remains
235 exact functions (25,223 bytes), 25 authenticated partials
(12,165/15,434 bytes) and 38 unresolved symbols.
