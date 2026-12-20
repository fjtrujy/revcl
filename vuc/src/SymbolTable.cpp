// Scoped symbol lookup and insertion.
#include "MLGameString.h"
#include "MLHashTable.h"
#include "MLHashFunGameString.h"
#include <vector>
#include <iostream>

#include "SymbolTable.h"


void SymbolTable::Enter(const MLGameString &name, SymbolTableEntry *entry)
{
    if (scopes.empty()) return;
    SymbolScope &scope = scopes[scopes.size() - 1];
    MLHashFun<MLGameString> hasher;
    SymbolScope::Node *node = new SymbolScope::Node(name, hasher.Hash(name), entry);
    unsigned bucket = node->hash % 513;
    node->next = scope.heads[bucket];
    scope.heads[bucket] = node;
}



SymbolTableEntry *SymbolTable::Find(const MLGameString &name, bool localOnly)
{
    for (int i = scopes.size() - 1; i >= 0; --i) {
        SymbolTableEntry *result = scopes[i].FindCopy(name);
        if (result) return result;
        if (localOnly) break;
    }
    return 0;
}

void SymbolTable::BeginScope()
{
    SymbolScope scope;
    scopes.push_back(scope);
}

void SymbolTable::EndScope()
{
    scopes.pop_back();
}
