# IR2Asm source-unit coexistence checkpoint

The protected general expression assembler now matches 3841/7990 original
instruction bytes (previously 3811). The source is probes/units/IR2Asm.cpp.
It is an experimental unit, not yet a complete linked reconstruction.

One common compilation recipe is -O2 -frename-registers -fuse-cxa-atexit
-ffunction-sections. The original static initialization body at 0x08051ae0
registers destructor callback 0x080541a0 with __cxa_atexit; the two startup
symbols can therefore be checked independently of expression compilation.
Function sections permit authentic section-relative relocations for original
local functions. This does not establish original compiler options uniquely,
nor reproduce the original section placement or complete link.

The by-value Register channel and ConstExpr constructor arguments agree
with the recovered assignment ownership. The generic array offset and
statement constant clone use the ConstExpr copy constructor. These changes
preserve the frame (588 bytes), exact 21-byte LSDA, 252 ordered direct calls,
227-byte integer and 767-byte Float4 negation regions at original positions,
and both shared emission continuations. The relocated general-function
SHA-256 is af959fcc4c49d90f62e776ae22f1e46fbbe1a03f2011e9bc9f5ebedf8209d024.
All three historical compiler wrappers reproduce it.

| Member | Exact bytes / original extent |
| --- | ---: |
| Static initialization | 59/66 |
| BroadcastMove | 406/416 |
| AssembleExprReg | wrong extent (1303 vs 1315) |
| General Assemble | 3841/7990 |
| AssembleModule | 89/89 |
| Destructor callback | 16/16 |
| AssembleFunCall | 919/919 |
| Fragment Assemble | 457/457 |
| Statement Assemble | 1654/1654 |
| AssembleAssign | 5110/5110 |
| Global initialization wrapper | 31/31 |

Seven already-exact bodies coexist, without increasing the project exact
function count. Ten original-length members have a combined 12582/16748
relocated byte score. The eleventh member is excluded from that score.
Run the existing match_unit.py with config/units/IR2Asm.json to reproduce
the strict floors; the separate general diagnostic additionally checks
the protected structure. The original complete function layout and
the linked ELF remain unverified.

Earlier independent memory matching experiments included invalid generated
pointer declarations; these were corrected before the 188 valid checked
branch variants. No branch variant surpassed the protected baseline.
Direct unindexed temporary construction moves mask evaluation before
GenTmp, but expands the frame from 588 to 604 bytes and shifts the
later protected regions. The named temporary retains the exact frame.
The independent indexed first-bit formatter improved the previous
checkpoint slightly but did not improve the combined constructor candidate.
