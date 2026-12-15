#ifndef VUC_IRSTATEMENTS_H
#define VUC_IRSTATEMENTS_H
#include "IRStatement.h"
#include "IRCallInfo.h"
#include "AST.h"
namespace IR
{
struct Expr_Data;
struct Asm_Data : Stmt_Data
{
    MLGameString text;
    std::vector<AsmVariable> variables;
    int line;
    Asm_Data(const MLGameString &assemblyText, const std::vector<AsmVariable> &boundVariables,
             const int &sourceLine)
        : Stmt_Data(IR::StmtInlineAsm), text(assemblyText), variables(boundVariables),
          line(sourceLine)
    {
    }
};
struct Seq_Data : Stmt_Data
{
    Stmt_Data *first, *second;
    Seq_Data(Stmt_Data *const &firstStatement, Stmt_Data *const &secondStatement)
        : Stmt_Data(IR::StmtSequence), first(firstStatement), second(secondStatement)
    {
    }
};
struct Jump_Data : Stmt_Data
{
    MLGameString label;
    int line;
    Jump_Data(const int &sourceLine, const MLGameString &targetLabel)
        : Stmt_Data(IR::StmtJump), label(targetLabel), line(sourceLine)
    {
    }
};
struct FunCallStmt_Data : Stmt_Data
{
    MLGameString name;
    ASTNodeList<Expr_Data *> args;
    FunCallInfo info;
    int line;
    FunCallStmt_Data(const MLGameString &calleeName, const ASTNodeList<Expr_Data *> &arguments,
                     const FunCallInfo &callInfo, const int &sourceLine)
        : Stmt_Data(IR::StmtCall), name(calleeName), args(arguments), info(callInfo),
          line(sourceLine)
    {
    }
};
struct Assign_Data : Stmt_Data
{
    Expr_Data *left, *right;
    int line;
    Assign_Data(Expr_Data *destination, Expr_Data *source, const int &sourceLine)
        : Stmt_Data(IR::StmtAssign), left(destination), right(source), line(sourceLine)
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
    For_Data(Stmt_Data *initializer, Expr_Data *testExpression, Stmt_Data *increment,
             Stmt_Data *loopBody, const MLGameString &exitLabel, const int &sourceLine)
        : Stmt_Data(IR::StmtFor), initial(initializer), condition(testExpression), step(increment),
          body(loopBody), exit(exitLabel), line(sourceLine)
    {
    }
};
struct Do_Data : Stmt_Data
{
    Expr_Data *condition;
    Stmt_Data *body;
    MLGameString exit;
    int line;
    Do_Data(Expr_Data *testExpression, Stmt_Data *loopBody, const MLGameString &exitLabel,
            const int &sourceLine)
        : Stmt_Data(IR::StmtDo), condition(testExpression), body(loopBody), exit(exitLabel),
          line(sourceLine)
    {
    }
};
struct If_Data : Stmt_Data
{
    Expr_Data *condition;
    Stmt_Data *body, *otherwise;
    int line;
    If_Data(Expr_Data *testExpression, Stmt_Data *thenBranch, Stmt_Data *elseBranch,
            const int &sourceLine)
        : Stmt_Data(IR::StmtIf), condition(testExpression), body(thenBranch), otherwise(elseBranch),
          line(sourceLine)
    {
    }
};
} // namespace IR
#endif
