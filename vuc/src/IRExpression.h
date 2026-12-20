#ifndef VUC_IREXPRESSION_H
#define VUC_IREXPRESSION_H
#include "IRKinds.h"
namespace IR
{
struct Type_Data;
struct Expr_Data
{
    virtual void zzzzMakeRTTIWork()
    {
    }
    int kind;
    explicit Expr_Data(ExprKind expressionKind) : kind(expressionKind)
    {
    }
};
} // namespace IR
#endif
