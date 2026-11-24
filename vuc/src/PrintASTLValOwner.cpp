// Exact lvalue printer (0x0805c4f0), with its provisional expression-printer predecessor.
#include "MLGameString.h"
#include <ostream>
template<class T> struct ASTNodeList { int length,capacity; T *entries; };
struct ASTDecl; struct ASTStmt;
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
struct ASTStmt : ASTNode { int kind; };
struct ASTIfStmt : ASTStmt { ASTExpr *condition; ASTStmt *body,*alternate; };
struct ASTDoStmt : ASTStmt { ASTExpr *condition; ASTStmt *body; };
struct ASTForStmt : ASTStmt { ASTDecl *initial; ASTExpr *condition; ASTStmt *step,*body; };
struct ASTAssignStmt : ASTStmt { ASTLValExpr *target; ASTExpr *value; };
struct ASTBlockStmt : ASTStmt { ASTNodeList<ASTStmt *> statements; };
struct ASTFunCallStmt : ASTStmt { ASTFunCall *call; };
struct ASTVarDeclStmt : ASTStmt { ASTDecl *declaration; };
struct ASTDecl : ASTNode { int kind; };
struct ASTVarDecl : ASTDecl {};
struct ASTFuncDecl : ASTDecl { MLGameString name; ASTNodeList<ASTVarDecl *> parameters; };
struct ASTFunctionDecl : ASTDecl { unsigned field12; ASTStmt *body; };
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

void Print(ASTStmt *,std::ostream &); void Print(ASTDecl *,std::ostream &);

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
