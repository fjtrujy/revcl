# November 29: register assembler and parameter Type ownership

Both GAS-configured GCC 3.3.3 snapshots independently reproduce these
original-extent checkpoints with `-O2 -frename-registers`:

| Function | Previous | Selected | Relocations | Literal bytes |
| --- | ---: | ---: | ---: | ---: |
| AssembleExprReg | 134/1315 | 177/1315 | 59 | 101 |
| CheckActualParamList | 895/2510 | 896/2510 | 167 | 144 |

The assembler candidate uses a reference channel-mask constructor, a
separate constant-type owner, reference-bound literal names and distinct
constant-kind checks. The parameter candidate models the four trailing
boolean bytes as a packed word for the Type copy constructor; this is a
provisional GNU C++03 union-layout hypothesis, not proof of original header
spelling. Both previous source recipes remain available. No comparator
relaxation or exact promotion occurred. The prior round recorded 1183
trials in `tmp/vuc-agent57/` including unsuccessful compiles and stopped
families. The scanner remains 430/450 and the fold remains 226/410.

Selected partials total 3532/29196 bytes; the exact inventory remains
283/298 including six independently recovered runtime bodies. The whole
linked ELF remains unreconstructed.
