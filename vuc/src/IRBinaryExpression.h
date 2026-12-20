#ifndef VUC_IRBINARYEXPRESSION_H
#define VUC_IRBINARYEXPRESSION_H
#include "IRExpression.h"
#include "IROperators.h"
namespace IR
{
struct Type_Data;
struct BinOp_Data : Expr_Data
{
    Operator_Data *operation;
    Expr_Data *left, *right;
    BinOp_Data(Operator_Data *const &binaryOperator, Expr_Data *const &leftOperand,
               Expr_Data *const &rightOperand)
        : Expr_Data(IR::ExprBinary), operation(binaryOperator), left(leftOperand),
          right(rightOperand)
    {
    }
};
} // namespace IR
#endif
