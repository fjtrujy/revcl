// Byte-exact historical Check(ASTLValExpr*) owner at 0x080687a0.
// Provisional shared type and translation-unit boundaries; match-only owner.
#include "MLGameString.h"
#include <vector>
#include <cstring>
#include <iostream>

struct Type {
    unsigned flags, component, width;
    bool isParameter, indirect, property2, property3;
    Type() {}
    Type(unsigned k) : flags(k), component(0), width(0), isParameter(false), indirect(false) {
        bool p2 = false;
        if (flags & 0x100) p2 = true;
        property2 = p2;
        property3 = false;
        if (flags == 4) flags |= 0x3c00;
    }
    Type(int k) : flags(k), component(0), width(0), isParameter(false), indirect(false) {
        bool p2;
        if (flags & 0x100) p2 = true; else p2 = false;
        property2 = p2;
        property3 = false;
        if (flags == 4) flags |= 0x3c00;
    }
    Type(unsigned f, unsigned c, unsigned w, bool p, bool i, bool q, bool r)
        : flags(f), component(c), width(w), isParameter(p), indirect(i), property2(q), property3(r) {}
};

struct ASTNode { virtual void apa(); int line; };
struct ASTExpr : ASTNode { int kind; Type type; };
struct SymbolTableEntry {
    Type type, returnType;
    MLGameString name;
    std::vector<Type> params;
    MLGameString registerName;
};
struct ASTLValExpr : ASTExpr { int lvalKind; };
struct ASTNamedLVal : ASTLValExpr { SymbolTableEntry *entry; };
struct ASTIndexedLVal : ASTLValExpr { unsigned field; ASTLValExpr *base; ASTExpr *index; };
struct ASTMemberLVal : ASTLValExpr { unsigned field; ASTLValExpr *base; ASTNamedLVal *member; };

struct MatchStack {
    int length, capacity;
    ASTNode **entries;
    void Resize(int expanded) {
        int previous = length;
        ASTNode **old = entries;
        entries = new ASTNode *[expanded];
        if (old) __builtin_memcpy(entries, old, previous * sizeof(ASTNode *));
        capacity = expanded;
        length = previous;
    }
    void Add(ASTNode *const &node) {
        if (length >= capacity) Resize(capacity ? 2 * capacity : 16);
        entries[length++] = node;
    }
    ASTNode *Last() const { int n = length; --n; return entries[n]; }
    void Pop() { if (length > 0) --length; }
};
extern MatchStack matchStack;

struct ScopedNode {
    explicit ScopedNode(ASTNode *node) { matchStack.Add(node); }
    ~ScopedNode() { matchStack.Pop(); }
};

static inline const char *ChannelSuffix(const Type &type)
{
    unsigned mask = type.flags & 0x3c00;
    if (mask == 0x3c00) return "";
    MLTempString suffix(mask ? "." : "");
    suffix += MLTempString(type.flags & 0x400 ? "x" : "");
    suffix += MLTempString(type.flags & 0x800 ? "y" : "");
    suffix += MLTempString(type.flags & 0x1000 ? "z" : "");
    suffix += MLTempString(type.flags & 0x2000 ? "w" : "");
    return suffix.text;
}

static inline __attribute__((always_inline)) std::ostream &operator<<(std::ostream &out, Type type)
{
    static const char *tn[] = {"error", "int", "bool", "float", "float4", "function", "void"};
    bool array = (type.flags >> 8) & 1;
    unsigned base = type.flags & ~0x3d00u;
    if (array) {
        const char *suffix = ChannelSuffix(type);
        return out << (type.indirect ? "const " : "") << tn[base] << "[" << (int)type.component << "]" << suffix;
    }
    const char *suffix = ChannelSuffix(type);
    return out << (type.indirect ? "const " : "") << tn[base] << suffix;
}

extern bool error;
extern char *currFileName;
Type Check(ASTExpr *);
Type Check(ASTLValExpr *);

static inline std::ostream &ErrorPrefix()
{
    error = true;
    std::cout << currFileName;
    return std::cout << "(" << matchStack.Last()->line;
}

static inline Type CheckEqual(const Type &actual, const Type &expected)
{
    if (actual.flags != expected.flags)
        ErrorPrefix() << "): type '" << actual << "' must be equal to '" << expected << "'" << std::endl;
    return actual;
}

// GCC 3.2's peep2_find_free_register keeps a TU-static search_start counter across functions.
// In Semant.cpp, prior functions leave search_start non-zero before Check(ASTLValExpr*).
void SemantPeephole2PhaseAnchor()
{
    std::cout << "" << std::endl;
}

Type Check(ASTLValExpr *node)
{
    if (node) switch (node->lvalKind) {
    case 0: {
        ScopedNode scope(node);
        node->type = static_cast<ASTNamedLVal *>(node)->entry->type;
        return node->type;
    }
    case 1: {
        ScopedNode scope(node);
        ASTIndexedLVal *n = static_cast<ASTIndexedLVal *>(node);
        Type base = Check(n->base);
        CheckEqual(base, Type(base.flags | 0x100));
        CheckEqual(Check(n->index), Type(1));
        if (base.component && !n->index->type.indirect)
            ErrorPrefix() << "): the indexing expression of a fixed length array must be a compile time constant (all terms constants)" << std::endl;
        node->type = base;
        node->type.flags &= ~0x100u;
        return node->type;
    }
    case 2: {
        ScopedNode scope(node);
        ASTMemberLVal *n = static_cast<ASTMemberLVal *>(node);
        Type base = Check(n->base);
        if (base.flags & 4) {
            n->member->entry->type.property2 = base.property2;
            node->type = n->member->entry->type;
            return node->type;
        }
    }
    case -1:
    default:
        break;
    }
    return Type(0);
}
