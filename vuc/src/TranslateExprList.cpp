// Byte-exact expr list translation with its genuine provisional predecessor.
// Experimental VUC translation-unit fragment: reconstruct the 2004 call ABI.
// The result owns two unbounded-by-design legacy arrays. The historical code
// allocates on growth/copy without releasing preceding allocations.
#include <cstring>

struct Type {
    union { unsigned kind; unsigned flags; };
    unsigned component;
    unsigned width;
    union { unsigned properties; unsigned char lane[4]; };
};

// Recovered ASTNodeList storage and sequence-construction context.
struct ASTExpr; struct ASTStmt;
namespace IR { struct Expr_Data; }
IR::Expr_Data *Translate(ASTExpr *, unsigned, int);

template <class T> struct ASTNodeList {
    int length, capacity;
    T *entries;

    ASTNodeList() : length(0), capacity(0), entries(0) {}
    T &operator[](int i) { return entries[i]; }
    void Resize(int expanded)
    {
        int previous = length;
        T *old = entries;
        entries = new T[expanded];
        if (old)
            __builtin_memcpy(entries, old, previous * sizeof(T));
        capacity = expanded;
        length = previous;
    }
    void Add(const T &item)
    {
        if (length >= capacity)
            Resize(capacity ? 2 * capacity : 16);
        entries[length++] = item;
    }
};

namespace IR {
struct Stmt_Data {
    virtual void zzzzMakeRTTIWork();
    int kind;
    Stmt_Data(int k) : kind(k) {}
};
struct Seq_Data : Stmt_Data {
    Stmt_Data *first, *second;
    Seq_Data(Stmt_Data *const &a, Stmt_Data *const &b)
        : Stmt_Data(1), first(a), second(b) {}
};
}
IR::Stmt_Data *Translate(ASTStmt *);
namespace IR {
struct Type_Data {
    virtual void typeInfo();
    unsigned kind;
    explicit Type_Data(unsigned k):kind(k) {}
};
struct UInt_Data : Type_Data {
    UInt_Data():Type_Data(1) {}
};
struct Int_Data : Type_Data {
    Int_Data():Type_Data(2) {}
};
struct Float_Data : Type_Data {
    unsigned width;
    explicit Float_Data(unsigned n):Type_Data(4),width(n) {}
};
struct Float4_Data : Type_Data {
    unsigned channel, width;
    Float4_Data(unsigned c,unsigned w):Type_Data(3),channel(c),width(w) {}
};
struct Array_Data : Type_Data {
    Type_Data *inner;
    unsigned count;
    Array_Data(Type_Data *i,unsigned n):Type_Data(0),inner(i),count(n) {}
};
}

IR::Type_Data *Translate(const Type &type,unsigned options,int allocation)
{
    int kind=type.flags & ~0x3c00u;
    switch (kind) {
        case 1:
          if (!((const unsigned char *)&type)[15])
              return new IR::Int_Data;
          return new IR::UInt_Data;
        case 2:
          return new IR::UInt_Data;
        case 3:
          return new IR::Float_Data(((int)type.width)>>10);
    }
    if ((type.flags & 0x100) && type.component) {
        unsigned width=((int)(type.width | allocation)) >> 10;
        IR::Type_Data *element = new IR::Float4_Data(0,width);
        return new IR::Array_Data(element,type.component);
    }
    if (type.flags & 0x400) {
        unsigned c=(type.flags & options & 0x3c00u) >> 10;
        unsigned width=((int)(type.width | allocation)) >> 10;
        return new IR::Float4_Data(c,width);
    }
    return 0;
}
ASTNodeList<IR::Expr_Data *> Translate(ASTNodeList<ASTExpr *> &input)
{
    ASTNodeList<IR::Expr_Data *> result;
    for (int i = 0; i < input.length; ++i) {
        ASTExpr *const &expr = input.entries[i];
        result.Add(Translate(expr, 0x3c00, 0));
    }
    return result;
}
