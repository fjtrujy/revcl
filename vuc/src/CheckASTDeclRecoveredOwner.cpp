// Semantic declaration checker reconstructed from VUC 2004.1 at 0x08069be0.
// Byte-exact historical function; ABI field names remain provisional.
#include <vector>
#include "../src/MLGameString.h"
struct ASTNode { virtual void apa(); int line; };
struct ASTDecl : ASTNode { int kind; };
struct ASTStmt;
struct Type {
    unsigned flags, component, width;
    bool isParameter, indirect, property2, property3;
    Type(unsigned kind=0) : flags(kind), component(0), width(0), isParameter(false), indirect(false), property2(false), property3(false) {}
};
struct SymbolTableEntry {
    Type type, returnType;
    MLGameString name;
    std::vector<Type> params;
};
struct ASTVarDecl : ASTDecl {
    MLGameString name;
    Type type;
    ASTStmt *initializer;
    SymbolTableEntry *entry;
};
struct ASTArrayDecl : ASTVarDecl {};
template<class T> struct ASTNodeList {
    int length,capacity;
    T *entries;
    int Size() const {return length;}
    T &operator[](int i) {return entries[i];}
};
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
void Check(ASTStmt *);
template<class T> void Check(ASTNodeList<T>&);

static inline void AddFormalTypes(ASTFuncDecl *decl)
{
    ASTNodeList<ASTVarDecl *> &parameters=decl->parameters;
    std::vector<Type> &params=decl->entry->params;
    for (int i=0;i<parameters.Size();++i)
        params.push_back(parameters[i]->entry->type);
}

void Check(ASTDecl *node)
{
    if (!node) return;
    switch(node->kind) {
    case -1: return;
    case 0: {
        ScopedNode scope(node);
        ASTVarDecl *decl=static_cast<ASTVarDecl *>(node);
        if (__builtin_expect((decl->type.flags&3)==3,1)) decl->type.width=0x400;
        decl->entry->type=decl->type;
        if (decl->initializer) Check(decl->initializer);
        break;
    }
    case 1: {
        ScopedNode scope(node);
        ASTArrayDecl *decl=static_cast<ASTArrayDecl *>(node);
        decl->entry->type=decl->type;
        if (decl->initializer) Check(decl->initializer);
        break;
    }
    case 2: {
        ScopedNode scope(node);
        ASTFuncDecl *decl=static_cast<ASTFuncDecl *>(node);
        decl->entry->type=Type(5);
        ASTNodeList<ASTVarDecl *> &parameters=decl->parameters;
        Check(parameters);
        for (int i=0;i<parameters.Size();++i)
            parameters[i]->entry->type.isParameter=true;
        AddFormalTypes(decl);
        break;
    }
    case 3:
    {
        ScopedNode scope(node);
        ASTFunctionDecl *decl=static_cast<ASTFunctionDecl *>(node);
        Check(decl->signature);
        decl->signature->entry->type=Type(5);
        decl->signature->entry->returnType=decl->returnType;
        decl->signature->result->type=decl->returnType;
        decl->signature->result->type.isParameter=true;
        Check(decl->body);
    }
        return;
    }
}
