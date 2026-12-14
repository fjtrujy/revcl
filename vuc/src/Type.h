#ifndef VUC_TYPE_H
#define VUC_TYPE_H
#include "TypeFlags.h"

struct Type
{
    unsigned flags, component, width;
    bool isParameter, isConstant, unsizedArray, isUnsigned;
    enum Initialization { Uninitialized };
    explicit Type(Initialization) {}
    Type()
        : flags(ASTTypeVoid), component(0), width(0), isParameter(false), isConstant(false),
          unsizedArray(false), isUnsigned(false)
    {
    }
    Type(unsigned k, bool unsignedValue)
        : flags(k), component(0), width(0), isParameter(false), isConstant(false),
          unsizedArray(false), isUnsigned(unsignedValue)
    {
        if (flags == ASTTypeFloat4)
            flags = TypeFloat4WithComponents;
    }
    Type(const Type &left, const Type &right)
    {
        if ((left.flags & ~static_cast<unsigned>(TypeComponents)) ==
            (right.flags & ~static_cast<unsigned>(TypeComponents)))
            flags = left.flags & right.flags;
        else
            flags = left.flags;
        component = 0;
        isParameter = false;
        isConstant = left.isConstant && right.isConstant;
        unsizedArray = left.unsizedArray || right.unsizedArray;
        width = left.width;
        isUnsigned = left.isUnsigned || right.isUnsigned;
    }
    enum BindingFlags { FromBinding };
    Type(unsigned k, BindingFlags) : flags(k), component(0), width(0), isParameter(false), isConstant(false)
    {
        if (flags & TypeArrayFlag)
            unsizedArray = true;
        else
            unsizedArray = false;
        isUnsigned = false;
        if (flags == ASTTypeFloat4)
            flags = TypeFloat4WithComponents;
    }
    Type(unsigned k) : flags(k), component(0), width(0), isParameter(false), isConstant(false)
    {
        bool p2 = false;
        if (flags & TypeArrayFlag)
            p2 = true;
        unsizedArray = p2;
        isUnsigned = false;
        if (flags == ASTTypeFloat4)
            flags |= TypeComponents;
    }
    Type(int k) : flags(k), component(0), width(0), isParameter(false), isConstant(false)
    {
        bool p2;
        if (flags & TypeArrayFlag)
            p2 = true;
        else
            p2 = false;
        unsizedArray = p2;
        isUnsigned = false;
        if (flags == ASTTypeFloat4)
            flags |= TypeComponents;
    }
    Type(unsigned f, unsigned c, unsigned w, bool p, bool i, bool q, bool r)
        : flags(f), component(c), width(w), isParameter(p), isConstant(i), unsizedArray(q),
          isUnsigned(r)
    {
    }
    inline void Merge(const Type &left, const Type &right)
    {
        if ((left.flags & ~static_cast<unsigned>(TypeComponents)) ==
            (right.flags & ~static_cast<unsigned>(TypeComponents)))
            flags = left.flags & right.flags;
        else
            flags = left.flags;
        component = 0;
        isParameter = false;
        isConstant = left.isConstant && right.isConstant;
        unsizedArray = left.unsizedArray || right.unsizedArray;
        width = left.width;
        isUnsigned = left.isUnsigned || right.isUnsigned;
    }
    bool IsAssignable(const Type &other, bool allow) const __attribute__((pure));
};

inline bool Type::IsAssignable(const Type &other, bool allow) const
{
    if (flags != other.flags)
    {
        if ((flags & ~static_cast<unsigned>(TypeComponents)) == 4 && (other.flags & ~static_cast<unsigned>(TypeComponents)) == ASTTypeFloat4)
        {
            if ((other.flags & flags) == flags)
                return true;
        }
        return false;
    }
    if ((flags & static_cast<unsigned>(TypeArrayFlag)) && !component && other.component)
        return false;
    if (isConstant && (!other.isConstant || !allow))
        return false;
    return true;
}
#endif
