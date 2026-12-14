#ifndef VUC_IRUNARYEXPRESSION_H
#define VUC_IRUNARYEXPRESSION_H
#include "IRExpression.h"
#include "IRUnaryOperators.h"
#include "IRCallInfo.h"
#include "MLGameString.h"
namespace IR {
struct Type_Data;
struct UnOp_Data : Expr_Data
{
    UnOperator_Data *operation;
    Expr_Data *expr;
    UnOp_Data(UnOperator_Data *const &o, Expr_Data *e)
        : Expr_Data(IR::ExprUnary), operation(o), expr(e)
    {
    }
};

}
#endif
