// Statement binding reconstructed from the original 0x0804ac00 body.
// The diagnostic list accessors preserve the historical GCC index calculation.
#include <iostream>
#include <vector>
#include "MLGameString.h"

struct ASTNode { virtual void apa(); int line; };
struct ASTStmt : ASTNode { int kind; };
struct ASTDecl;
struct ASTExpr;
struct ASTLValExpr;
struct ASTFunCall;
struct ASTAsmStmt : ASTStmt {};
template<class T> struct ASTNodeList { int length,capacity; T *entries; };

struct Type {
    unsigned flags,component,width;
    bool isParameter,indirect,property2,property3;
    Type(unsigned k=6):flags(k),component(0),width(0),isParameter(false),
        indirect(false),property2(false),property3(false) { if (flags==4) flags=0x3c04; }
};
struct SymbolTableEntry {
    Type type,returnType;
    MLGameString name;
    std::vector<Type> params;
    MLGameString registerName;
    SymbolTableEntry(const Type &t,const MLGameString &n):
        type(t),returnType(),name(n),registerName("",false) {}
};
struct SymbolTable {
    void BeginScope();
    void EndScope();
    void Enter(const MLGameString &,SymbolTableEntry *);
    SymbolTableEntry *Find(const MLGameString &,bool);
};
struct ASTIfStmt : ASTStmt { ASTExpr *condition; ASTStmt *body,*otherwise; };
struct ASTDoStmt : ASTStmt { ASTExpr *condition; ASTStmt *body; SymbolTableEntry *loop; };
struct ASTForStmt : ASTStmt {
    ASTDecl *initial; ASTExpr *condition; ASTStmt *step,*body;
    SymbolTableEntry *loop;
};
struct ASTAssignStmt : ASTStmt { ASTLValExpr *left; ASTExpr *right; };
struct ASTBlockStmt : ASTStmt { ASTNodeList<ASTStmt*> statements; };
struct ASTCallStmt : ASTStmt { ASTFunCall *call; };
struct ASTDeclStmt : ASTStmt { ASTDecl *decl; };
struct ASTReturnStmt : ASTStmt { ASTStmt *value; SymbolTableEntry *function; };
struct ASTBreakStmt : ASTStmt { SymbolTableEntry *loop; };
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
    int Size() const { return length; }
    ASTNode *&operator[](int i) { return entries[i]; }
    void Pop() { if (length>0) --length; }
};
extern MatchStack matchStack;
struct ScopedNode {
    explicit ScopedNode(ASTNode *node) { matchStack.Add(node); }
    ~ScopedNode() { matchStack.Pop(); }
};
extern MLGameString enclosingFunID,enclosingLoopID;
extern char *currFileName;
extern bool error;
void Bind(ASTDecl *,SymbolTable &);
void Bind(ASTExpr *,SymbolTable &);
SymbolTableEntry *Bind(ASTLValExpr *,SymbolTable &);
void Bind(ASTFunCall *,SymbolTable &);
template<class T> void Bind(ASTNodeList<T>&,SymbolTable &);
void BindInlineAsm(ASTAsmStmt *,SymbolTable &);
static inline void ReportUndefined(const MLGameString &id) {
    const char *name=id.c_str();
    error=true;
    std::cout << currFileName;
    std::cout << "(" << matchStack[matchStack.Size()-1]->line
              << "): symbol '" << name << "' not defined" << std::endl;
}

void Bind(ASTStmt *node,SymbolTable &symbols)
{
    if (!node) return;
    switch (node->kind) {
    case -1: return;
    case 0: {
        ScopedNode scope(node);
        ASTIfStmt *s=static_cast<ASTIfStmt*>(node);
        Bind(s->condition,symbols);
        Bind(s->body,symbols);
        if (s->otherwise) Bind(s->otherwise,symbols);
        break;
    }
    case 1: {
        ScopedNode scope(node);
        ASTDoStmt *s=static_cast<ASTDoStmt*>(node);
        symbols.BeginScope();
        s->loop=new SymbolTableEntry(Type(0),enclosingLoopID);
        symbols.Enter(enclosingLoopID,s->loop);
        Bind(s->condition,symbols);
        Bind(s->body,symbols);
        symbols.EndScope();
        break;
    }
    case 2: {
        ScopedNode scope(node);
        ASTForStmt *s=static_cast<ASTForStmt*>(node);
        symbols.BeginScope();
        s->loop=new SymbolTableEntry(Type(0),enclosingLoopID);
        symbols.Enter(enclosingLoopID,s->loop);
        Bind(s->initial,symbols);
        Bind(s->condition,symbols);
        Bind(s->step,symbols);
        Bind(s->body,symbols);
        symbols.EndScope();
        break;
    }
    case 3: {
        ScopedNode scope(node);
        ASTAssignStmt *s=static_cast<ASTAssignStmt*>(node);
        Bind(s->left,symbols);
        Bind(s->right,symbols);
        break;
    }
    case 4: {
        ScopedNode scope(node);
        symbols.BeginScope();
        Bind(static_cast<ASTBlockStmt*>(node)->statements,symbols);
        symbols.EndScope();
        break;
    }
    case 5: {
        ScopedNode scope(node);
        Bind(static_cast<ASTCallStmt*>(node)->call,symbols);
        break;
    }
    case 6: {
        ScopedNode scope(node);
        Bind(static_cast<ASTDeclStmt*>(node)->decl,symbols);
        break;
    }
    case 7: {
        ScopedNode scope(node);
        ASTReturnStmt *s=static_cast<ASTReturnStmt*>(node);
        SymbolTableEntry *entry=symbols.Find(enclosingFunID,false);
        if (!entry) ReportUndefined(enclosingFunID);
        s->function=entry;
        Bind(s->value,symbols);
        break;
    }
    case 8: {
        ScopedNode scope(node);
        SymbolTableEntry *entry=symbols.Find(enclosingLoopID,false);
        if (!entry) ReportUndefined(enclosingLoopID);
        static_cast<ASTBreakStmt*>(node)->loop=entry;
        break;
    }
    case 9: {
        ScopedNode scope(node);
        BindInlineAsm(static_cast<ASTAsmStmt*>(node),symbols);
    }
        return;
    }
}
