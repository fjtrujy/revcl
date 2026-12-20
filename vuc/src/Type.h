#ifndef VUC_TYPE_H
#define VUC_TYPE_H
#include "TypeFlags.h"

struct Type
{
    unsigned flags, arrayLength, componentBits;
    bool isParameter, isConstant, unsizedArray, isUnsigned;
    enum Initialization
    {
        Uninitialized
    };
    explicit Type(Initialization)
    {
    }
    Type()
        : flags(ASTTypeVoid), arrayLength(0), componentBits(0), isParameter(false),
          isConstant(false), unsizedArray(false), isUnsigned(false)
    {
    }
    Type(unsigned typeFlags, bool unsignedValue)
        : flags(typeFlags), arrayLength(0), componentBits(0), isParameter(false), isConstant(false),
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
        arrayLength = 0;
        isParameter = false;
        isConstant = left.isConstant && right.isConstant;
        unsizedArray = left.unsizedArray || right.unsizedArray;
        componentBits = left.componentBits;
        isUnsigned = left.isUnsigned || right.isUnsigned;
    }
    enum BindingFlags
    {
        FromBinding
    };
    Type(unsigned typeFlags, BindingFlags)
        : flags(typeFlags), arrayLength(0), componentBits(0), isParameter(false), isConstant(false)
    {
        if (flags & TypeArrayFlag)
            unsizedArray = true;
        else
            unsizedArray = false;
        isUnsigned = false;
        if (flags == ASTTypeFloat4)
            flags = TypeFloat4WithComponents;
    }
    Type(unsigned typeFlags)
        : flags(typeFlags), arrayLength(0), componentBits(0), isParameter(false), isConstant(false)
    {
        bool isUnsized = false;
        if (flags & TypeArrayFlag)
            isUnsized = true;
        unsizedArray = isUnsized;
        isUnsigned = false;
        if (flags == ASTTypeFloat4)
            flags |= TypeComponents;
    }
    Type(int typeFlags)
        : flags(typeFlags), arrayLength(0), componentBits(0), isParameter(false), isConstant(false)
    {
        bool isUnsized;
        if (flags & TypeArrayFlag)
            isUnsized = true;
        else
            isUnsized = false;
        unsizedArray = isUnsized;
        isUnsigned = false;
        if (flags == ASTTypeFloat4)
            flags |= TypeComponents;
    }
    Type(unsigned typeFlags, unsigned length, unsigned selectedComponents, bool parameter,
         bool constant, bool unsized, bool unsignedValue)
        : flags(typeFlags), arrayLength(length), componentBits(selectedComponents),
          isParameter(parameter), isConstant(constant), unsizedArray(unsized),
          isUnsigned(unsignedValue)
    {
    }
    inline void Merge(const Type &left, const Type &right)
    {
        if ((left.flags & ~static_cast<unsigned>(TypeComponents)) ==
            (right.flags & ~static_cast<unsigned>(TypeComponents)))
            flags = left.flags & right.flags;
        else
            flags = left.flags;
        arrayLength = 0;
        isParameter = false;
        isConstant = left.isConstant && right.isConstant;
        unsizedArray = left.unsizedArray || right.unsizedArray;
        componentBits = left.componentBits;
        isUnsigned = left.isUnsigned || right.isUnsigned;
    }
    bool IsAssignable(const Type &other, bool allowConstantAssignment) const __attribute__((pure));
};

inline bool Type::IsAssignable(const Type &other, bool allowConstantAssignment) const
{
    if (flags != other.flags)
    {
        if ((flags & ~static_cast<unsigned>(TypeComponents)) == ASTTypeFloat4 &&
            (other.flags & ~static_cast<unsigned>(TypeComponents)) == ASTTypeFloat4)
        {
            if ((other.flags & flags) == flags)
                return true;
        }
        return false;
    }
    if ((flags & static_cast<unsigned>(TypeArrayFlag)) && !arrayLength && other.arrayLength)
        return false;
    if (isConstant && (!other.isConstant || !allowConstantAssignment))
        return false;
    return true;
}
#endif
