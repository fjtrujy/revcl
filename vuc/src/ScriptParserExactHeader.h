#include "TypeFlags.h"
// Provisional parser AST constructor model. Layouts from original reduction
// actions; kept isolated from accepted reconstruction translation units.
#include "../src/MLGameString.h"
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <vector>
extern int script_line;
extern char asmBuffer[];
extern int script_lex();
extern void script_error(const char *);
// glibc 2.3.2 inlined atoi/strtol through this ABI entry point.
extern "C" long __strtol_internal(const char *, char **, int, int);
static inline unsigned ParserArrayLength(const char *s)
{
    return __strtol_internal(s, 0, 10, 0);
}
struct Type
{
    unsigned flags, component, width;
    bool isParameter, isConstant, unsizedArray, isUnsigned;
    Type(unsigned k = 0, bool u = false)
        : flags(k), component(0), width(0), isParameter(false), isConstant(false),
          unsizedArray(false), isUnsigned(u)
    {
        if (flags == 4)
            flags = TypeFloat4WithComponents;
    }
};
template <class T> struct ASTNodeList
{
    int length, capacity;
    T *entries;
    static void *operator new(std::size_t n)
    {
        return ::operator new[](n);
    }
    ASTNodeList() : length(0), capacity(0), entries(0)
    {
    }
    ASTNodeList(const ASTNodeList &o) __attribute__((always_inline));
    void Resize(int cap, const ASTNodeList &src) __attribute__((always_inline));
    void Add(const T &x) __attribute__((always_inline));
};
template <class T> inline ASTNodeList<T>::ASTNodeList(const ASTNodeList &o)
{
    capacity = 0;
    entries = 0;
    length = 0;
    int cap = o.capacity;
    if (cap)
    {
        T *old = o.entries;
        int n = o.length;
        entries = static_cast<T *>(::operator new[](cap * sizeof(T)));
        if (old)
            __builtin_memcpy(entries, old, n * sizeof(T));
        capacity = cap;
        length = n;
    }
}
template <class T> inline void ASTNodeList<T>::Resize(int cap, const ASTNodeList &src)
{
    T *old = src.entries;
    int n = src.length;
    entries = static_cast<T *>(::operator new[](cap * sizeof(T)));
    if (old)
        __builtin_memcpy(entries, old, n * sizeof(T));
    capacity = cap;
    length = n;
}
template <class T> inline void ASTNodeList<T>::Add(const T &x)
{
    if (length >= capacity)
        Resize(capacity ? capacity * 2 : 16, *this);
    entries[length++] = x;
}
struct ASTNode
{
#ifdef VUC_SCRIPT_PARSER_FULL_UNIT
    virtual void apa()
    {
    }
#else
    virtual void apa();
#endif
    static void *operator new(std::size_t);
    int line;
    ASTNode(int sourceLine) : line(sourceLine)
    {
    }
};
struct ASTVarDecl;
struct ASTFunctionDecl;
struct ASTExpr;
struct ASTLValExpr;
struct ASTModule : ASTNode
{
    ASTNodeList<MLGameString> imports;
    ASTNodeList<ASTVarDecl *> constants;
    ASTNodeList<ASTFunctionDecl *> functions;
    ASTModule(const ASTNodeList<MLGameString> &moduleImports,
              const ASTNodeList<ASTVarDecl *> &moduleConstants,
              const ASTNodeList<ASTFunctionDecl *> &moduleFunctions)
        : ASTNode(1), imports(moduleImports), constants(moduleConstants), functions(moduleFunctions)
    {
    }
};
struct ASTFunCall : ASTNode
{
    ASTLValExpr *callee;
    ASTNodeList<ASTExpr *> args;
    ASTFunCall(int sourceLine, ASTLValExpr *function, const ASTNodeList<ASTExpr *> &arguments)
        : ASTNode(sourceLine), callee(function), args(arguments)
    {
    }
};
struct ASTExpr : ASTNode
{
    enum Kind
    {
        Binary = 0,
        Unary = 1,
        Constant = 2,
        LValue = 3,
        Call = 4
    } kind;
    Type type;
    ASTExpr(int expressionKind, int sourceLine)
        : ASTNode(sourceLine), kind((Kind)expressionKind), type()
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
        Eq = 4,
        NEq = 5,
        Gt = 6,
        Lt = 7,
        Gte = 8,
        Lte = 9,
        And = 10,
        Or = 11,
        BitwiseAnd = 12,
        BitwiseOr = 13
    };
    ASTExpr *left, *right;
    Operator operatorKind;
    Type operandType;
    ASTBinExpr(ASTExpr *lhs, ASTExpr *rhs, int operatorKind)
        : ASTExpr(Binary, lhs->line), left(lhs), right(rhs), operatorKind((Operator)operatorKind),
          operandType()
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
          operatorKind((Operator)operatorKind), operandType()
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
        if (type.flags == 1)
            type.isUnsigned = true;
    }
};
struct SymbolTableEntry;
struct ASTLValExpr : ASTExpr
{
    enum LValKind
    {
        Identifier = 0,
        Array = 1,
        Member = 2
    };
    LValKind lvalKind;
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
        : ASTDecl(Variable, sourceLine), name(identifier), type(), initializer(initialization)
    {
        if (declaredType)
            type = *declaredType;
    }
    ASTVarDecl(int sourceLine, const Type *declaredType, const MLGameString &identifier)
        : ASTDecl(Variable, sourceLine), name(identifier), type(), initializer(0)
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
    int extra;
    ASTFuncDecl(int sourceLine, const MLGameString &identifier,
                const ASTNodeList<ASTVarDecl *> &formalParameters)
        : ASTDecl(FunctionSignature, sourceLine), name(identifier), parameters(formalParameters),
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
          body(functionBody), returnType()
    {
        if (resultType)
            returnType = *resultType;
    }
};
struct ASTStmt : ASTNode
{
    enum Kind
    {
        If = 0,
        Do = 1,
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
        : ASTStmt(If, test->line), condition(test), body(thenBody), otherwise(elseBody)
    {
    }
};
struct ASTDoStmt : ASTStmt
{
    ASTExpr *condition;
    ASTStmt *body;
    SymbolTableEntry *loop;
    ASTDoStmt(ASTExpr *test, ASTStmt *loopBody)
        : ASTStmt(Do, test->line), condition(test), body(loopBody)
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
        : ASTStmt(Assign, destination->line), left(destination), right(expression), type(),
          allowConstant(allow)
    {
    }
};
struct ASTBlockStmt : ASTStmt
{
    ASTNodeList<ASTStmt *> statements;
    ASTBlockStmt(const ASTNodeList<ASTStmt *> &bodyStatements, int sourceLine)
        : ASTStmt(Block, sourceLine), statements(bodyStatements)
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
struct ASTReturnStmt : ASTStmt
{
    ASTStmt *value;
    SymbolTableEntry *function;
    static MLGameString regName;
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
    SymbolTableEntry *entry;
};
struct ASTAsmStmt : ASTStmt
{
    MLGameString text;
    std::vector<AsmVariable> variables;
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
extern ASTModule *result;
template <class T> static inline T *node(void *p)
{
    return static_cast<T *>(p);
}

union ParserValue
{
    void *value;
    char *text;
    Type *type;
    ASTExpr *expr;
    ASTLValExpr *lval;
    ASTStmt *stmt;
    ASTDecl *decl;
    ASTVarDecl *var;
    ASTFuncDecl *func;
    ASTFunctionDecl *function;
    ASTFunCall *call;
    ASTNodeList<ASTExpr *> *exprs;
    ASTNodeList<ASTStmt *> *stmts;
    ASTNodeList<ASTVarDecl *> *vars;
    ASTNodeList<ASTFunctionDecl *> *functions;
    ASTNodeList<MLGameString> *imports;
};

// GCC 3.2's peep2_find_free_register keeps a TU-static search_ofs counter across functions.
// Two prior peep2 register splits align search_ofs with the original ScriptParser TU.
#ifndef VUC_SCRIPT_PARSER_FULL_UNIT
extern volatile int g_script_parser_peep2_0, g_script_parser_peep2_1;
void ScriptParserPeephole2PhaseAnchor()
{
    g_script_parser_peep2_0 = 10;
    g_script_parser_peep2_1 = 11;
}
#endif
