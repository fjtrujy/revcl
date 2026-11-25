// Provisional declaration translation reconstructed from original 0x0806ce20.
#include "../src/MLGameString.h"
struct ASTNode { virtual void apa(); int line; };
struct ASTDecl : ASTNode { int kind; };
struct ASTStmt;
struct Type {
    unsigned flags,component,width;
    bool indirect;
    unsigned char properties[3];
};
struct SymbolTableEntry {
    Type type;
    Type returnType;
    Type GetType() const {return type;}
    MLGameString name;
    unsigned fields36[3];
    MLGameString registerName;
};
struct ASTVarDecl : ASTDecl {
    MLGameString name;
    Type type;
    ASTStmt *initializer;
    SymbolTableEntry *entry;
};
struct ASTArrayVarDecl : ASTVarDecl {};
namespace IR { struct Stmt_Data; }
class InstructionList {
public:
    static MLGameString GenTmp(const char *);
};
IR::Stmt_Data *Translate(ASTStmt *);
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
static inline MLGameString PrepareRegister(ASTVarDecl *decl, MLGameString name)
{
    return decl->entry->GetType().indirect ?
        MLGameString(MLTempString("\\")+MLTempString(name.c_str())) : name;
}
IR::Stmt_Data *Translate(ASTDecl *node)
{
    if (node) {
    switch (node->kind) {
    case -1: return 0;
    case 0: {
        ScopedNode scope(node);
        ASTVarDecl *decl=static_cast<ASTVarDecl *>(node);
        SymbolTableEntry *entry=decl->entry;
        MLGameString *reg=&entry->registerName;
        entry->registerName=entry->GetType().indirect ?
            MLGameString(MLTempString("\\")+MLTempString(reg->c_str())) :
            *reg;
        if (__builtin_expect(decl->initializer != 0, 0)) return Translate(decl->initializer);
        return 0;
    }
    case 1: {
        ScopedNode scope(node);
        ASTArrayVarDecl *decl=static_cast<ASTArrayVarDecl *>(node);
        SymbolTableEntry *entry=decl->entry;
        entry->registerName=PrepareRegister(decl,InstructionList::GenTmp(entry->name.c_str()));
        if (__builtin_expect(decl->initializer != 0, 0)) return Translate(decl->initializer);
        return 0;
    }
    case 2: {
        ScopedNode scope(node);
        break;
    }
    case 3:
        {
            ScopedNode scope(node);
        }
        return 0;
    }
    }
    return 0;
}
