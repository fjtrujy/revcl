// Recovered source-level line and operand scanning for BindInlineAsm.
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
};
struct SymbolTable { SymbolTableEntry *Find(const MLGameString &,bool); };
extern int currentPosition,linePosition,wordPosition;
char line[1024]={};
char word[1024]={};
const char *GetNextWord(const char *);

static inline __attribute__((always_inline)) const char *GetNextLine(const char *input)
{
    while (*input=='\t' || *input=='\n' || *input==' ') {
        ++currentPosition;
        ++input;
    }
    linePosition=currentPosition;
    char *out=line;
    while (*input && *input!='\n') {
        *out++=*input++;
        ++currentPosition;
    }
    *out=0;
    return input;
}

void BindInlineAsm(ASTAsmStmt *stmt,SymbolTable &symbols)
{
    const char *input=stmt->source.c_str();
    currentPosition=0;
    __builtin_memset(line,0,sizeof(line));
    __builtin_memset(word,0,sizeof(word));
    for (;;) {
        input=GetNextLine(input);
        if (!line[0]) break;
        currentPosition=linePosition;
        const char *operand=line;
        while (*operand!='\t' && *operand!=' ' && *operand) {
            ++currentPosition;
            ++operand;
        }
        ++currentPosition;
        ++operand;
        while (*operand) {
            operand=GetNextWord(operand);
            SymbolTableEntry *entry=symbols.Find(MLGameString(word,false),false);
            if (entry) {
                AsmVariable variable={wordPosition,entry};
                stmt->variables.push_back(variable);
            }
            while (*operand==',' || *operand=='[') {
                ++currentPosition;
                ++operand;
            }
            while (*operand=='\t' || *operand=='\n' || *operand==' ') {
                ++currentPosition;
                ++operand;
            }
        }
    }
}
