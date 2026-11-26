# Integer mnemonic ownership and unresolved follow-up

After protecting the assignment assembler, the unresolved-only experiments
continued with statement checker translation-unit ownership, floating-point
operand capture, float4 member construction, expression checker result
ownership, and integer binary assembler construction.

The closest new integer candidate is
`vuc/probes/AssembleBinOpIntMnemonicValueNov26.cpp`.
Passing the arithmetic mnemonic by value and restoring the historical
glibc `__strtol_internal` conversion gives a 7587-byte function on
both configured GCC 3.3.3 snapshots (January 25 and December 6, GAS 2.15)
with `-O2 -frename-registers -falign-jumps=4`.
The original is 7588 bytes. This is an extent observation, not an
authenticated partial or an instruction-byte score.

Remaining semantic differences include repeated register-name copies and
emission tails: original comparison and arithmetic paths share more
InstructionList calls. Investigate actual pattern capture and shared
operation results instead of adding padding or weakening the comparator.

## Negative controls

| Experiment | Recorded trials | Outcome |
| --- | ---: | --- |
| Statement checker shared translation unit | 55 | No authenticated match |
| Float4 member type accessors and constructors | 78 | No authenticated match |
| Floating-point assembler captured values | 61 | No authenticated match |
| Expression checker nested result ownership | 20 | No authenticated match |
| Integer assembler register ownership | 25 | No authenticated match |
| Integer mnemonic ownership | 51 | No authenticated match |
| Integer immediate conversion | 36 | 7587-byte candidate |
| Integer immediate ownership | 29 | No authenticated match |
| Integer register copy ownership | 9 | No authenticated match |

The counts include stopped searches, not exhaustive proofs of the
absence of a match. The local experimental scripts and compiler objects
remain in the scratch workspace. No candidate from these controls was
added to the protected manifest.
