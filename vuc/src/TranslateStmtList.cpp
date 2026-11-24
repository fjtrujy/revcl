// Byte-exact stmt list translation with its genuine provisional predecessor.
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
struct TypeVector {
    Type *begin;
    Type *end;
    Type *capacity;
};

struct FunctionSignature {
    unsigned result[4];
    unsigned flags;
    unsigned reserved[3];
    void *name;
    TypeVector parameters;
};

struct ASTLValExpr {
    unsigned reserved[8];
    FunctionSignature *signature;
};

struct ASTExpr;
struct ASTFunCall {
    unsigned reserved[2];
    ASTLValExpr *callee;
    int argumentCount;
    int argumentCapacity;
    ASTExpr **arguments;
};

template <class T>
struct LegacyArray {
    int size;
    int capacity;
    T *data;

    LegacyArray() : size(0), capacity(0), data(0) {}

    void Add(const T &value) {
        if (size >= capacity) {
            int next = capacity ? capacity * 2 : 16;
            T *newData = new T[next];
            if (data)
                std::memcpy(newData, data, size * sizeof(T));
            data = newData;
            capacity = next;
        }
        data[size++] = value;
    }

    LegacyArray(const LegacyArray &other)
        : size(0), capacity(0), data(0) {
        if (other.capacity) {
            data = new T[other.capacity];
            if (other.data)
                std::memcpy(data, other.data, other.size * sizeof(T));
            size = other.size;
            capacity = other.capacity;
        }
    }
};

namespace IR {
struct FunCallInfo {
    bool vectorReturn;
    LegacyArray<unsigned char> format;
    LegacyArray<unsigned int> parameterFlags;

    FunCallInfo(bool vectorReturn_, const LegacyArray<unsigned char> &format_,
                const LegacyArray<unsigned int> &flags_)
        : vectorReturn(vectorReturn_), format(format_), parameterFlags(flags_) {}
};
}

IR::FunCallInfo TranslateCallInfo(ASTFunCall *call)
{
    LegacyArray<unsigned char> format;
    LegacyArray<unsigned int> flags;
    FunctionSignature *signature = call->callee->signature;
    for (int i=0; i<call->argumentCount; ++i) {
        Type &type = signature->parameters.begin[i];
        format.Add(type.lane[1]);
        unsigned int entry = 0;
        if (type.kind == 3)
            entry = 1;
        else if ((type.kind & 0x104) == 0x104)
            entry = 15;
        flags.Add(entry);
    }
    return IR::FunCallInfo((signature->flags & 6) != 6, format, flags);
}
IR::Stmt_Data *Translate(ASTNodeList<ASTStmt *> &statements)
{
    IR::Stmt_Data *result = 0;
    for (int i = 0; i < statements.length; ++i) {
        IR::Stmt_Data *item = Translate(statements.entries[i]);
        if (item) {
            if (result)
                result = new IR::Seq_Data(result, item);
            else
                result = item;
        }
    }
    return result;
}
