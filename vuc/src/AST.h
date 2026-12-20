#ifndef VUC_AST_H
#define VUC_AST_H
#include "Type.h"
#include "ASTNode.h"
#include "ASTNodeList.h"
#include "MLGameString.h"
#include <vector>

struct ASTDecl;
struct ASTVarDecl;
struct ASTFunctionDecl;
struct ASTExpr;
struct ASTLValExpr;
struct ASTModule : ASTNode
{
    ASTNodeList<MLGameString> imports;
    ASTNodeList<ASTVarDecl *> constants;
    ASTNodeList<ASTDecl *> functions;
    ASTModule(const ASTNodeList<MLGameString> &moduleImports,
              const ASTNodeList<ASTVarDecl *> &moduleConstants,
              const ASTNodeList<ASTDecl *> &moduleFunctions)
        : ASTNode(1), imports(moduleImports, true), constants(moduleConstants, true), functions(moduleFunctions, true)
    {
    }
};
struct ASTFunCall : ASTNode
{
    ASTLValExpr *callee;
    ASTNodeList<ASTExpr *> args;
    ASTFunCall(int sourceLine, ASTLValExpr *function, const ASTNodeList<ASTExpr *> &arguments)
        : ASTNode(sourceLine), callee(function), args(arguments, true)
    {
    }
};
struct ASTExpr : ASTNode
{
    enum Kind
    {
        Invalid = -1,
        Binary = 0,
        Unary = 1,
        Constant = 2,
        LValue = 3,
        Call = 4
    } kind;
    Type type;
    ASTExpr(int expressionKind, int sourceLine)
        : ASTNode(sourceLine), kind((Kind)expressionKind), type(ASTTypeError, false)
    {
    }
};
struct ASTBinExpr : ASTExpr
{
    enum Operator
    {
        Add = 0,
        Sub = 1,
        Mul = 2,
        Div = 3,
        Equal = 4,
        NEq = 5,
        GreaterThan = 6,
        LessThan = 7,
        Gte = 8,
        Lte = 9,
        And = 10,
        LogicalOr = 11,
        BitwiseAnd = 12,
        BitwiseOr = 13
    };
    ASTExpr *left, *right;
    Operator operatorKind;
    Type operandType;
    ASTBinExpr(ASTExpr *lhs, ASTExpr *rhs, int operatorKind)
        : ASTExpr(Binary, lhs->line), left(lhs), right(rhs), operatorKind((Operator)operatorKind),
          operandType(ASTTypeError, false)
    {
    }
};
struct ASTUnExpr : ASTExpr
{
    enum Operator
    {
        Not = 0,
        Negate = 1,
        ToInt = 2,
        ToFloat = 3,
        ToFloat4 = 4
    };
    ASTExpr *operand;
    Operator operatorKind;
    Type operandType;
    ASTUnExpr(ASTExpr *expression, int operatorKind)
        : ASTExpr(Unary, expression->line), operand(expression),
          operatorKind((Operator)operatorKind), operandType(ASTTypeError, false)
    {
    }
};
struct ASTConstValExpr : ASTExpr
{
    MLGameString value;
    int literalIndex;
    ASTConstValExpr(int sourceLine, const Type &valueType, const MLGameString &literal)
        : ASTExpr(Constant, sourceLine), value(literal), literalIndex(-1)
    {
        type = valueType;
        type.isConstant = true;
        if (type.flags == ASTTypeInt)
            type.isUnsigned = true;
    }
};
struct SymbolTableEntry;
struct ASTLValExpr : ASTExpr
{
    enum LValKind
    {
        InvalidLValue = -1,
        Identifier = 0,
        Array = 1,
        Member = 2
    } lvalKind;
    SymbolTableEntry *entry;
    ASTLValExpr(int valueKind, int sourceLine)
        : ASTExpr(LValue, sourceLine), lvalKind((LValKind)valueKind)
    {
    }
};
struct ASTLValIDExpr : ASTLValExpr
{
    MLGameString name;
    ASTLValIDExpr(int sourceLine, const MLGameString &identifier)
        : ASTLValExpr(Identifier, sourceLine), name(identifier)
    {
    }
};
struct ASTLValArrayExpr : ASTLValExpr
{
    ASTLValExpr *base;
    ASTExpr *index;
    ASTLValArrayExpr(ASTLValExpr *array, ASTExpr *subscript)
        : ASTLValExpr(Array, array->line), base(array), index(subscript)
    {
    }
};
struct ASTLValMemExpr : ASTLValExpr
{
    ASTLValExpr *base, *member;
    ASTLValMemExpr(ASTLValExpr *object, ASTLValExpr *memberExpression)
        : ASTLValExpr(Member, object->line), base(object), member(memberExpression)
    {
    }
};
struct ASTFunCallExpr : ASTExpr
{
    ASTFunCall *call;
    ASTFunCallExpr(ASTFunCall *functionCall) : ASTExpr(Call, functionCall->line), call(functionCall)
    {
    }
};
struct ASTStmt;
struct ASTDecl : ASTNode
{
    enum Kind
    {
        Invalid = -1,
        Variable = 0,
        ArrayVariable = 1,
        FunctionSignature = 2,
        Function = 3
    } kind;
    ASTDecl(int declarationKind, int sourceLine) : ASTNode(sourceLine), kind((Kind)declarationKind)
    {
    }
};
struct ASTVarDecl : ASTDecl
{
    MLGameString name;
    Type type;
    ASTStmt *initializer;
    SymbolTableEntry *entry;
    ASTVarDecl(int sourceLine, const Type *declaredType, const MLGameString &identifier,
               ASTStmt *initialization)
        : ASTDecl(Variable, sourceLine), name(identifier), type(ASTTypeError, false), initializer(initialization)
    {
        if (declaredType)
            type = *declaredType;
    }
    ASTVarDecl(int sourceLine, const Type *declaredType, const MLGameString &identifier)
        : ASTDecl(Variable, sourceLine), name(identifier), type(ASTTypeError, false), initializer(0)
    {
        if (declaredType)
            type = *declaredType;
    }
};
struct ASTArrayVarDecl : ASTVarDecl
{
    MLGameString length;
    ASTArrayVarDecl(int sourceLine, const Type *elementType, const MLGameString &identifier,
                    const MLGameString &arrayLength)
        : ASTVarDecl(sourceLine, elementType, identifier), length(arrayLength)
    {
        kind = ArrayVariable;
    }
};
struct ASTFuncDecl : ASTDecl
{
    MLGameString name;
    ASTNodeList<ASTVarDecl *> parameters;
    SymbolTableEntry *entry, *result;
    int reservedWord; // Unreferenced original layout word; meaning not established.
    ASTFuncDecl(int sourceLine, const MLGameString &identifier,
                const ASTNodeList<ASTVarDecl *> &formalParameters)
        : ASTDecl(FunctionSignature, sourceLine), name(identifier), parameters(formalParameters, true),
          result(0)
    {
    }
};
struct ASTFunctionDecl : ASTDecl
{
    ASTFuncDecl *signature;
    ASTStmt *body;
    Type returnType;
    ASTFunctionDecl(const Type *resultType, ASTFuncDecl *functionSignature, ASTStmt *functionBody)
        : ASTDecl(Function, functionSignature->line), signature(functionSignature),
          body(functionBody), returnType(ASTTypeError, false)
    {
        if (resultType)
            returnType = *resultType;
    }
};
struct ASTStmt : ASTNode
{
    enum Kind
    {
        Invalid = -1,
        IfStmt = 0,
        DoStmt = 1,
        For = 2,
        Assign = 3,
        Block = 4,
        Call = 5,
        Declaration = 6,
        Return = 7,
        Break = 8,
        InlineAsm = 9
    } kind;
    ASTStmt(int statementKind, int sourceLine) : ASTNode(sourceLine), kind((Kind)statementKind)
    {
    }
};
struct ASTIfStmt : ASTStmt
{
    ASTExpr *condition;
    ASTStmt *body, *otherwise;
    ASTIfStmt(ASTExpr *test, ASTStmt *thenBody, ASTStmt *elseBody = 0)
        : ASTStmt(IfStmt, test->line), condition(test), body(thenBody), otherwise(elseBody)
    {
    }
};
struct ASTDoStmt : ASTStmt
{
    ASTExpr *condition;
    ASTStmt *body;
    SymbolTableEntry *loop;
    ASTDoStmt(ASTExpr *test, ASTStmt *loopBody)
        : ASTStmt(DoStmt, test->line), condition(test), body(loopBody)
    {
    }
};
struct ASTForStmt : ASTStmt
{
    ASTDecl *initial;
    ASTExpr *condition;
    ASTStmt *step, *body;
    SymbolTableEntry *loop;
    ASTForStmt(ASTDecl *initializer, ASTExpr *test, ASTStmt *increment, ASTStmt *loopBody);
};
struct ASTAssignStmt : ASTStmt
{
    ASTLValExpr *left;
    ASTExpr *right;
    Type type;
    bool allowConstant;
    ASTAssignStmt(ASTLValExpr *destination, ASTExpr *expression, bool allow = false)
        : ASTStmt(Assign, destination->line), left(destination), right(expression), type(ASTTypeError, false),
          allowConstant(allow)
    {
    }
};
struct ASTBlockStmt : ASTStmt
{
    ASTNodeList<ASTStmt *> statements;
    ASTBlockStmt(const ASTNodeList<ASTStmt *> &bodyStatements, int sourceLine)
        : ASTStmt(Block, sourceLine), statements(bodyStatements, true)
    {
    }
};
struct ASTFunCallStmt : ASTStmt
{
    ASTFunCall *call;
    ASTFunCallStmt(ASTFunCall *functionCall) : ASTStmt(Call, functionCall->line), call(functionCall)
    {
    }
};
struct ASTVarDeclStmt : ASTStmt
{
    ASTDecl *decl;
    ASTVarDeclStmt(ASTDecl *declaration);
};
struct RegNameString : MLGameString
{
    RegNameString(const char *text, bool temporary) : MLGameString(text, temporary) {}
};
struct ASTReturnStmt : ASTStmt
{
    ASTStmt *value;
    SymbolTableEntry *function;
    static RegNameString regName;
    ASTReturnStmt(int sourceLine, ASTStmt *returnValue = 0)
        : ASTStmt(Return, sourceLine), value(returnValue)
    {
    }
};
struct ASTBreakStmt : ASTStmt
{
    SymbolTableEntry *loop;
    ASTBreakStmt(int sourceLine) : ASTStmt(Break, sourceLine), loop(0)
    {
    }
};
struct AsmVariable
{
    unsigned offset;
    SymbolTableEntry *symbol;
    AsmVariable() : offset(0), symbol(0) {}
    AsmVariable(unsigned position, SymbolTableEntry *entry) : offset(position), symbol(entry) {}
};
struct ASTAsmStmt : ASTStmt
{
    MLGameString text;
    std::vector<AsmVariable> variables;
    const char *Text() const { return text.c_str(); }
    std::vector<AsmVariable> &Variables() { return variables; }
    ASTAsmStmt(int sourceLine, const char *assemblyText) : ASTStmt(InlineAsm, sourceLine)
    {
        text = MLGameString(assemblyText, false);
    }
};
inline ASTForStmt::ASTForStmt(ASTDecl *initializer, ASTExpr *test, ASTStmt *increment,
                              ASTStmt *loopBody)
    : ASTStmt(For, 0), initial(initializer), condition(test), step(increment), body(loopBody)
{
    if (initializer)
        line = initializer->line;
}
inline ASTVarDeclStmt::ASTVarDeclStmt(ASTDecl *declaration)
    : ASTStmt(Declaration, declaration->line), decl(declaration)
{
}
#endif
