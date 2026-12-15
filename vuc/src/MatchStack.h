#ifndef VUC_MATCH_STACK_H
#define VUC_MATCH_STACK_H
#include "ASTNode.h"

struct MatchStack
{
    int length, capacity;
    ASTNode **entries;
    MatchStack() : length(0), capacity(0), entries(0)
    {
    }
#ifdef REVCL_VUC_NATIVE_ABI
    ~MatchStack()
    {
        delete[] entries;
    }
#endif
    int Size() const
    {
        return length;
    }
    ASTNode *&operator[](int index)
    {
        return entries[index];
    }
    void Resize(int expanded)
    {
        int previous = length;
        ASTNode **old = entries;
        entries = new ASTNode *[expanded];
        if (old)
            __builtin_memcpy(entries, old, previous * sizeof(ASTNode *));
#ifdef REVCL_VUC_NATIVE_ABI
        delete[] old;
#endif
        capacity = expanded;
        length = previous;
    }
    void Add(ASTNode *const &node)
    {
        if (length >= capacity)
            Resize(capacity ? 2 * capacity : 16);
        entries[length++] = node;
    }
    ASTNode *Last() const
    {
        int lastIndex = length;
        --lastIndex;
        return entries[lastIndex];
    }
    ASTNode *Top() const
    {
        int lastIndex = length;
        --lastIndex;
        return entries[lastIndex];
    }
    ASTNode *GetLast() const
    {
        int lastIndex = length;
        --lastIndex;
        return entries[lastIndex];
    }
    void Pop()
    {
        if (length > 0)
            --length;
    }
};
extern MatchStack matchStack;
struct ScopedNode
{
    explicit ScopedNode(ASTNode *node)
    {
        matchStack.Add(node);
    }
    ~ScopedNode()
    {
        matchStack.Pop();
    }
};
#endif
