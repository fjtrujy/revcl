// Original InlineAsm.cpp file-scope static parser position counters (.bss).
static int currentPosition;
static int linePosition;
static int wordPosition;

void inline_asm_bss_anchor(int a, int b, int c) {
    currentPosition = a;
    linePosition = b;
    wordPosition = c;
}
