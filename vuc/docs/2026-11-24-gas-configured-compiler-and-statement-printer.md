# GAS feature detection and statement printer reconstruction

## Compiler configuration

The previous January 25 GCC 3.3.3 build was configured without a usable
target assembler. Its configuration log reported "assembler alignment
features... none", and its generated auto-host.h did not define
HAVE_GAS_MAX_SKIP_P2ALIGN, HAVE_GAS_BALIGN_AND_P2ALIGN or HAVE_GAS_SHF_MERGE.
Consequently it generated unconditional alignment and a single read-only
literal section even when the historical assembler was supplied at runtime.

The new bootstrap script configures the same authenticated source archive
with --with-gnu-as and --with-as pointing at the real GAS 2.15 wrapper.
The normal configure probes enable all three feature macros. No compiler
optimization code or generated instructions are edited. The original
compiler build and its checkpoints remain unchanged. This is still a
historical compiler candidate, not proof of the original Debian compiler's
exact identity.

Example (inside the oracle guest):

```sh
cd /Users/fjtrujy/Projects/revcl
root="$HOME/.cache/vuc-toolchain"
sh vuc/scripts/bootstrap_jan25_gcc_gas215.sh \
    "$root/gcc333-jan25" "$root/binutils215/tool-bin/as" \
    "$root/gcc335/root/usr/include/c++/3.3" \
    /tmp/vuc-gcc333-jan25-gas215-configured

compiler=/tmp/vuc-gcc333-jan25-gas215-configured/g++-jan25-gas215-configured
python3 vuc/probes/evaluate_gas215_configured_nov24.py --compiler "$compiler"
python3 vuc/scripts/match_partial_checkpoints.py --compiler "$compiler" \
    --manifest vuc/config/gas_configured_partial_candidates.json \
    --baseline vuc/config/gas_configured_partial_checkpoints.json \
    --out /tmp/vuc-gas-configured-checkpoint-nov24
```

## Authenticated results

| Original function | Matching bytes | Code relocations | Literal bytes | Jump-table bytes |
| --- | ---: | ---: | ---: | ---: |
| Print(ASTStmt*, ostream&) | 2204/2231 | 151 | 53 | 40 |
| Bind(ASTFunCall*, SymbolTable&) | 300/304 | 23 | 65 | 0 |

Both functions independently reproduce their original size with strict
relocation and original data verification. The statement printer includes
nine guarded statement cases and an invalid-kind exit. Its ten-entry
switch table is at 0x08072fb0. The old compiler produced 2263 bytes with
default alignment; 38 original-size controls all failed jump-table
authentication. The correctly configured compiler achieves 2204 bytes
using genuine inline function-call printing, with no alignment overrides.

The function-call binder previously had a 300/304 overlap but 16 unowned
literal-alignment bytes prevented authentication. GAS SHF_MERGE support
places the long diagnostic string in its own mergeable section, and the
strict comparator now authenticates all 65 literal bytes without mapping
any padding. Disabling mergeable constants reproduces the earlier failure.

The previous expression, declaration and lvalue printer partials retain
1081/1089, 833/844 and 759/765 bytes, respectively, under the new compiler.
The existing exact suite was not migrated to the new toolchain.

The two additional candidates are tracked in a separate manifest and
checkpoint floor (2504/2535 bytes). They are not yet counted in the default
selected manifest or exact suite; use the explicit command above to check
them. This avoids silently mixing toolchain configurations.

## Negative controls and outstanding work

The five reproducible matrices completed 412 compilations:

- Statement printer: 76 source ownership, scope and alignment controls.
- Declaration translator: 128 scope, result ownership and alignment controls.
  Original extent 1170; closest old-compiler result 1169. The new compiler
  reaches 1171 in one control. Neither is an authenticated match.
- Inline assembly binder: 108 scanner, construction and inline controls;
  another 56 position and vector ownership controls. Original extent 450.
  A 455-byte candidate preserves the five original call targets. The
  452-byte variant introduces constructor/push_back calls absent in the
  original and is not a valid match.
- GAS-configured compiler: 44 controls, including the prior printer and
  function-call binder checkpoints. 25 compile to authenticated original
  extents (including repeated controls).

No synthetic instructions, forced registers, padded source structures for
code matching or relaxed comparator acceptance were introduced. The
research-only sources retain provisional layouts and are not part of
the native or exact build.

The next step is to inspect the remaining 27 statement-printer and four
binder bytes for genuine source-level ordering changes, and check whether
the same corrected compiler configuration helps other unresolved functions.
