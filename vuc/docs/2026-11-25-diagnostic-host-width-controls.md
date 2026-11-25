# November 25: diagnostic register allocation and native-host GCC control

The active protected candidates are unchanged:
`script_error(char const*)` 155/161 bytes (15 relocations, six
literal bytes), and `Translate(ASTDecl*)` 1164/1170 bytes
(61 relocations, two literal bytes, five jump-table targets).

## Completed negative controls

- The January historical compiler with GAS 2.15 was exercised across
  107 interacting scheduling, register-renaming, target-tuning and
  optimization flag combinations for the diagnostic stream expression.
  Best authenticated score: 155/161. The default differences are at
  offsets 42, 48, 99, 105, 131, 137; enabling the first scheduling pass
  changes them to 99, 105, 117, 120, 131, 137, not an improvement.
- Another 143 declaration cases tested natural stack Pop contracts,
  destructor ownership and allocation expression lifetimes. The best
  authenticated score remains 1164/1170. None should replace the
  selected source.
- The register-renaming dump confirms three temporary-register choices
  in the diagnostic stream path. No instruction or register forcing,
  padding, original byte substitution, or matcher relaxation was used.

The oracle reports are in
`/tmp/vuc-script-error-flag-interactions-nov25/results.json` and
`/tmp/vuc-decl-stack-contract-20261125/results.json`.
The local scratch drivers are
`tmp/vuc_script_error_flag_interactions_nov25.py` and
`tmp/vuc_decl_stack_contract_20261125.py`.
The diagnostic compiler RTL is in
`/tmp/vuc-script-error-rtl-20261125/diagnostic.cpp.28.rnreg`.

## Independent compiler host-width control

The established January GCC executable is a 64-bit-host cross compiler.
A separate build from the same January historical source, with the
already documented modern-host compatibility fixes only, tests whether
the original 32-bit-host compiler environment affects the last register
choices. The configuration uses i686-pc-linux-gnu for build, host and
target, GCC/G++ -m32 for the host tools, and GAS 2.15. It does not
replace the existing oracle or claim authenticated Debian 0pre3 identity.

Scratch directory in the oracle:
`/tmp/vuc-gcc333-jan25-host32-gas215`. The generated host configuration
reports SIZEOF_LONG=4 and both GAS max-skip alignment and SHF_MERGE
support. No change to the established acceptance manifests is justified
without a strictly authenticated gain.

## Verification

217 Python unit tests passed. The inventory before the host-width
comparison is 252 exact, 24 experimental and 22 unresolved symbols;
56,224 verified original-offset instruction bytes. Whole-ELF matching
is unavailable.

### Result

The build completed. `cc1plus` is an ELF32 i386 host executable,
reporting GCC 3.3.3 20040125 (prerelease). Replaying the 24 active
experimental symbols authenticated every existing partial at the same
score. Legacy literal manifests were also tested with
`-fno-merge-constants` where the configured assembler changes section
layout; three initial default-flag comparisons rejected their literal
mapping, then authenticated at the protected score with the unmerged
literal option. No new exact functions or byte gains.

The replay driver is `tmp/vuc_host32_replay_nov25.py`; the full
comparison is in `/tmp/vuc-host32-replay-nov25/results.json` in the
oracle. The new executable is diagnostic only and remains separate
from both established historical compiler snapshots. The host-width
hypothesis did not account for any of the remaining differences with
these source candidates and compiler version.
