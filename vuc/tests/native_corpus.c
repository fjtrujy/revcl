/* Deterministic bounded compiler-input corpus. Valid C99, no host RNG. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint32_t random_state = UINT32_C(0x5eed1234);
static uint32_t next_random(void)
{
    random_state ^= random_state << 13;
    random_state ^= random_state >> 17;
    random_state ^= random_state << 5;
    return random_state;
}

static FILE *open_case(const char *kind, unsigned number)
{
    char path[80];
    if (snprintf(path, sizeof path, "%s_%05u.c", kind, number) >= (int)sizeof path)
        exit(2);
    FILE *file = fopen(path, "wb");
    if (!file) { perror(path); exit(2); }
    return file;
}

static void finish_case(FILE *file)
{
    if (ferror(file) || fclose(file) != 0) exit(2);
}

int main(void)
{
    static const char *seeds[] = {
        "void main() { int a=1; int b=2; a=a+b; }",
        "int f(int a) { return a+1; } void main(){ int x=f(2); }",
        "void main(){ float4 a[3]; float4 b; b=a[1]; a[2]=b; }",
        "void main(){ int a=1; while(a<4){ if(a==2) break; a=a+1; } }",
        "void main(){ float4 v; asm { move.xy v.xy, vf00\n } }",
        "void main(){ for(int i=0;i<4;i=i+1){ if(i==2){} else {} } }"
    };
    static const char *insertions[] = {
        "{", "}", "(", ")", "[", "]", ";", "/", "*", "+", "-", "!", "@", "\"", "\n",
        "const ", "void ", "break ", "0x", "1e+", "\xff", "\0", "\r", "\f"
    };
    unsigned index, item;
    for (index = 0; index < 320; ++index) {
        const char *seed = seeds[index % (sizeof seeds / sizeof *seeds)];
        size_t length = strlen(seed);
        size_t position = next_random() % (length + 1);
        size_t span = 1 + next_random() % 8;
        unsigned mode = next_random() % 4;
        FILE *file = open_case("mutation", index);
        fwrite(seed, 1, position, file);
        if (mode == 0) {
            const char *insertion = insertions[next_random() % (sizeof insertions / sizeof *insertions)];
            size_t bytes = strlen(insertion);
            fwrite(insertion, 1, bytes ? bytes : 1, file);
        } else if (mode == 1) {
            position += span;
            if (position > length) position = length;
        } else if (mode == 2) {
            fwrite(seed + position, 1, length - position < span ? length - position : span, file);
        } else {
            finish_case(file);
            continue;
        }
        fwrite(seed + position, 1, length - position, file);
        finish_case(file);
    }
    static const unsigned depths[] = {32, 64, 100, 150, 180, 200, 256, 512, 1024, 4096, 12000};
    for (index = 0; index < sizeof depths / sizeof *depths; ++index) {
        unsigned depth = depths[index];
        FILE *file = open_case("parens", depth);
        fputs("void main(){ int a=", file);
        for (item = 0; item < depth; ++item) fputc('(', file);
        fputc('1', file);
        for (item = 0; item < depth; ++item) fputc(')', file);
        fputs("; }\n", file); finish_case(file);
        file = open_case("chain", depth);
        fputs("void main(){ int a=1; a=a", file);
        for (item = 0; item < depth; ++item) fputs("+1", file);
        fputs("; }\n", file); finish_case(file);
        file = open_case("unary", depth);
        fputs("void main(){ int a=1; a=", file);
        for (item = 0; item < depth; ++item) fputs("- ", file);
        fputs("a; }\n", file); finish_case(file);
        file = open_case("block", depth);
        fputs("void main(){", file);
        for (item = 0; item < depth; ++item) fputc('{', file);
        fputs("int a=1;", file);
        for (item = 0; item < depth; ++item) fputc('}', file);
        fputs("}\n", file); finish_case(file);
    }
    static const char *extra[] = {
        "void main(){ void a; a=1; }", "void main(){ int a=1; a[0]=1; }",
        "void main(){ float a=1.0; a.x=1.0; }", "void main(){ int a[2]; a[0][1]=1; }",
        "void main(){ int a=1; a(); }", "void main(){ void a; asm { nop a\n } }",
        "void main(){ return; }", "void main(){ int a=1; for(;;){} }",
        "void main(){ int a=1; a = a / 0; }", "void main(){ float4 v; v.x = 1.0; v.q = 2.0; }",
        "void main(){ int a=1; a = int(a); }", "void main(){ int a=1; asm foo { nop } }",
        "void main(){ int a=1; @ }", "void main(){ int a=1; }\xff"
    };
    for (index = 0; index < sizeof extra / sizeof *extra; ++index) {
        FILE *file = open_case("extra", index);
        fputs(extra[index], file); finish_case(file);
    }
    return 0;
}
