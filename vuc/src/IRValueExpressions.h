#ifndef VUC_IRVALUEEXPRESSIONS_H
#define VUC_IRVALUEEXPRESSIONS_H
#include "IRExpression.h"
#include "IRUnaryOperators.h"
#include "IRCallInfo.h"
#include "MLGameString.h"
namespace IR {
struct Type_Data;
struct FunCall_Data : Expr_Data
{
    MLGameString name;
    ASTNodeList<Expr_Data *> args;
    FunCallInfo info;
    FunCall_Data(const MLGameString &n, const ASTNodeList<Expr_Data *> &a, const FunCallInfo &i)
        : Expr_Data(IR::ExprCall), name(n), args(a), info(i)
    {
    }
};
struct Mem_Data : Expr_Data
{
    Type_Data *type;
    Expr_Data *address;
    Mem_Data(Type_Data *const &t, Expr_Data *const &e)
        : Expr_Data(IR::ExprMemory), type(t), address(e)
    {
    }
};
struct IndReg_Data : Expr_Data
{
    MLGameString name;
    Type_Data *type;
    Expr_Data *index;
    IndReg_Data(const MLGameString &n, Type_Data *const &t, Expr_Data *const &e)
        : Expr_Data(IR::ExprIndexedRegister), name(n), type(t), index(e)
    {
    }
};
struct Reg_Data : Expr_Data
{
    MLGameString name;
    Type_Data *type;
    Reg_Data(const MLGameString &n, Type_Data *const &t)
        : Expr_Data(IR::ExprRegister), name(n), type(t)
    {
    }
};

}
#endif
