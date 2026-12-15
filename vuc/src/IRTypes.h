#ifndef VUC_IR_TYPES_H
#define VUC_IR_TYPES_H
#include "IRKinds.h"
namespace IR
{
struct Type_Data
{
    virtual void zzzzMakeRTTIWork()
    {
    }
    unsigned kind;
    explicit Type_Data(TypeKind typeKind) : kind(typeKind)
    {
    }
};
struct UInt_Data : Type_Data
{
    UInt_Data() : Type_Data(IR::TypeUInt)
    {
    }
};
struct Int_Data : Type_Data
{
    Int_Data() : Type_Data(IR::TypeInt)
    {
    }
};
struct Float4_Data : Type_Data
{
    unsigned channels, selectedComponents;
    Float4_Data(const Float4_Data &other) : Type_Data(IR::TypeFloat4)
    {
        const unsigned &channelMask = other.channels;
        const unsigned &componentMask = other.selectedComponents;
        channels = channelMask;
        selectedComponents = componentMask;
    }
    Float4_Data(unsigned channelMask, unsigned componentMask)
        : Type_Data(IR::TypeFloat4), channels(channelMask), selectedComponents(componentMask)
    {
    }
};
struct Float_Data : Type_Data
{
    unsigned selectedComponents;
    explicit Float_Data(const unsigned &componentMask)
        : Type_Data(IR::TypeFloat), selectedComponents(componentMask)
    {
    }
};
struct Array_Data : Type_Data
{
    Type_Data *inner;
    unsigned count;
    Array_Data(Type_Data *elementType, const unsigned &elementCount)
        : Type_Data(IR::TypeArray), inner(elementType), count(elementCount)
    {
    }
};

} // namespace IR
#endif
