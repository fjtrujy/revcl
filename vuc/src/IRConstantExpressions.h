#ifndef VUC_IRCONSTANTEXPRESSIONS_H
#define VUC_IRCONSTANTEXPRESSIONS_H
#include "IRExpression.h"
#include "IRUnaryOperators.h"
#include "IRCallInfo.h"
#include "MLGameString.h"
namespace IR {
struct Type_Data;
struct ConstLit_Data : Expr_Data
{
    MLGameString value;
    ConstLit_Data(const MLGameString &n) : Expr_Data(IR::ExprLiteral), value(n)
    {
    }
};
struct ConstExpr_Data : Expr_Data
{
    ConstExpr_Data(const ConstExpr_Data &o) : Expr_Data(IR::ExprConstant), type(o.type), expr(o.expr) {}
    Type_Data *type;
    Expr_Data *expr;
    ConstExpr_Data(Type_Data *const &t, Expr_Data *const &e)
        : Expr_Data(IR::ExprConstant), type(t), expr(e)
    {
    }
};
}
#endif
