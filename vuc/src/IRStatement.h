#ifndef VUC_IRSTATEMENT_H
#define VUC_IRSTATEMENT_H
#include "IRKinds.h"
namespace IR
{
struct Expr_Data;
struct Stmt_Data
{
    virtual void zzzzMakeRTTIWork()
    {
    }
    int kind;
    explicit Stmt_Data(StatementKind statementKind) : kind(statementKind)
    {
    }
};
} // namespace IR
#endif
