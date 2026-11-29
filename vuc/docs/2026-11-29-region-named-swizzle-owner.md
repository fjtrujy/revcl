# Float4 member swizzle string lifetime

The named swizzle string owner improves the selected experimental region
score from 292 to 301 bytes, with an extent of 4385/4538 instead of 4305/4538.
Both historical GAS-configured compiler snapshots reproduce all 138
instruction relocations and the same source-bound region record. The original
allocation-first candidate remains available: original call order indicates
allocation before string construction, so the named local lifetime is an
experimental comparison, not an accepted reconstruction of that ownership.
No protected partial or exact acceptance is claimed. The verifier is unchanged.
