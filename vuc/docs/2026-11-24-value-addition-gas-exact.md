# Value addition: authentic assembler feature detection

Value::operator+ at 0x0806e9b0 is now 219/219 instruction bytes,
including the original TypeConvert call relocation. Both Jan25 and
Dec06 GCC configured against GNU as 2.15 reproduce the ordinary
-O2 -frename-registers build of the existing ValueArithmeticUnit.cpp.
No source change was required. The correct vector lane order is
0,1,2,3; the previous 203/219 partial used a different order and
explicit jump alignment with the legacy compiler. Proper GAS alignment
support recovers the original control-flow and scalar-block padding.

The earlier default compiler manifests remain unchanged. With the
function-call printer, fragment reducer and value addition promoted,
the combined exact inventory is 225/298 functions, 22065 instruction
bytes (214 legacy + 11 configured, 2754 configured bytes).
