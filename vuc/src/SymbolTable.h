#ifndef VUC_SYMBOL_TABLE_H
#define VUC_SYMBOL_TABLE_H
#include "MLHashTable.h"
#include "MLHashFunGameString.h"
#include <vector>

struct SymbolTableEntry;
typedef MLHashTable<MLGameString, SymbolTableEntry *, MLHashFun<MLGameString>, 513> SymbolScope;
struct SymbolTable
{
    std::vector<SymbolScope> scopes;
    SymbolTable()
    {
        scopes.reserve(100);
    }
    void BeginScope();
    void EndScope();
    void Enter(const MLGameString &, SymbolTableEntry *);
    SymbolTableEntry *Find(const MLGameString &, bool);
};
#endif
