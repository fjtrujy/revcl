#ifndef VUC_IRBINARYEXPRESSION_H
#define VUC_IRBINARYEXPRESSION_H
#include "IRExpression.h"
#include "IROperators.h"
namespace IR {
struct Type_Data;
struct BinOp_Data : Expr_Data
{
    Operator_Data *operation;
    Expr_Data *left, *right;
    BinOp_Data(Operator_Data *const &o, Expr_Data *const &a, Expr_Data *const &b)
        : Expr_Data(IR::ExprBinary), operation(o), left(a), right(b)
    {
    }
};
}
#endif
