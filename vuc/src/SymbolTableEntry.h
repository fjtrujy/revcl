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
    SymbolTableEntry(const Type &valueType, const MLGameString &identifier)
        : type(valueType), returnType(), name(identifier), registerName("", false)
    {
    }
    SymbolTableEntry(const Type &valueType, const MLGameString &identifier, const std::vector<Type> &parameterTypes)
        : type(valueType), returnType(), name(identifier), params(parameterTypes), registerName("", false)
    {
    }
};
#endif
