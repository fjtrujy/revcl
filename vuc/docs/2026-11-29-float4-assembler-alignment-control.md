# Float4 assembler alignment control

The existing captured-operands source with `-O2 -frename-registers
-falign-jumps=16` authenticates 247 complete instruction bytes, versus 244
with `-falign-jumps=8`. Both configured historical GCC builds reproduce
identical records, including all 444 authenticated instruction relocations.
The candidate extent grows from 9276 to 9300 bytes (original 9258); this
is not an extent improvement, strict partial, or evidence of the original
compiler's alignment setting. The previous recipe remains available.

The wider trial families covered expression result ownership, parser
assignment construction and identity reductions, Float4 member temporary
lifetimes, assembler operand references and register construction, and
statement assignment/merge scheduling. None of those variants exceeded
their protected baselines in this pass. The archived period GCC also
reproduces the 6105/6119 statement checker checkpoint, with the same
14 differing bytes. Trial scripts, negative results, and independent
validation records are preserved locally under `tmp/vuc-agent65/`.
