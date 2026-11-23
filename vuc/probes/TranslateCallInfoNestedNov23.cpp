// Direct C++03 reconstruction of VUC's pre-STL growable call metadata.
// Compared against the original named TranslateCallInfo code, never linked.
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
};

namespace IR {
struct FunCallInfo {
    bool vectorReturn;
    LegacyArray<unsigned char> format;
    LegacyArray<unsigned int> parameterFlags;
};
}

IR::FunCallInfo TranslateCallInfo(ASTFunCall *call)
{
    LegacyArray<unsigned char> format;
    format.size = 0; format.capacity = 0; format.data = 0;
    LegacyArray<unsigned int> flags;
    flags.size = 0; flags.capacity = 0; flags.data = 0;
    FunctionSignature *signature = call->callee->signature;
    for (int i = 0; i < call->argumentCount; ++i) {
        Type &type = signature->parameters.begin[i];
        if (format.size >= format.capacity) {
            int newCapacity = format.capacity ? format.capacity * 2 : 16;
            unsigned char *newData = new unsigned char[newCapacity];
            if (format.data)
                std::memcpy(newData, format.data, format.size);
            format.data = newData;
            format.capacity = newCapacity;
        }
        format.data[format.size++] = type.lane[1];

        unsigned int mask = 0;
        if (type.kind == 3)
            mask = 1;
        else if (type.kind & 4) {
            if (type.kind & 256)
                mask = 15;
        }
        if (flags.size >= flags.capacity) {
            int newCapacity = flags.capacity ? flags.capacity * 2 : 16;
            unsigned int *newData = new unsigned int[newCapacity];
            if (flags.data)
                std::memcpy(newData, flags.data, flags.size * sizeof(unsigned int));
            flags.data = newData;
            flags.capacity = newCapacity;
        }
        flags.data[flags.size++] = mask;
    }
    IR::FunCallInfo result;
    result.vectorReturn = (signature->flags & 6) != 6;
    result.format.size = 0;
    result.format.capacity = 0;
    result.format.data = 0;
    if (format.capacity) {
        result.format.data = new unsigned char[format.capacity];
        if (format.data)
            std::memcpy(result.format.data, format.data, format.size);
        result.format.size = format.size;
        result.format.capacity = format.capacity;
    }
    result.parameterFlags.size = 0;
    result.parameterFlags.capacity = 0;
    result.parameterFlags.data = 0;
    if (flags.capacity) {
        result.parameterFlags.data = new unsigned int[flags.capacity];
        if (flags.data)
            std::memcpy(result.parameterFlags.data, flags.data,
                        flags.size * sizeof(unsigned int));
        result.parameterFlags.size = flags.size;
        result.parameterFlags.capacity = flags.capacity;
    }
    return result;
}
