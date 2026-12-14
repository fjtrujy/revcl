#ifndef VUC_IRSTATEMENTS_H
#define VUC_IRSTATEMENTS_H
#include "IRStatement.h"
#include "IRCallInfo.h"
#include "AST.h"
namespace IR {
struct Expr_Data;
struct Asm_Data : Stmt_Data
{
    MLGameString text;
    std::vector<AsmVariable> variables;
    int line;
    Asm_Data(const MLGameString &t, const std::vector<AsmVariable> &v, const int &l)
        : Stmt_Data(IR::StmtInlineAsm), text(t), variables(v), line(l)
    {
    }
};
struct Seq_Data : Stmt_Data
{
    Stmt_Data *first, *second;
    Seq_Data(Stmt_Data *const &a, Stmt_Data *const &b)
        : Stmt_Data(IR::StmtSequence), first(a), second(b)
    {
    }
};
struct Jump_Data : Stmt_Data
{
    MLGameString label;
    int line;
    Jump_Data(const int &l, const MLGameString &n) : Stmt_Data(IR::StmtJump), label(n), line(l)
    {
    }
};
struct FunCallStmt_Data : Stmt_Data
{
    MLGameString name;
    ASTNodeList<Expr_Data *> args;
    FunCallInfo info;
    int line;
    FunCallStmt_Data(const MLGameString &n, const ASTNodeList<Expr_Data *> &a, const FunCallInfo &i,
                     const int &l)
        : Stmt_Data(IR::StmtCall), name(n), args(a), info(i), line(l)
    {
    }
};
struct Assign_Data : Stmt_Data
{
    Expr_Data *left, *right;
    int line;
    Assign_Data(Expr_Data *a, Expr_Data *b, const int &l)
        : Stmt_Data(IR::StmtAssign), left(a), right(b), line(l)
    {
    }
};
struct For_Data : Stmt_Data
{
    Stmt_Data *initial;
    Expr_Data *condition;
    Stmt_Data *step, *body;
    MLGameString exit;
    int line;
    For_Data(Stmt_Data *i, Expr_Data *c, Stmt_Data *s, Stmt_Data *b, const MLGameString &e,
             const int &l)
        : Stmt_Data(IR::StmtFor), initial(i), condition(c), step(s), body(b), exit(e), line(l)
    {
    }
};
struct Do_Data : Stmt_Data
{
    Expr_Data *condition;
    Stmt_Data *body;
    MLGameString exit;
    int line;
    Do_Data(Expr_Data *c, Stmt_Data *b, const MLGameString &e, const int &l)
        : Stmt_Data(IR::StmtDo), condition(c), body(b), exit(e), line(l)
    {
    }
};
struct If_Data : Stmt_Data
{
    Expr_Data *condition;
    Stmt_Data *body, *otherwise;
    int line;
    If_Data(Expr_Data *c, Stmt_Data *b, Stmt_Data *o, const int &l)
        : Stmt_Data(IR::StmtIf), condition(c), body(b), otherwise(o), line(l)
    {
    }
};
}
#endif
