// Provisional source-level recovery of Bind(ASTDecl*, SymbolTable&).
// Dispatch cases and member offsets come from the original 0x0804bf80 body.
// Authenticated original-length partial; not yet accepted as byte-exact.
#include <iostream>
#include <vector>
#include "../src/MLGameString.h"

struct ASTNode { virtual void apa(); int line; };
struct ASTStmt : ASTNode { int kind; };
struct ASTDecl : ASTNode { int kind; };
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
struct ASTReturnStmt : ASTStmt { ASTStmt *value; SymbolTableEntry *function; static MLGameString regName; };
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
void Bind(ASTStmt *,SymbolTable &);
void Bind(ASTExpr *,SymbolTable &);
SymbolTableEntry *Bind(ASTLValExpr *,SymbolTable &);
void Bind(ASTFunCall *,SymbolTable &);
template<class T> void Bind(ASTNodeList<T>&,SymbolTable &);
void BindInlineAsm(ASTAsmStmt *,SymbolTable &);
static inline void ReportDuplicate(const MLGameString &id) {
    const char *name=id.c_str();
    error=true;
    std::cout << currFileName;
    std::cout << "(" << matchStack[matchStack.Size()-1]->line
              << "): symbol '" << name << "' already defined in scope" << std::endl;
}


struct ASTVarDecl : ASTDecl {
    MLGameString name;
    Type type;
    ASTStmt *initializer;
    SymbolTableEntry *entry;
};
struct ASTArrayDecl : ASTVarDecl {};
struct ASTFuncDecl : ASTDecl {
    MLGameString name;
    ASTNodeList<ASTVarDecl*> parameters;
    SymbolTableEntry *entry,*result;
};
struct ASTFunctionDecl : ASTDecl {
    ASTFuncDecl *signature;
    ASTStmt *body;
    Type returnType;
};
struct InstructionList { static MLGameString GenTmp(const char *); };

void Bind(ASTDecl *node,SymbolTable &symbols)
{
    if (!node) return;
    switch (node->kind) {
    case -1: return;
    case 0: {
        ScopedNode scope(node);
        ASTVarDecl *d=static_cast<ASTVarDecl*>(node);
        SymbolTableEntry *entry=symbols.Find(d->name,true);
        if (entry) ReportDuplicate(d->name);
        else {
            entry=new SymbolTableEntry(Type(0),d->name);
            symbols.Enter(d->name,entry);
        }
        d->entry=entry;
        entry->registerName=InstructionList::GenTmp(entry->name.c_str());
        if (d->initializer) Bind(d->initializer,symbols);
        break;
    }
    case 1: {
        ScopedNode scope(node);
        ASTArrayDecl *d=static_cast<ASTArrayDecl*>(node);
        SymbolTableEntry *entry=symbols.Find(d->name,true);
        if (entry) ReportDuplicate(d->name);
        else {
            entry=new SymbolTableEntry(Type(0),d->name);
            symbols.Enter(d->name,entry);
        }
        d->entry=entry;
        if (d->initializer) Bind(d->initializer,symbols);
        break;
    }
    case 2: {
        ScopedNode scope(node);
        ASTFuncDecl *d=static_cast<ASTFuncDecl*>(node);
        SymbolTableEntry *entry=symbols.Find(d->name,true);
        if (entry) ReportDuplicate(d->name);
        else {
            entry=new SymbolTableEntry(Type(0),d->name);
            symbols.Enter(d->name,entry);
        }
        d->entry=entry;
        symbols.BeginScope();
        Bind(d->parameters,symbols);
        symbols.EndScope();
        break;
    }
    case 3: {
        ScopedNode scope(node);
        ASTFunctionDecl *d=static_cast<ASTFunctionDecl*>(node);
        Bind(d->signature,symbols);
        symbols.BeginScope();
        symbols.Enter(enclosingFunID,d->signature->entry);
        d->signature->result=new SymbolTableEntry(Type(d->signature->entry->returnType),ASTReturnStmt::regName);
        symbols.Enter(ASTReturnStmt::regName,d->signature->result);
        Bind(d->signature->parameters,symbols);
        Bind(d->body,symbols);
        symbols.EndScope();
    }
        return;
    }
}
