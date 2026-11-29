# Float4 assembler register channel reference

The `AssembleBinOpFloat4` regional experiment uses a `const unsigned &` channel argument in the inlined `IR::Register` constructor. With `-O2 -frename-registers -falign-jumps=16`, the candidate authenticates 254 complete instruction bytes, compared to 247 for the prior value-argument source. Candidate extent decreases from 9300 to 9288 (original 9258); all 444 instruction relocations remain authenticated.

Both Jan25 and Dec06 configured historical GCC builds independently reproduce the same verification JSON. The older source and manifest remain available. This is a provisional ABI hypothesis, not proof of the original constructor signature, and not strict function acceptance. The error-path type and other source semantics remain provisional.

The selected regional inventory is 7600/55568 bytes across five functions. No strict checkpoint is replaced by this result.
