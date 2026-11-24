// Provisional source for Bind(ASTExpr*, SymbolTable&) at 0x0804b830.
#include "../src/MLGameString.h"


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
    void Add(ASTNode *const &node) {
        int previous=length;
        if (previous>=capacity) {
            int expanded=capacity ? 2*capacity : 16;
            ASTNode **old=entries;
            entries=new ASTNode *[expanded];
            if (old) __builtin_memcpy(entries,old,previous*sizeof(ASTNode *));
            capacity=expanded;
            length=previous;
        }
        entries[previous]=node;
        ++length;
    }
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
struct ASTBinExpr : ASTExpr { ASTExpr *left,*right; };
struct ASTUnExpr : ASTExpr { ASTExpr *operand; };
struct ASTFunCall;
struct ASTFunCallExpr : ASTExpr { ASTFunCall *call; };
void Bind(ASTExpr *,SymbolTable &);
SymbolTableEntry *Bind(ASTLValExpr *,SymbolTable &);
void Bind(ASTFunCall *,SymbolTable &);

void Bind(ASTExpr *node,SymbolTable &symbols)
{
    if (!node) return;
    switch (node->kind) {
    case -1: return;
    case 0: {
        ScopedNode scope(node);
        ASTBinExpr *binary=static_cast<ASTBinExpr *>(node);
        Bind(binary->left,symbols);
        Bind(binary->right,symbols);
        break;
    }
    case 1: {
        ScopedNode scope(node);
        Bind(static_cast<ASTUnExpr *>(node)->operand,symbols);
        break;
    }
    case 2: {
        ScopedNode scope(node);
        break;
    }
    case 3: {
        ScopedNode scope(node);
        Bind(static_cast<ASTLValExpr *>(node),symbols);
        break;
    }
    case 4: {
        ScopedNode scope(node);
        Bind(static_cast<ASTFunCallExpr *>(node)->call,symbols);
        break;
    }
    }
}
