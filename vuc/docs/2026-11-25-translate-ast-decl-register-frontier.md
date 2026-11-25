# November 25: declaration translation register-renaming frontier

The protected Translate(ASTDecl*) checkpoint remains 1164/1170, with
61 relocations, two literal bytes and five original jump-table targets.
No new exact function or authenticated instruction-byte gain was obtained
in this round. The previous source and manifest remain unchanged.

## Register-chain evidence

The six differences are three independent register substitutions, each
affecting two instruction-encoding bytes (function-relative offsets):

| Offsets | Original | Candidate | Operation |
| --- | --- | --- | --- |
| 366, 369 | edx | edi | decrement and store diagnostic-stack length on null return |
| 879, 886 | ecx | edx | calculate and pass allocation byte count in third case |
| 1154, 1157 | edi | esi | decrement and store diagnostic-stack length on exception cleanup |

The historical GCC -da dump is under /tmp/vuc-decl-rtl-final in the
oracle, specifically TranslateASTDeclNearExactNov25.cpp.28.rnreg.
Disabling register renaming produces 1169 bytes, not the required 1170.
The default i686 tuning reproduces the protected result. No register
binding, compiler modifications, instruction substitution or verifier
relaxation was attempted.

## Experiment ledger

Each report is under /tmp/vuc-<name>-nov25/results.json in the oracle.
Counts include rejected wrong-size and jump-table candidates.

| Name | Cases | Best authenticated bytes |
| --- | ---: | --- |
| decl-neighbor-owner | 42 | 1164/1170 |
| decl-case-helpers | 84 | 1164/1170 |
| decl-final-owner-flags | 111 | 1164/1170 |
| decl-case-order | 120 | 1164/1170 |
| decl-return-owner | 100 | 1164/1170 |
| decl-register-accessors | 60 | 1164/1170 |
| decl-stack-prediction | 81 | 1164/1170 |
| frag-decl-register-helpers | 48 | 2096/2659 |

Adjacent expression translation preserves the six-byte score and permits
authentication of the shared switch section. The adjacent lvalue
translation changes allocation but scores worse. The full 120 switch
case permutations, shared return owners, genuine case helpers and stack
branch likelihoods do not improve the protected result. Transferring the
by-value name preparation to fragment translation also yields no gain.

These are negative controls, not accepted replacements. Future work should
focus on causally different pre-renaming RTL liveness, or another function,
rather than repeating these source permutations. The recovered source
and existing verifier remain unchanged.

Inventory remains 252 exact, 24 experimental and 22 unresolved; 56,224
verified original-offset instruction bytes across accepted and partial
functions. Whole-executable matching is unavailable.
