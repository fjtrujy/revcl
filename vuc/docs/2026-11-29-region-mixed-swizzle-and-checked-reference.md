# Mixed swizzle and checked-result ownership

Both GAS-configured historical GCC snapshots reproduce the new experimental
region records independently, without changing the verifier's acceptance rules.

| Function | Previous | Selected | Candidate extent |
| --- | ---: | ---: | ---: |
| AddFloat4Members | 301 | 329 | 4369/4538 |
| Check(ASTExpr*) | 778 | 788 | 19313/19262 |

Using the existing inline AddMember helper for xy and xz instead of separately
named string temporaries changes the member-construction lifetime model.
Binding the return of CheckEqual to a const Type reference preserves the
checked result and changes the expression checker's local ownership.
All 138 and 1154 instruction relocations remain authenticated, respectively.
The checker retains its separately verified operator data and Type name
table; unresolved dispatch references remain excluded.

Selected region total increases by 38 to 9940/61687. Nine protected strict
partials and the exact inventory remain unchanged. All 248 unit tests pass.
Both previous selected recipes remain available. No complete linked ELF claim.
