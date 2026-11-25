// Experimental recovery of inline assembly substitution and line emission.
#include "../src/MLGameString.h"
#include <vector>
#include <cstring>

struct SymbolTableEntry {
    unsigned fieldsBeforeRegisterName[12];
    MLGameString registerName;
};
struct AsmVariable { int offset; SymbolTableEntry *symbol; };
struct InstructionList { void Add(const char *, ...); };
extern int currentPosition;
extern int linePosition;
extern char line[1024];

static inline const char *SkipWhitespace(const char *input)
{
    for (;;) {
        char c=*input;
        switch(c) {
        case '\t': case '\n': case ' ': break;
        case '\0': default: goto done;
        }
        ++currentPosition;
        ++input;
    }
done:
    return input;
}
static inline int WordLength(const char *input)
{
    int length=0;
    for (;;) {
        switch (input[length]) {
        case ' ': case '\t': case '\n': case 0: return length;
        default: ++length;
        }
    }
}
static inline int VariableLength(const char *input)
{
    int length=0;
    for (;;) {
        switch (input[length]) {
        case ',': case '.': case '[': case ' ': case '\t': case '\n': case 0: return length;
        default: ++length;
        }
    }
}
static inline const char *GetNextLine(const char *input)
{
    input=SkipWhitespace(input);
    linePosition=currentPosition;
    char *out=line;
    while (*input && *input != '\n') {
        *out++=*input++;
        ++currentPosition;
    }
    *out=0;
    return input;
}
void GenInlineAsm(MLGameString &source, std::vector<AsmVariable> &vars,
                  InstructionList &instructions)
{
    char buffer[1024];
    if (!vars.empty()) {
        const char *text = source.c_str();
        char *dest = buffer;
        int previous = 0;
        for (std::vector<AsmVariable>::iterator it = vars.begin();
             it != vars.end(); ++it) {
            AsmVariable &var=*it;
            std::memcpy(dest, text + previous, var.offset - previous);
            dest += var.offset - previous;
            const char *reg = var.symbol->registerName.c_str();
            int size = std::strlen(reg);
            std::memcpy(dest, reg, size);
            dest += size;
            int length=VariableLength(text+var.offset);
            previous = var.offset + length;
        }
        int size = std::strlen(text) - previous;
        std::memcpy(dest, text + previous, size);
        dest[size] = 0;
        source = MLGameString(buffer, false);
    }
    const char *input = source.c_str();
    for (;;) {
        input = GetNextLine(input);
        if (!line[0]) break;
        {
        const char *token=line;
        char *out=buffer;
        for (;;) {
            token=SkipWhitespace(token);
            int length=WordLength(token);
            if (!length) break;
            std::memcpy(out,token,length);
            out+=length;
            *out++=' ';
            token+=length;
        }
        *out=0;
        }
        std::strcpy(line, buffer);
        instructions.Add("%s", line);
    }
}
