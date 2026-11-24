// Experimental Print(ASTLValExpr*) with the recovered diagnostic stack model.
#include "../src/MLGameString.h"
#include <ostream>
#include <new>
#include <cstring>
// RTTI from the original ELF authenticates ASTLValExpr -> ASTExpr -> ASTNode.
// The original Print(ASTExpr*) dispatcher reads kind at +8; the LVal printer
// reads a separate discriminator at +0x1c, after four unknown ASTExpr words.
struct ASTNode { virtual void apa(); int line; };
struct ASTExpr : ASTNode {
    int kind;
    unsigned originalExprFields[4];
};
struct ASTLValExpr : ASTExpr {
    int lvalueKind;
    unsigned originalVariantField;
};
struct ASTLValIDExpr : ASTLValExpr {
    MLGameString name;
};
struct ASTLValMemExpr : ASTLValExpr {
    ASTLValExpr *base;
    ASTLValExpr *member;
};
struct ASTLValArrayExpr : ASTLValExpr {
    ASTLValExpr *base;
    ASTExpr *index;
};
struct MatchStack {
    int length,capacity;
    ASTNode **entries;
    void Resize(int expanded) {
        int previous=length;
        ASTNode **old=entries;
        entries=new ASTNode *[expanded];
        if (old) __builtin_memcpy(entries,old,previous*sizeof(ASTNode *));
        capacity=expanded;
        length=previous;
    }
    void Add(ASTNode *const &node) {
        if (length>=capacity) Resize(capacity ? 2*capacity : 16);
        entries[length++]=node;
    }
    void Pop() { if (length>0) --length; }
};
extern MatchStack matchStack;
struct ScopedNode {
    explicit ScopedNode(ASTNode *node) { matchStack.Add(node); }
    ~ScopedNode() { matchStack.Pop(); }
};
void Print(ASTExpr *, std::ostream &);
void Print(ASTLValExpr *, std::ostream &);
void Print(ASTLValExpr *node, std::ostream &output)
{
    if (!node) return;
    switch (node->lvalueKind) {
    case -1: return;
    case 0: {
        ScopedNode entry(node);
        output << static_cast<ASTLValIDExpr *>(node)->name.c_str();
    }
        return;
    case 1: {
        ScopedNode entry(node);
        ASTLValArrayExpr *array = static_cast<ASTLValArrayExpr *>(node);
        Print(array->base, output);
        output << "[";
        Print(array->index, output);
        output << "]";
    }
        break;
    case 2: {
        ScopedNode entry(node);
        ASTLValMemExpr *member = static_cast<ASTLValMemExpr *>(node);
        Print(member->base, output);
        output << ".";
        Print(member->member, output);
    }
        break;
    }
}
