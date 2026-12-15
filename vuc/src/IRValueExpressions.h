#ifndef VUC_IRVALUEEXPRESSIONS_H
#define VUC_IRVALUEEXPRESSIONS_H
#include "IRExpression.h"
#include "IRUnaryOperators.h"
#include "IRCallInfo.h"
#include "MLGameString.h"
namespace IR
{
struct Type_Data;
struct FunCall_Data : Expr_Data
{
    MLGameString name;
    ASTNodeList<Expr_Data *> args;
    FunCallInfo info;
    FunCall_Data(const MLGameString &calleeName, const ASTNodeList<Expr_Data *> &arguments,
                 const FunCallInfo &callInfo)
        : Expr_Data(IR::ExprCall), name(calleeName), args(arguments), info(callInfo)
    {
    }
};
struct Mem_Data : Expr_Data
{
    Type_Data *type;
    Expr_Data *address;
    Mem_Data(Type_Data *const &valueType, Expr_Data *const &addressExpression)
        : Expr_Data(IR::ExprMemory), type(valueType), address(addressExpression)
    {
    }
};
struct IndReg_Data : Expr_Data
{
    MLGameString name;
    Type_Data *type;
    Expr_Data *index;
#ifdef REVCL_VUC_NATIVE_ABI
    unsigned arrayLength;
#endif
    IndReg_Data(const MLGameString &registerName, Type_Data *const &valueType,
                Expr_Data *const &indexExpression)
        : Expr_Data(IR::ExprIndexedRegister), name(registerName), type(valueType),
          index(indexExpression)
    {
#ifdef REVCL_VUC_NATIVE_ABI
        arrayLength = 0;
#endif
    }
};
struct Reg_Data : Expr_Data
{
    MLGameString name;
    Type_Data *type;
    Reg_Data(const MLGameString &registerName, Type_Data *const &valueType)
        : Expr_Data(IR::ExprRegister), name(registerName), type(valueType)
    {
    }
};

} // namespace IR
#endif
