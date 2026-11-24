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

static inline bool IsSpace(char ch)
{
    return ch == ' ' || ch == '\t' || ch == '\n';
}
static inline bool IsVariableEnd(char ch)
{
    return ch == ',' || ch == '.' || ch == '[' || IsSpace(ch) || ch == 0;
}
static inline const char *GetNextLine(const char *input)
{
    while (IsSpace(*input)) {
        ++currentPosition;
        ++input;
    }
    linePosition = currentPosition;
    char *out = line;
    while (*input && *input != '\n') {
        *out++ = *input++;
        ++currentPosition;
    }
    *out = 0;
    return input;
}
static inline void NormalizeLine(char *out)
{
    const char *input = line;
    for (;;) {
        while (IsSpace(*input)) {
            ++currentPosition;
            ++input;
        }
        int length = 0;
        while (!IsSpace(input[length]) && input[length]) ++length;
        if (!length) break;
        std::memcpy(out, input, length);
        out += length;
        *out++ = ' ';
        input += length;
    }
    *out = 0;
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
            std::memcpy(dest, text + previous, it->offset - previous);
            dest += it->offset - previous;
            const char *reg = it->symbol->registerName.c_str();
            int size = std::strlen(reg);
            std::memcpy(dest, reg, size);
            dest += size;
            int length = 0;
            while (!IsVariableEnd(text[it->offset + length])) ++length;
            previous = it->offset + length;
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
        NormalizeLine(buffer);
        std::strcpy(line, buffer);
        instructions.Add("%s", line);
    }
}
