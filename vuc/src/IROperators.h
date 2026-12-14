#ifndef VUC_IR_OPERATORS_H
#define VUC_IR_OPERATORS_H
#include "IRKinds.h"
namespace IR {
struct Type_Data;
struct Operator_Data
{
    virtual void zzzzMakeRTTIWork() {}
    BinaryOperatorKind kind;
    explicit Operator_Data(int k) : kind(static_cast<BinaryOperatorKind>(k))
    {
    }
};
struct Or_Data : Operator_Data
{
    Or_Data() : Operator_Data(IR::OpLogicalOr)
    {
    }
};
struct And_Data : Operator_Data
{
    And_Data() : Operator_Data(IR::OpLogicalAnd)
    {
    }
};
struct Lte_Data : Operator_Data
{
    Type_Data *type;
    explicit Lte_Data(Type_Data *t) : Operator_Data(IR::OpLessEqual), type(t)
    {
    }
};
struct Gte_Data : Operator_Data
{
    Type_Data *type;
    explicit Gte_Data(Type_Data *t) : Operator_Data(IR::OpGreaterEqual), type(t)
    {
    }
};
struct Lt_Data : Operator_Data
{
    Type_Data *type;
    explicit Lt_Data(Type_Data *t) : Operator_Data(IR::OpLess), type(t)
    {
    }
};
struct Gt_Data : Operator_Data
{
    Type_Data *type;
    explicit Gt_Data(Type_Data *t) : Operator_Data(IR::OpGreater), type(t)
    {
    }
};
struct NEq_Data : Operator_Data
{
    Type_Data *type;
    explicit NEq_Data(Type_Data *t) : Operator_Data(IR::OpNotEqual), type(t)
    {
    }
};
struct Eq_Data : Operator_Data
{
    Type_Data *type;
    explicit Eq_Data(Type_Data *t) : Operator_Data(IR::OpEqual), type(t)
    {
    }
};
struct BitwiseOr_Data : Operator_Data
{
    BitwiseOr_Data() : Operator_Data(IR::OpBitwiseOr)
    {
    }
};
struct BitwiseAnd_Data : Operator_Data
{
    BitwiseAnd_Data() : Operator_Data(IR::OpBitwiseAnd)
    {
    }
};
struct Div_Data : Operator_Data
{
    Type_Data *type;
    explicit Div_Data(Type_Data *t) : Operator_Data(IR::OpDivide), type(t)
    {
    }
};
struct Mul_Data : Operator_Data
{
    Type_Data *type;
    explicit Mul_Data(Type_Data *t) : Operator_Data(IR::OpMultiply), type(t)
    {
    }
};
struct Sub_Data : Operator_Data
{
    Type_Data *type;
    explicit Sub_Data(Type_Data *t) : Operator_Data(IR::OpSubtract), type(t)
    {
    }
};
struct Add_Data : Operator_Data
{
    Type_Data *type;
    explicit Add_Data(Type_Data *t) : Operator_Data(IR::OpAdd), type(t)
    {
    }
};
}
#endif
