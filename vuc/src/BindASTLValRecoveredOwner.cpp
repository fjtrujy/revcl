// Reconstructed lvalue binder at 0x0804bbf0.
// Match-only until the full Binder translation-unit ownership is reconciled.
#include "MLGameString.h"
#include <iostream>

struct SymbolTableEntry;
class SymbolTable {
public:
    SymbolTableEntry *Find(const MLGameString &,bool);
};
struct ASTNode { virtual void apa(); int line; };
struct ASTExpr : ASTNode {
    int kind;
    unsigned exprFields[4];
};
struct ASTLValExpr : ASTExpr {
    int lvalueKind;
    SymbolTableEntry *entry;
};
struct ASTLValIDExpr : ASTLValExpr { MLGameString name; };
struct ASTLValArrayExpr : ASTLValExpr { ASTLValExpr *base; ASTExpr *index; };
struct ASTLValMemExpr : ASTLValExpr { ASTLValExpr *base, *member; };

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
extern SymbolTable float4MemSymbols;
extern bool error;
extern char *currFileName;
struct ScopedNode {
    explicit ScopedNode(ASTNode *node) { matchStack.Add(node); }
    ~ScopedNode() { matchStack.Pop(); }
};
void Bind(ASTExpr *,SymbolTable &);

SymbolTableEntry *Bind(ASTLValExpr *node, SymbolTable &symbols)
{
    if (node) {
        int kind = node->lvalueKind;
        switch (kind) {
        case 0: {
            ScopedNode scope(node);
            ASTLValIDExpr *id = static_cast<ASTLValIDExpr *>(node);
            SymbolTableEntry *entry = symbols.Find(id->name, false);
            if (!entry) {
                const char *name = id->name.c_str();
                error = true;
                std::cout << currFileName;
                std::cout << "(" << matchStack[matchStack.Size()-1]->line
                          << "): symbol '" << name << "' not defined" << std::endl;
            }
            node->entry = entry;
            return entry;
        }
        case 1: {
            ScopedNode scope(node);
            ASTLValArrayExpr *array = static_cast<ASTLValArrayExpr *>(node);
            node->entry = Bind(array->base, symbols);
            Bind(array->index, symbols);
            return node->entry;
        }
        case 2: {
            ScopedNode scope(node);
            ASTLValMemExpr *member = static_cast<ASTLValMemExpr *>(node);
            Bind(member->base, symbols);
            return node->entry = Bind(member->member, float4MemSymbols);
        }
        case -1:
        default:
            break;
        }
    }
    return 0;
}
