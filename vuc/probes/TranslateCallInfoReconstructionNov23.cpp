// Experimental VUC translation-unit fragment: reconstruct the 2004 call ABI.
// The result owns two unbounded-by-design legacy arrays. The historical code
// allocates on growth/copy without releasing preceding allocations.
#include <cstring>

struct Type {
    unsigned kind;
    unsigned reserved0;
    unsigned reserved1;
    unsigned char lane[4];
};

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
