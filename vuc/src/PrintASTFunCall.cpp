// Exact ASTFunCall printer (0x0805b770), with its provisional expression-printer neighbor.
#include "MLGameString.h"
#include <ostream>
#include "ASTNodeList.h"
struct SymbolTableEntry;
struct ASTNode { virtual void apa(); int line; };
struct ASTExpr : ASTNode {
    int kind;
    unsigned exprFields[4];
};
struct ASTLValExpr : ASTExpr {
    int lvalueKind;
    SymbolTableEntry *entry;
};

// Original diagnostic stack layout; storage growth retains its previous size.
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
struct ASTBinExpr : ASTExpr { ASTExpr *left,*right; };
struct ASTUnExpr : ASTExpr { ASTExpr *operand; };
struct ASTConstValExpr : ASTExpr { MLGameString value; };
struct ASTFunCall : ASTNode { ASTLValExpr *callee; ASTNodeList<ASTExpr *> arguments; ASTNodeList<ASTExpr *> &GetArguments() { return arguments; } };
struct ASTFunCallExpr : ASTExpr { ASTFunCall *call; };
void Print(ASTExpr *,std::ostream &);
void Print(ASTLValExpr *,std::ostream &);
template <class T> void Print(ASTNodeList<T> &,std::ostream &,const char *);

void Print(ASTFunCall *,std::ostream &);
void Print(ASTExpr *node,std::ostream &output)
{
    if (!node) return;
    switch (node->kind) {
    case -1: return;
    case 0: {
        ScopedNode scope(node);
        ASTBinExpr *binary=static_cast<ASTBinExpr *>(node);
        Print(binary->left,output);
        output << " # ";
        Print(binary->right,output);
        break;
    }
    case 1: {
        ScopedNode scope(node);
        output << " #";
        Print(static_cast<ASTUnExpr *>(node)->operand,output);
        break;
    }
    case 2: {
        ScopedNode scope(node);
        output << static_cast<ASTConstValExpr *>(node)->value.c_str();
        break;
    }
    case 3: {
        ScopedNode scope(node);
        Print(static_cast<ASTLValExpr *>(node),output);
        break;
    }
    case 4:
        {
            ScopedNode scope(node);
            Print(static_cast<ASTFunCallExpr *>(node)->call,output);
        }
        return;
    }
}
void Print(ASTFunCall *call,std::ostream &output) {
    Print(call->callee,output);
    output << "(";
    Print(call->GetArguments(),output,", ");
    output << ")";
}
