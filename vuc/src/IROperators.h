#ifndef VUC_IR_OPERATORS_H
#define VUC_IR_OPERATORS_H
#include "IRKinds.h"
namespace IR
{
struct Type_Data;
struct Operator_Data
{
    virtual void zzzzMakeRTTIWork()
    {
    }
    BinaryOperatorKind kind;
    explicit Operator_Data(BinaryOperatorKind operatorKind) : kind(operatorKind)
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
    explicit Lte_Data(Type_Data *operandType) : Operator_Data(IR::OpLessEqual), type(operandType)
    {
    }
};
struct Gte_Data : Operator_Data
{
    Type_Data *type;
    explicit Gte_Data(Type_Data *operandType) : Operator_Data(IR::OpGreaterEqual), type(operandType)
    {
    }
};
struct Lt_Data : Operator_Data
{
    Type_Data *type;
    explicit Lt_Data(Type_Data *operandType) : Operator_Data(IR::OpLess), type(operandType)
    {
    }
};
struct Gt_Data : Operator_Data
{
    Type_Data *type;
    explicit Gt_Data(Type_Data *operandType) : Operator_Data(IR::OpGreater), type(operandType)
    {
    }
};
struct NEq_Data : Operator_Data
{
    Type_Data *type;
    explicit NEq_Data(Type_Data *operandType) : Operator_Data(IR::OpNotEqual), type(operandType)
    {
    }
};
struct Eq_Data : Operator_Data
{
    Type_Data *type;
    explicit Eq_Data(Type_Data *operandType) : Operator_Data(IR::OpEqual), type(operandType)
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
    explicit Div_Data(Type_Data *operandType) : Operator_Data(IR::OpDivide), type(operandType)
    {
    }
};
struct Mul_Data : Operator_Data
{
    Type_Data *type;
    explicit Mul_Data(Type_Data *operandType) : Operator_Data(IR::OpMultiply), type(operandType)
    {
    }
};
struct Sub_Data : Operator_Data
{
    Type_Data *type;
    explicit Sub_Data(Type_Data *operandType) : Operator_Data(IR::OpSubtract), type(operandType)
    {
    }
};
struct Add_Data : Operator_Data
{
    Type_Data *type;
    explicit Add_Data(Type_Data *operandType) : Operator_Data(IR::OpAdd), type(operandType)
    {
    }
};
} // namespace IR
#endif
