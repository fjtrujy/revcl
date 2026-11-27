// Historical match-only MLHashTable copy constructor at 0x0804f420.
// A real list-copy owner reproduces the original node lifetime and loop.
// The last three instruction bytes still differ; common header ownership
// remains provisional.
#include "../src/MLHashFunGameString.h"
#include <new>

template <class Key, class Value, class Hasher, int Buckets>
class MLHashTable {
public:
    struct Node {
        Key key;
        unsigned hash;
        Value value;
        Node *next;

        Node(const Key &k, unsigned h, const Value &v, Node **slot)
            : key(k), hash(h)
        {
            Value saved = v;
            *slot = this;
            next = 0;
            value = saved;
        }
    };

    static inline void CopyList(Node *&dest, Node *head)
    {
        if (head) {
            Node **tail = &dest;
            Node *node = head;
            do {
                Node *copy = new Node(node->key, node->hash, node->value, tail);
                node = node->next;
                tail = &copy->next;
            } while (node);
        }
    }

    Node *heads[Buckets];
    MLHashTable() {
        for (int i = 0; i < Buckets; ++i)
            heads[i] = 0;
    }
    MLHashTable(const MLHashTable &other);
    ~MLHashTable() { clear(); }
    void clear();
    Value FindCopy(const Key &key);
    Value *FindPtr(const Key &key);
};

struct SymbolTableEntry;
template <class Key, class Value, class Hasher, int Buckets>
MLHashTable<Key,Value,Hasher,Buckets>::MLHashTable(const MLHashTable &other)
{
    for (int i = 0; i < Buckets; ++i) {
        heads[i] = 0;
        Node *head = other.heads[i];
        if (head) CopyList(heads[i], head);
    }
}

template MLHashTable<MLGameString, SymbolTableEntry *, MLHashFun<MLGameString>, 513>::
MLHashTable(const MLHashTable &other);
