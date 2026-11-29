# Expression checker Type constructor and reference ownership

The recovered stream-input Type constructor motivates clearing the fields before SetKind, rather than normalizing the flags in an initializer-list constructor. Three source variants reproduce the same verification JSON independently on the Jan25 and Dec06 configured historical GCC builds with the existing checker verifier and original operator tables:

| Variant | Matching instruction bytes | Extent | Authenticated instruction relocations |
|---|---:|---:|---:|
| Previous formatter return | 1564 | 19298 | 1154 |
| Type SetKind | 2112 | 19298 | 1154 |
| Type result reference | 2201 | 19298 | 1154 |
| Type check reference | 2489 | 18536 | 1144 |

The selected regional checkpoint uses the const-reference return of CheckEqual and explicit Type field initialization. Its extent differs more from the original 19262-byte function and it emits ten fewer authenticated instruction relocations; the closer-size result-reference alternative remains tracked. The verification rules, operator data layout, and strict acceptance criteria remain unchanged. The provisional Type ABI and full function semantics are not yet established.

Selected regional coverage: 8630/55568.
