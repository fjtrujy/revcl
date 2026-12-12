#ifndef VUC_SYMBOL_TABLE_ENTRY_H
#define VUC_SYMBOL_TABLE_ENTRY_H
#include "Type.h"
#include "MLGameString.h"
#include <vector>

struct SymbolTableEntry
{
    Type type, returnType;
    Type GetType() const { return type; }
    MLGameString name;
    std::vector<Type> params;
    MLGameString registerName;
    SymbolTableEntry(const Type &t, const MLGameString &n)
        : type(t), returnType(), name(n), registerName("", false)
    {
    }
    SymbolTableEntry(const Type &t, const MLGameString &n, const std::vector<Type> &p)
        : type(t), returnType(), name(n), params(p), registerName("", false)
    {
    }
};
#endif
