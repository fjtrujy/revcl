// Provisional original-length scanner checkpoint with a shared word helper.
#include <vector>
#include <cstring>
#include "../src/MLGameString.h"
struct SymbolTableEntry;
struct AsmVariable { unsigned offset; SymbolTableEntry *symbol; };
template<> void std::vector<AsmVariable>::_M_insert_aux(iterator,const AsmVariable &);
struct ASTAsmStmt {
    unsigned header[3];
    MLGameString source;
    std::vector<AsmVariable> variables;
    const char *Text() const { return source.c_str(); }
    std::vector<AsmVariable> &Variables() { return variables; }
};
struct SymbolTable { SymbolTableEntry *Find(const MLGameString &,bool); };
extern int currentPosition,linePosition,wordPosition;
char line[1024]={},word[1024]={};
const char *GetNextWord(const char *);
static inline __attribute__((always_inline)) const char *SkipSpace(const char *p) {
    for (;;) {
        char c=*p;
        switch(c) {
        case '\t': case '\n': case ' ': break;
        case '\0': default: return p;
        }
        ++currentPosition; ++p;
    }
}
static inline __attribute__((always_inline)) const char *GetNextLine(const char *p) {
    p=SkipSpace(p);
    linePosition=currentPosition;
    char *dest=line;
    for (;;) {
        char c=*p;
        switch(c) {
        case '\0': case '\n': goto done;
        default: break;
        }
        *dest=c; ++currentPosition; ++p; ++dest;
    }
done:
    *dest=0; return p;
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
static inline __attribute__((always_inline)) void BindWord(ASTAsmStmt *stmt,SymbolTable &symbols) {
    SymbolTableEntry *entry=symbols.Find(MLGameString(word,false),false);
    if (entry) {
        AsmVariable variable={wordPosition,entry};
        stmt->Variables().push_back(variable);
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
        goto test_operand;
        do {
            operand=GetNextWord(operand);
            BindWord(stmt,symbols);
            operand=SkipSpace(SkipDelimiters(operand));
        test_operand:;
        } while (*operand);
    }
}
