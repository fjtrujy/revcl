// Provisional declaration printer reconstructed from VUC 0x0805c7f0.
#include "../src/MLGameString.h"
#include <ostream>
struct ASTNode { virtual void apa(); int line; };
struct ASTDecl : ASTNode { int kind; };
struct ASTVarDecl : ASTDecl {};
struct ASTStmt;
template <class T> struct ASTNodeList { int length,capacity; T *entries; };
struct ASTFuncDecl : ASTDecl { MLGameString name; ASTNodeList<ASTVarDecl *> parameters; };
struct ASTFunctionDecl : ASTDecl { unsigned field12; ASTStmt *body; };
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
void Print(ASTStmt *,std::ostream &);
template <class T> void Print(ASTNodeList<T> &,std::ostream &,const char *);
void Print(ASTDecl *node,std::ostream &output)
{
    if (!node) return;
    switch (node->kind) {
    case -1: return;
    case 0: {
        ScopedNode scope(node);
        break;
    }
    case 1: {
        ScopedNode scope(node);
        break;
    }
    case 2: {
        ScopedNode scope(node);
        ASTFuncDecl *decl=static_cast<ASTFuncDecl *>(node);
        output << decl->name.c_str() << "(";
        Print(decl->parameters,output,", ");
        output << ")";
        break;
    }
    case 3:
        {
            ScopedNode scope(node);
            ASTFunctionDecl *decl=static_cast<ASTFunctionDecl *>(node);
            if (decl->body) Print(decl->body,output);
            else output << ';';
        }
        return;
    }
}
