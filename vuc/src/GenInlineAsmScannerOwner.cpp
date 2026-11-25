// Historical match-only source owner: GenInlineAsm is byte-exact.
// BindInlineAsm remains a provisional neighboring reconstruction.
// Do not link the overlapping ABI declarations into the portable library.
#include "MLGameString.h"
#include <vector>
#include <cstring>

struct SymbolTableEntry {
    unsigned fieldsBeforeRegisterName[12];
    MLGameString registerName;
};
struct AsmVariable { unsigned offset; SymbolTableEntry *symbol; };
struct InstructionList { void Add(const char *, ...); };
extern int currentPosition;
extern int linePosition;
extern char line[1024];
extern int wordPosition;
extern char word[1024];
const char *GetNextWord(const char *);

template<> void std::vector<AsmVariable>::_M_insert_aux(iterator,const AsmVariable &);
struct ASTAsmStmt {
    unsigned header[3];
    MLGameString source;
    std::vector<AsmVariable> variables;
    const char *Text() const { return source.c_str(); }
    std::vector<AsmVariable> &Variables() { return variables; }
};
struct SymbolTable { SymbolTableEntry *Find(const MLGameString &,bool); };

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
    for (;;) {
        char c=*input;
        if (c==0 || c=='\n') break;
        *out=c;
        ++currentPosition;
        ++input;
        ++out;
    }
    *out=0;
    return input;
}
static inline __attribute__((always_inline)) const char *SkipMnemonic(const char *p) {
    currentPosition=linePosition;
    for (;;) {
        char c=*p;
        switch(c) {
        case '\0': case '\t': case ' ': goto done;
        default: break;
        }
        ++currentPosition; ++p;
    }
done:
    ++currentPosition;
    return p+1;
}
static inline __attribute__((always_inline)) const char *SkipDelimiters(const char *p) {
    for (;;) {
        char c=*p;
        switch(c) {
        case ',': case '[': break;
        default: return p;
        }
        ++currentPosition; ++p;
    }
}
void BindInlineAsm(ASTAsmStmt *stmt,SymbolTable &symbols) {
    const char *input=stmt->Text();
    currentPosition=0;
    __builtin_memset(line,0,sizeof(line));
    __builtin_memset(word,0,sizeof(word));
    for (;;) {
        input=GetNextLine(input);
        if (!line[0]) break;
        const char *operand=SkipMnemonic(line);
        while (*operand) {
            operand=GetNextWord(operand);
            SymbolTableEntry *entry=symbols.Find(MLGameString(word,false),false);
            if (entry) {
                AsmVariable variable={wordPosition,entry};
                stmt->Variables().push_back(variable);
            }
            operand=SkipWhitespace(SkipDelimiters(operand));
        }
    }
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
