// Provisional VUC MLHashTable layout from byte-exact node operations.
#ifndef VUC_ML_HASH_TABLE_H
#define VUC_ML_HASH_TABLE_H

template <class Key, class Value, class Hasher, int Buckets> class MLHashTable
{
  public:
    struct Node
    {
        Key key;
        unsigned hash;
        Value value;
        Node *next;
        Node()
        {
        }
        Node(const Key &nodeKey, const Value &nodeValue)
        {
            hash = Hasher().Hash(nodeKey);
            key = nodeKey;
            value = nodeValue;
        }
        Node(const Key &nodeKey, unsigned nodeHash, const Value &nodeValue)
            : key(nodeKey), hash(nodeHash), value(nodeValue)
        {
        }
        Node(const Key &nodeKey, unsigned nodeHash, const Value &nodeValue, Node **slot)
            : key(nodeKey), hash(nodeHash)
        {
            value = nodeValue;
            *slot = this;
            next = 0;
        }
    };
    static inline void CopyList(Node *&dest, Node *head)
    {
        if (head)
        {
            Node **tail = &dest;
            Node *node = head;
            do
            {
                Node *copy = new Node(node->key, node->hash, node->value, tail);
                node = node->next;
                tail = &copy->next;
            } while (node);
        }
    }
    Node *heads[Buckets];
    MLHashTable()
    {
        for (int i = 0; i < Buckets; ++i)
            heads[i] = 0;
    }
    // The original non-inlined copy constructor is named in the VUC ELF.
    MLHashTable(const MLHashTable &other);
    ~MLHashTable()
    {
        clear();
    }
    void clear();
    Value FindCopy(const Key &key);
    Value *FindPtr(const Key &key);
};

template <class Key, class Value, class Hasher, int Buckets>
void MLHashTable<Key, Value, Hasher, Buckets>::clear()
{
    for (int index = 0; index < Buckets; ++index)
    {
        while (heads[index])
        {
            Node *node = heads[index];
            heads[index] = node->next;
#ifdef REVCL_VUC_NATIVE_ABI
            delete node;
#else
            ::operator delete(node);
#endif
        }
    }
}

template <class Key, class Value, class Hasher, int Buckets>
MLHashTable<Key, Value, Hasher, Buckets>::MLHashTable(const MLHashTable &other)
{
    for (int i = 0; i < Buckets; ++i)
    {
        heads[i] = 0;
        Node *head = other.heads[i];
        if (head)
            CopyList(heads[i], head);
    }
}

template <class Key, class Value, class Hasher, int Buckets>
Value MLHashTable<Key, Value, Hasher, Buckets>::FindCopy(const Key &key)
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
#endif
