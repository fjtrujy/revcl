# Recover exact functions by replaying historical partials

Correct GAS feature detection restores the original limited-skip alignment
without modifying GCC or injecting padding. Replaying the retained partial
source candidates found three additional exact functions beyond Value
division and string conversion:

| Function | Original address | Previous | Exact | Relocations | Literal bytes |
|---|---|---:|---:|---:|---:|
| Scope vector reserve | 0x0804ec50 | 183 | 241 | 5 | 54 |
| ConcatenateBinOp | 0x080507c0 | 223 | 346 | 20 | 44 |
| AssembleBinOp | 0x0805a3f0 | 162 | 193 | 4 | 0 |

The reserve body is emitted by the genuine ScopeVectorLifecycle owner.
ConcatenateBinOp and AssembleBinOp are now compiled from vuc/src. Both
historical snapshots reproduce the complete original instruction sequences.
The first two use -O2 -frename-registers -fno-merge-constants; the third
uses -O2 -frename-registers. The old partial recipes are preserved as
historical evidence, not counted twice in the combined exact inventory.

The replay_partial_gas_configured_nov24.py script retains the replay
approach. Candidate alignment flags are removed or preserved as controls,
with constant-merging controls. All accepted scores pass the unchanged
strict comparator, not a raw instruction overlap approximation.
