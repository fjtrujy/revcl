// Historical SymbolTable.cpp match-only unit. All ten bodies match with
// archived Debian GCC 3.3.3 and automatic inlining.
#include "MLGameString.h"
#include "MLHashTable.h"
#include "MLHashFunGameString.h"
#include <vector>
#include <iostream>

struct SymbolTableEntry;
typedef MLHashTable<MLGameString, SymbolTableEntry *,
                    MLHashFun<MLGameString>, 513> SymbolScope;

class SymbolTable {
public:
    void Enter(const MLGameString &name, SymbolTableEntry *entry);
    SymbolTableEntry *Find(const MLGameString &name, bool localOnly);
    void BeginScope();
    void EndScope();
private:
    std::vector<SymbolScope> scopes_;
};

void SymbolTable::Enter(const MLGameString &name, SymbolTableEntry *entry)
{
    if (scopes_.empty()) return;
    SymbolScope &scope = scopes_[scopes_.size() - 1];
    MLHashFun<MLGameString> hasher;
    SymbolScope::Node *node = new SymbolScope::Node(name, hasher.Hash(name), entry);
    unsigned bucket = node->hash % 513;
    node->next = scope.heads[bucket];
    scope.heads[bucket] = node;
}

// Define before its first use and allow natural template instantiation.
template <class Key, class Value, class Hasher, int Buckets>
Value MLHashTable<Key, Value, Hasher, Buckets>::FindCopy(const Key &key)
{
    unsigned hash = Hasher().Hash(key);
    Node *node = heads[hash % Buckets];
    while (node) {
        if (node->hash == hash && Hasher().IsEqual(node->key, key))
            return node->value;
        node = node->next;
    }
    return Value();
}

SymbolTableEntry *SymbolTable::Find(const MLGameString &name, bool localOnly)
{
    for (int i = scopes_.size() - 1; i >= 0; --i) {
        SymbolTableEntry *result = scopes_[i].FindCopy(name);
        if (result) return result;
        if (localOnly) break;
    }
    return 0;
}

void SymbolTable::BeginScope()
{
    SymbolScope scope;
    scopes_.push_back(scope);
}

void SymbolTable::EndScope()
{
    scopes_.pop_back();
}

template <class Key, class Value, class Hasher, int Buckets>
MLHashTable<Key, Value, Hasher, Buckets>::MLHashTable(const MLHashTable &other)
{
    for (int i = 0; i < Buckets; ++i) {
        heads[i] = 0;
        Node *head = other.heads[i];
        if (head) CopyList(heads[i], head);
    }
}

#ifdef REVCL_VUC_NATIVE_ABI
template <class Key, class Value, class Hasher, int Buckets>
void MLHashTable<Key, Value, Hasher, Buckets>::clear()
{
    for (int i = 0; i < Buckets; ++i) {
        while (heads[i]) {
            Node *node = heads[i];
            heads[i] = node->next;
            delete node;
        }
    }
}
template void SymbolScope::clear();
#endif
