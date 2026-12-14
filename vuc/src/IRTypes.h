#ifndef VUC_IR_TYPES_H
#define VUC_IR_TYPES_H
#include "IRKinds.h"
namespace IR {
struct Type_Data
{
    virtual void zzzzMakeRTTIWork()
    {
    }
    unsigned kind;
    explicit Type_Data(unsigned k) : kind(k)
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
    unsigned channel, width;
    Float4_Data(const Float4_Data &other) : Type_Data(IR::TypeFloat4)
    {
        const unsigned &c = other.channel;
        const unsigned &w = other.width;
        channel = c;
        width = w;
    }
    Float4_Data(unsigned c, unsigned w) : Type_Data(IR::TypeFloat4), channel(c), width(w)
    {
    }
};
struct Float_Data : Type_Data
{
    unsigned width;
    explicit Float_Data(const unsigned &n) : Type_Data(IR::TypeFloat), width(n)
    {
    }
};
struct Array_Data : Type_Data
{
    Type_Data *inner;
    unsigned count;
    Array_Data(Type_Data *i, const unsigned &n) : Type_Data(IR::TypeArray), inner(i), count(n)
    {
    }
};

}
#endif
