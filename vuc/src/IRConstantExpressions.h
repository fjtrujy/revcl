#ifndef VUC_IRCONSTANTEXPRESSIONS_H
#define VUC_IRCONSTANTEXPRESSIONS_H
#include "IRExpression.h"
#include "IRUnaryOperators.h"
#include "IRCallInfo.h"
#include "MLGameString.h"
namespace IR
{
struct Type_Data;
struct ConstLit_Data : Expr_Data
{
    MLGameString value;
    ConstLit_Data(const MLGameString &literal) : Expr_Data(IR::ExprLiteral), value(literal)
    {
    }
};
struct ConstExpr_Data : Expr_Data
{
    ConstExpr_Data(const ConstExpr_Data &other)
        : Expr_Data(IR::ExprConstant), type(other.type), expr(other.expr)
    {
    }
    Type_Data *type;
    Expr_Data *expr;
    ConstExpr_Data(Type_Data *const &valueType, Expr_Data *const &expression)
        : Expr_Data(IR::ExprConstant), type(valueType), expr(expression)
    {
    }
};
} // namespace IR
#endif
