#ifndef VUC_IRUNARYOPERATORS_H
#define VUC_IRUNARYOPERATORS_H
#include "IRKinds.h"
namespace IR {
struct Type_Data;
struct UnOperator_Data
{
    virtual void zzzzMakeRTTIWork()
    {
    }
    UnaryOperatorKind kind;
    explicit UnOperator_Data(int k) : kind(static_cast<UnaryOperatorKind>(k))
    {
    }
};
struct FloatCast_Data : UnOperator_Data
{
    FloatCast_Data() : UnOperator_Data(IR::UnaryFloatCast)
    {
    }
};
struct Float4Cast_Data : UnOperator_Data
{
    Float4Cast_Data() : UnOperator_Data(IR::UnaryFloat4Cast)
    {
    }
};
struct IntCast_Data : UnOperator_Data
{
    Type_Data *type;
    IntCast_Data(Type_Data *t) : UnOperator_Data(IR::UnaryIntCast), type(t)
    {
    }
};
struct Neg_Data : UnOperator_Data
{
    Type_Data *type;
    Neg_Data(Type_Data *t) : UnOperator_Data(IR::UnaryNegate), type(t)
    {
    }
};
struct Not_Data : UnOperator_Data
{
    Not_Data() : UnOperator_Data(IR::UnaryLogicalNot)
    {
    }
};
}
#endif
