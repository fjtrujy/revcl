void main() {
    int a = 1;
    int b = 2;
    asm {
        iadd a, b, vi00
        iadd b, a, vi00
    }
}
