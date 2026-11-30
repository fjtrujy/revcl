# AssembleAssign — return-slot ownership and fixed-kind constructors

The original function at `0x08054da0` occupies 5110 bytes. The protected
strict original-offset checkpoint advances from 921 to **1171/5110**.
The previous source and the original-frame alternative remain available;
only the best strict recipe contributes to the selected partial inventory.

| Recipe | Strict bytes | Frame | Audited slot arguments | LSDA bytes |
| --- | ---: | ---: | ---: | ---: |
| FieldLifetimeNov30 | 921 | 0x198 | 29/35 | 25/34 |
| ReturnSlotsNov30 | 1171 | 0x188 | 35/35 | 28/34 |
| OriginalFrameSlotsNov30 | 1113 | 0x198 | 35/35 | 28/34 |

Both new recipes retain 5110 bytes, 214 authenticated relocations, 216
verified literal bytes, five exception records and the shared landing pad
at +0x13e4. A read-only disassembly audit tracks symbolic stack addresses
through LEA, MOV and argument stores for the 17 assembler/broadcast calls.
The 35/35 count covers the recovered target, input and hidden result
addresses; it is not runtime semantic verification.

The scalar constructor now initializes the fixed discriminator 4 rather
than copying it from an arbitrary input object. The best strict source
uses a width reference and a genuine inline ScalarValue helper with a
local Register target and a returned Assemble result. A separate generic
AssembleRegisterTarget helper narrows target lifetime. The indexed store
captures its cast operand before allocation and distinguishes the live
memory type receiver from the captured type field. The original-frame
alternative also restores the Float4 fixed-kind copy constructor (kind 3),
narrows the source-name reference to its nonzero-width branch, and binds
the destination Register temporary by reference. These are source-level
hypotheses; no forced registers, inline assembly, artificial padding or
matcher changes were used.

## Exception table

Each row contains decimal function-relative start, length, landing pad and
action. The first two records are now exact in both candidates.

| Original | ReturnSlotsNov30 | OriginalFrameSlotsNov30 |
| --- | --- | --- |
| 307,436,0,0 | 307,436,0,0 | 307,436,0,0 |
| 774,5,5092,0 | 774,5,5092,0 | 774,5,5092,0 |
| 798,194,0,0 | 801,199,0,0 | 801,212,0,0 |
| 1017,5,5092,0 | 1031,5,5092,0 | 1044,5,5092,0 |
| 1041,4069,0,0 | 1061,4049,0,0 | 1071,4039,0,0 |

The vector protected call remains 14 bytes late in the strict candidate
and 27 bytes late in the original-frame alternative. The scalar protected
call starts at the correct offset 774 (+0x306).

## Reproduction

Both GAS-configured snapshots and the archived period compiler independently
reproduce each recipe with `-O2 -frename-registers`. Relocated function SHA256:

- ReturnSlotsNov30: `11319d12421c579cf293ac2a4a5307af1e60d1cc28f67693d16c54a3aa53b428`
- OriginalFrameSlotsNov30: `96272e44ee6ad400645f1adae4127c58fac1cf70ad22c44941c718ab01060d07`

The separate mapped non-padding diagnostics are 3529/5090 (108 rejected
transfer bytes) and 3228/5090 (138 rejected transfer bytes), respectively.
These are not strict original-offset coverage. Seven trial families logged
711 variants, of which 183 received strict original-length scores. Neighboring
unit context did not improve the protected score; the earlier genuine
compilation-unit diagnostic remains unchanged.

## Next work

Start with the 1113-byte original-frame alternative, retaining both fixed-kind
constructors and all recovered slot addresses. Investigate vector copy
construction and argument ordering between the second and fourth exception
records, then reconcile the remaining memory-channel evaluation and local
lifetimes. Preserve the 1171-byte strict floor independently. Neither recipe
is exact and the complete linked ELF remains unavailable.
