# Resume VUC — current reconstruction workflow

Continue in the existing REVCL checkout, on branch `vuc`. On the Mac the
workspace is `/Users/fjtrujy/Projects/revcl`. Verify the branch and Git
status before editing. Do not create another worktree, clean pre-existing
untracked files, push, or merge into main.

Read the current [README](../README.md), [function byte-match inventory](../docs/FUNCTION_BYTE_MATCH_STATUS.md),
[function status TSV](../config/function_status.tsv) and the most recent
dated research notes. These are authoritative; older handoffs are
historical snapshots.

The November 24 checkpoint has 231 exact functions (23,626 instruction
bytes), 29 partials and 38 unresolved symbols of 298 named text functions.
The entire executable is not yet linked or verified. Recompute metrics
from the current manifests rather than assuming this dated count.

Use genuine historical C++03 source, real class layouts and template/source
unit ownership. No inline ASM, binary patching, artificial padding,
forced registers or relaxed comparator checks. Reproduce every original
instruction byte and authenticate relocations and referenced data.

The Linux Lima guest `revcl-oracle` has two GCC 3.3.3 snapshots configured
against GAS 2.15:
- `/tmp/vuc-gcc333-jan25-gas215-configured/g++-jan25-gas215-configured`
- `/tmp/vuc-gcc333-dec06-gas215-configured/g++-dec06-gas215-configured`

Retain the older `/tmp/vuc-binutils215/g++-jan25-as215` wrapper for the
legacy regression suite. Use the README's combined reproduction procedure.
Do not compile a combined list under one compiler recipe or double-count
historical partials promoted by the configured compiler.

Prioritize the closest remaining functions from the generated report.
As of this checkpoint: Instruction arena cleanup 45/46; statement-list
translator 116/119; function-call binder 300/304; module binder 548/552.
Avoid replaying exhausted equivalent expressions; try authentic source
unit context and new function families, and preserve verified partial gains.

After every verified improvement:
1. Update the appropriate exact or partial manifest and protected checkpoint.
2. Run its regression suite and the Python/native tests.
3. Regenerate `config/function_status.tsv` and
   `docs/FUNCTION_BYTE_MATCH_STATUS.md` using both compiler-specific reports.
4. Update the current README status and dated research notes; preserve
   historical notes as dated evidence.
5. Commit locally, with exact and partial statistics distinguished from
   whole-ELF equality.
