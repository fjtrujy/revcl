#ifndef VUC_AST_NODE_H
#define VUC_AST_NODE_H
#include <cstddef>

struct ArenaMem;
struct ASTNode
{
    virtual void apa()
    {
    }
    static ArenaMem mem;
    static void *operator new(std::size_t);
    int line;
    ASTNode(int sourceLine = 0) : line(sourceLine)
    {
    }
};
#endif
