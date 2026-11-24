# Fragment canonicalization: corrected environment ownership

The original reducer at 0x08050460 inserts constant definitions into
globalEnv but clears localEnv before reducing a function body. Correct
the earlier globalEnv.clear() hypothesis and use the genuine typed hash
node constructor recovered in statement canonicalization. The selected
ordinary -O2 -frename-registers build matches 222/224 bytes, with all
11 original relocations and both environment identities authenticated.
Only offsets 168 and 171 differ (EAX versus EDX in the function-body
null test). The original 78/224 legacy checkpoint remains reproducible.
The configured suite passes 8/8, 5187/5349 bytes.
See CanonizeFragmentLocalEnvNov24.cpp and its configured partial manifest.

## Exact follow-up

Retaining the real statement reducer before the fragment reducer in
CanonizeStmt.cpp changes the historical compiler's allocation context
and recovers both remaining bytes. Both configured snapshots now match
224/224 with ordinary -O2 -frename-registers, while the existing 608-byte
statement reducer still passes its legacy compiler recipe. The selected
configured fragment checkpoint is promoted to the exact manifest.
The stand-alone partial source and manifest remain for reproduction.
