# GetNextWord: original global-counter ownership

The configured Jan25 and Dec06 GCC 3.3.3 / GNU as 2.15 builds
produce 133/135 bytes at 0x080511e0 from
GetNextWordGasGlobalNov24.cpp with -O2 -frename-registers.
All five relocations to three original globals authenticate, including
the position counter, word position and word buffer. The prior
50/135 legacy-compiler checkpoint is retained.

The key source correction is direct global counter ownership. GCC
promotes currentPosition to EAX and keeps the input in ECX and
destination in EBX, without any register declarations or assembly.
Both signed-character delimiter loops now match except bytes 26 and 27:
the compiler emits cmp dl,8; jle instead of cmp dl,9; jl. The two
signed predicates agree semantically but are not byte-identical.

The scanner evaluator reproduces 108 local-counter, global-counter
and counter-reference controls (36 original local and 72 follow-up
controls). The best is global ownership with the upper-bound-first
whitespace test and switch delimiter dispatch. Another 26 configured
compiler/conditional controls and 12 range-switch controls did not
remove the remaining two differences. A legacy-toolchain alignment
control reached 123/135 but was not selected over the superior
configured compiler. No assembly, padding or comparator changes
were used. Results in oracle guest:
- /tmp/vuc-get-next-word-gas-nov24/results.json
- /tmp/vuc-get-next-word-global-gas-nov24/results.json
- /tmp/vuc-get-next-word-final-gas-nov24/results.json
- /tmp/vuc-get-next-word-range-gas-nov24/results.json

The legacy and configured suites deliberately overlap for this one
function; combined progress must count its best authenticated
checkpoint once, not both candidates. The configured partial suite
now passes 6/6 (4736/4885 bytes), with zero regressions.

## Other compiler and source controls

The Dec06 snapshot has been built independently with correct GAS 2.15
feature detection using bootstrap_dec06_gcc_gas215.sh. All four
configured exact identities also reproduce under Dec06, 1292/1292
bytes. A 36-control comparison of 12 near matches did not improve
the Jan25 scores. The original Debian compiler identity is still
unproven; these results are evidence about the two configured
snapshots rather than proof of the original build environment.

The historical CPU/optimization matrix recorded 90/100 attempted
controls on the first four targets before the session ended; the
remaining six targets completed 150 controls. No checkpoint improved.
The incomplete ten lvalue controls are not reported as executed.
The 72 module resize/copy and 32 fragment class-owner controls also
produced no improvement. Evaluator scripts retain these hypotheses
for reproducibility. Results in oracle guest:
- /tmp/vuc-gas-partial-scheduler-nov24/results.json
- /tmp/vuc-gas-partial-scheduler2-nov24/results.json
- /tmp/vuc-dec06-gas-quick-nov24/results.json
- /tmp/vuc-translate-module-resize-gas-nov24/results.json
- /tmp/vuc-fragment-class-owners-gas-nov24/results.json
