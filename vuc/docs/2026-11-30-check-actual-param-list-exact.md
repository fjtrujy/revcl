# November 30: actual parameter checker byte-exact closure

`CheckActualParamList` at 0x08061a20 now reproduces 2510/2510 bytes on
both GAS-configured GCC snapshots and the archived period compiler.
The accepted source is `src/CheckActualParamListRecoveredOwner.cpp`,
manifest `config/check_actual_param_list_exact_nov30.json`, flags
`-O2 -frename-registers`. All 167 relocations and 144 literal bytes
are authenticated. The previous protected checkpoint was 896/2510.

## Structural diagnosis

The previous packed-copy implementation had the original extent but a
0xbc-byte local frame, compared with 0xcc in the original. A read-only
relocated instruction audit mapped 1865 non-padding bytes and rejected
49 control-transfer bytes. The original Check(ASTExpr*) result occupies
`[ebp-0x38]`; at the common loop tail (+0x4a9) all four words are copied
into `[ebp-0x28]`. The extra 16-byte object was missing from the source
model. This is the genuine result of the same equality checker used by
the already byte-exact statement checker, rather than a synthetic local.

The winning shape restores ordinary implicit memberwise copying of the
three unsigned fields and four bool fields of Type, explicitly extracts
the array bit into a bool, and returns the stream from each formatter
branch. The equality helper returns a Type value:

```cpp
static inline __attribute__((always_inline)) Type CheckEqual(
    const Type &actual,const Type &expected)
{
    if(actual.flags!=expected.flags)
        ErrorPrefix() << "): type '" << actual << "' must be equal to '"
                      << expected << "'" << std::endl;
    return actual;
}
```

The final loop simply calls the genuine equality checker:

```cpp
for(int i=0;i<Min((int)params.size(),args.Size());++i) {
    CheckEqual(Check(args[i]),params[i]);
}
```

The historical compiler retains the real return object even when the
returned value is discarded. Initial discovery used an explicit
`return Type(actual)` and a reference-bound result; eight follow-up
controls established that neither spelling is necessary. The simpler
combined control 6 matches all 2510 bytes on all three compilers.
Removing the explicit array boolean gives 872/2510 bytes, returning
the input stream instead of the resulting stream changes extent to
2542, and the packed-copy hypothesis changes extent to 2531. This restores the original 0xcc frame,
by-value formatter copies, stack slots and all argument scheduling.
No packed union, dummy local, forced register, inline assembly, artificial
padding, binary modification or matcher relaxation is necessary.
This is a plausible reconstructed source contract, not proof of the
original source spelling. Preserve the earlier partial recipes as history.

## Experiments

Local generators and results are in `tmp/vuc-agent85/` and
`tmp/vuc-agent85/results/`. Winning trial `equal-owner/4`, shape
`[0,3,3,1,4,0]`, is independently verified with full headers and at the
permanent source path. The other formatter sweep tops out at 937 strict
bytes. The two families recorded 59 generated source/flag trials,
including unsuccessful compiles, rejected extents and repeated code;
six original-length strict comparisons completed.

| Family | Trials | Strict comparisons |
| --- | ---: | ---: |
| equal-owner | 5 | 1 |
| formatter-owner | 54 | 5 |
| Total | 59 | 6 |

## Unwind and integration

The original FDE has a null LSDA pointer. All three candidate objects
have no LSDA augmentation and reproduce the normalized decoded FDE
rules, including relative advances and saved registers. Raw linked
`.eh_frame` bytes are not claimed exact. The source remains a historical
match-only owner pending semantic-checker translation-unit consolidation.
The other independently accepted checker recipes remain unchanged.

The eight additional contract controls completed six strict comparisons,
bringing the total to 67 trials and 12 strict comparisons. The accepted
simplified source reproduces the entire `.text` section of the initial
verified object on all three compilers.

## Validation

Both GAS-configured exact suites pass 59/59 functions, 55052/55052
bytes. Both partial suites pass 12/12 experiments, 9925/32195 bytes,
zero unverified candidates and zero regressions. All 254 unit tests
pass, the native CMake build succeeds, and CTest passes 14/14.
The archived compiler independently verifies the new function; complete
legacy and archived suites were not rerun. The accepted inventory is
283 source exact functions (84816 bytes) and six runtime bodies (234
bytes), or 289/298 total exact bodies. Four strict partials and five
size-independent region experiments remain. Whole-ELF score is unavailable.
