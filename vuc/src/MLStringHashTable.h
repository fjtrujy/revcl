#ifndef VUC_ML_STRING_HASH_TABLE_H
#define VUC_ML_STRING_HASH_TABLE_H
#include "MLHashTable.h"
#include "MLHashFunGameString.h"

// The string intern table has the original nonthrow cleanup contract.
// This is a partial specialization, not a second primary template.
template <class Hasher, int Buckets>
class MLHashTable<const char *, MLGameStringData *, Hasher, Buckets>
{
  public:
    typedef const char *Key;
    typedef MLGameStringData *Value;
    struct Node
    {
        Key key;
        unsigned hash;
        Value value;
        Node *next;
        Node(const Key &nodeKey, const Value &nodeValue)
        {
            hash = Hasher().Hash(nodeKey);
            key = nodeKey;
            value = nodeValue;
        }
    };
    MLHashTable()
    {
        for (int i = 0; i < Buckets; ++i)
            heads[i] = 0;
    }
    ~MLHashTable()
    {
        clear();
    }
    void clear() throw()
    {
        for (int index = 0; index < Buckets; ++index)
        {
            while (heads[index])
            {
                Node *node = heads[index];
                heads[index] = node->next;
#ifdef REVCL_VUC_NATIVE_ABI
                delete node->value;
                delete node;
#else
                ::operator delete(node);
#endif
            }
        }
    }
    Value FindCopy(const Key &key)
    {
        unsigned hash = Hasher().Hash(key);
        Node *node = heads[hash % Buckets];
        while (node)
        {
            if (node->hash == hash && Hasher().IsEqual(node->key, key))
                return node->value;
            node = node->next;
        }
        return Value();
    }

  protected:
    Node *heads[Buckets];
};
#endif
