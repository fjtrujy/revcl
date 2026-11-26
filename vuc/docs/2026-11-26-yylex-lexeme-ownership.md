# November 26: full Flex scanner exact through genuine NUL-transition ownership

The original yyFlexLexer::yylex at 0x08060810 is now byte-exact:
1698/1698 instruction bytes, 55 genuine relocations, 115 verified
literal bytes, and all 65 original switch destinations (260 bytes).
Both GAS-configured GCC 3.3.3 snapshots (January 25 and December 6)
independently reproduce the result.

## Recovered source and compiler context

The previous 1617/1698 candidate used the same compressed DFA and
token action dispatch. Saving the lexeme pointer in a local const char*
before each of the four MLGameString constructions recovered 76 bytes.
The intermediate 1693/1698 source is retained as
vuc/probes/YyLexLexemeOwnerNov25.cpp and its former selected manifest
vuc/config/yylex_recovered_actions_partial_nov25.json. The five remaining
differences were at offsets 1496, 1502, 1505, 1645 and 1659, all register
encodings in last-match buffer recovery and the virtual LexerError call.

The successful owner is vuc/src/YyLexRecoveredOwner.cpp. It compiles
the genuine, previously exact yy_try_NUL_trans implementation before
yylex. GCC 3.3 then chooses the original register allocation.
-ffunction-sections retains genuine named ELF relocations between these
methods so that the existing strict verifier can authenticate the call
against the linked original address. This is a verified reconstruction
recipe, not proof that Sony originally used this flag or this source
ordering. No matcher modification, ASM, forced registers, or artificial
padding was introduced. The neighboring NUL transition also independently
matches 161/161 with eight original relocation sites under both
snapshots. Its existing accepted legacy source and manifest stay unchanged.

The owner overlaps the existing NUL-transition source, so CMake
enrolls it in VUC_HISTORICAL_MATCH_SOURCES, not the portable object
library. Full scanner class consolidation, original DFA table ownership
and whole linked ELF reproduction remain future work.

## Reproduction

From the repository root in the historical Linux guest:

```sh
for snap in jan25 dec06; do
  c=/tmp/vuc-gcc333-$snap-gas215-configured/g++-$snap-gas215-configured
  "$c" -O2 -frename-registers -ffunction-sections \
    -c vuc/src/YyLexRecoveredOwner.cpp -o "/tmp/vuc-yylex-exact-$snap.o"
  python3 vuc/scripts/match_probe.py \
    --object "/tmp/vuc-yylex-exact-$snap.o" \
    --config vuc/config/yylex_exact_nov26.json
  python3 vuc/scripts/match_probe.py \
    --object "/tmp/vuc-yylex-exact-$snap.o" \
    --config vuc/config/yy_try_nul_trans_oct13_probe.json
done
```

## Negative controls and evidence

The preceding round inspected 42 lexeme-owner, 189 final cursor/error
and 96 inheritance/action-order recipes (327 total); none improved
1693/1698. The November 26 storage-class controls (43), EOF/default
control structure (63), whitespace and rule flow (36), inline buffer
accessor (16), and historical skeleton nesting (8) likewise did not
improve the selected score in the inspected results. Placing EOF/default
before EOB shifted the two error-register differences to offsets 1380
and 1385 rather than reducing the mismatch count.

The genuine neighbor test reached exact at case 10 (mask 2, before
yylex, original signed table declaration). The prior ten results
were nonexact. Other running sweeps were stopped after exact verification.
Scratch scripts and result JSON are in tmp/vuc_yylex_*_nov26.py and
the Linux guest /tmp/vuc-yylex-*-nov26/results.json; they are diagnostic
experiments, not acceptance inputs. The historical skeleton reference
was Debian flex 2.5.4a-3:
https://sources.debian.org/src/flex/2.5.4a-3/flex.skl
The full original generated lexer source is not authenticated.

Current inventory: 253 exact functions (38,977 instruction bytes),
23 selected partials (17,328/24,466 bytes) and 22 unresolved symbols.
Whole-executable equality remains unavailable.
