#include "AST.h"
#include "TypeFlags.h"
// Consolidated VUC Semant.cpp translation unit.
#include "MLGameString.h"
#include <vector>
#include <cstring>
#include <iostream>

#include "Type.h"
#include "ASTNode.h"

#include "SymbolTableEntry.h"

#include "MatchStack.h"

#include "ASTNodeList.h"

extern bool error;
extern char *currFileName;
extern const char *typeNames[];

Type Check(ASTExpr *);
Type Check(ASTLValExpr *);
void Check(ASTStmt *);
void Check(ASTDecl *);
template <class T> void Check(ASTNodeList<T> &);

static inline const char *ChannelSuffix(const Type &type)
{
    unsigned mask = type.flags & TypeComponents;
    if (mask == TypeComponents)
        return "";
    MLTempString suffix(mask ? "." : "");
    suffix += MLTempString(type.flags & TypeComponentX ? "x" : "");
    suffix += MLTempString(type.flags & TypeComponentY ? "y" : "");
    suffix += MLTempString(type.flags & TypeComponentZ ? "z" : "");
    suffix += MLTempString(type.flags & TypeComponentW ? "w" : "");
    return suffix.text;
}

inline __attribute__((always_inline)) std::ostream &operator<<(std::ostream &out, Type type)
{
    // Original static-local symbol spelling is retained for ELF identity.
    static const char *tn[] = {"error", "int", "bool", "float", "float4", "function", "void"};
    bool array = (type.flags >> TypeArrayShift) & 1;
    unsigned base = type.flags & ~static_cast<unsigned>(TypeComponents | TypeArrayFlag);
    if (array)
    {
        const char *suffix = ChannelSuffix(type);
        return out << (type.isConstant ? "const " : "") << tn[base] << "[" << (int)type.arrayLength
                   << "]" << suffix;
    }
    const char *suffix = ChannelSuffix(type);
    return out << (type.isConstant ? "const " : "") << tn[base] << suffix;
}

static inline std::ostream &ErrorPrefix()
{
    error = true;
    std::cout << currFileName;
    return std::cout << "(" << matchStack.Last()->line;
}

static inline __attribute__((always_inline)) Type CheckEqual(const Type &actual,
                                                             const Type &expected)
{
    if (actual.flags != expected.flags)
        ErrorPrefix() << "): type '" << actual << "' must be equal to '" << expected << "'"
                      << std::endl;
    return actual;
}

static inline __attribute__((always_inline)) const char *BinaryOperatorName(unsigned operatorKind)
{
    const char *names[14] = {"+", "-",  "*",  "/",   "==", "!=", ">",
                             "<", ">=", "<=", "and", "or", 0,    0};
    return names[operatorKind];
}
enum BinaryClass
{
    BinaryArithmetic = 0,
    BinaryComparison = 1,
    BinaryLogical = 2
};
static inline __attribute__((always_inline)) int BinaryOperatorClass(unsigned operatorKind)
{
    int classes[14] = {BinaryArithmetic, BinaryArithmetic, BinaryArithmetic, BinaryArithmetic,
                       BinaryComparison, BinaryComparison, BinaryComparison, BinaryComparison,
                       BinaryComparison, BinaryComparison, BinaryLogical,    BinaryLogical,
                       BinaryArithmetic, BinaryArithmetic};
    return classes[operatorKind];
}
static inline __attribute__((always_inline)) void InvalidBinary(unsigned operatorKind,
                                                                const Type &type)
{
    const char *name = BinaryOperatorName(operatorKind);
    ErrorPrefix() << "): the operator '" << name << "' is not defined for operands of type '"
                  << type << "'" << std::endl;
}

template <class T> inline T Min(T first, T second)
{
    return first > second ? second : first;
}
void CheckActualParamList(const ASTNodeList<ASTExpr *> &args, const std::vector<Type> &params,
                          const MLGameString &name)
{
    if (args.Size() > (int)params.size())
        ErrorPrefix() << "): Too many actual parameters(" << args.Size() << ") to function "
                      << name.c_str() << " wants (" << params.size() << ")" << std::endl;
    else if (args.Size() < (int)params.size())
        ErrorPrefix() << "): Too few actual parameters(" << args.Size() << ") to function "
                      << name.c_str() << " wants (" << params.size() << ")" << std::endl;
    for (int i = 0; i < Min((int)params.size(), args.Size()); ++i)
    {
        CheckEqual(Check(args[i]), params[i]);
    }
}

Type Check(ASTFunCall *call)
{
    Check(call->callee);
    Check(call->args);
    CheckActualParamList(call->args, call->callee->entry->params, call->callee->entry->name);
    return call->callee->entry->type;
}

static inline __attribute__((always_inline)) void CheckBlockStmt(ASTStmt *node)
{
    ScopedNode scope(node);
    Check(static_cast<ASTBlockStmt *>(node)->statements);
}
static inline __attribute__((always_inline)) void CheckReturnStmt(ASTStmt *node)
{
    ScopedNode scope(node);
    Check(static_cast<ASTReturnStmt *>(node)->value);
}
static inline __attribute__((always_inline)) void CheckBreakStmt(ASTStmt *node)
{
    ScopedNode scope(node);
}

void Check(ASTStmt *node)
{
    if (!node)
        return;
    switch (node->kind)
    {
    case ASTStmt::Invalid:
        return;
    case ASTStmt::IfStmt:
    {
        ScopedNode scope(node);
        ASTIfStmt *conditional = static_cast<ASTIfStmt *>(node);
        Check(conditional->condition);
        Check(conditional->body);
        if (conditional->otherwise)
            Check(conditional->otherwise);
        break;
    }
    case ASTStmt::DoStmt:
    {
        ScopedNode scope(node);
        ASTDoStmt *doLoop = static_cast<ASTDoStmt *>(node);
        Check(doLoop->condition);
        Check(doLoop->body);
        break;
    }
    case ASTStmt::For:
    {
        ScopedNode scope(node);
        ASTForStmt *forLoop = static_cast<ASTForStmt *>(node);
        Check(forLoop->initial);
        Check(forLoop->condition);
        Check(forLoop->step);
        Check(forLoop->body);
        break;
    }
    case ASTStmt::Assign:
    {
        ScopedNode scope(node);
        ASTAssignStmt *assignment = static_cast<ASTAssignStmt *>(node);
        Type result(Type::Uninitialized);
        Type left = Check(assignment->left);
        Type right = Check(assignment->right);
#ifdef REVCL_VUC_NATIVE_ABI
        // The array-copy macro uses the destination count. Reject copies
        // that would read beyond a statically known source array.
        if ((left.flags & TypeArrayFlag) && (right.flags & TypeArrayFlag) &&
            left.arrayLength && right.arrayLength && right.arrayLength < left.arrayLength)
            ErrorPrefix() << "): source array is shorter than destination array" << std::endl;
#endif
        if (!left.IsAssignable(right, assignment->allowConstant))
            ErrorPrefix() << "): variables of type '" << left
                          << "' cannot be assigned the value of '" << right << "'" << std::endl;
        result.Merge(left, right);
        assignment->type = result;
        break;
    }
    case ASTStmt::Block:
        CheckBlockStmt(node);
        break;
    case ASTStmt::Call:
    {
        ScopedNode scope(node);
        ASTFunCall *call = static_cast<ASTFunCallStmt *>(node)->call;
        CheckEqual(Check(call), Type(ASTTypeFunction));
        break;
    }
    case ASTStmt::Declaration:
    {
        ScopedNode scope(node);
        Check(static_cast<ASTVarDeclStmt *>(node)->decl);
        break;
    }
    case ASTStmt::Return:
        CheckReturnStmt(node);
        break;
    case ASTStmt::Break:
        CheckBreakStmt(node);
        break;
    }
}

Type Check(ASTExpr *node)
{
    if (node)
        switch (node->kind)
        {
        case ASTExpr::Invalid:
            break;
        case ASTExpr::Binary:
        {
            ScopedNode scope(node);
            ASTBinExpr *binaryExpr = static_cast<ASTBinExpr *>(node);
            Type left = Check(binaryExpr->left);
            Type right = Check(binaryExpr->right);
            if (static_cast<unsigned>(binaryExpr->operatorKind) <=
                    static_cast<unsigned>(ASTBinExpr::Sub) &&
                (left.flags & TypeArrayFlag) && right.flags == ASTTypeInt)
            {
                binaryExpr->operandType = left;
                return node->type = left;
            }
            CheckEqual(left, right);
            switch (BinaryOperatorClass(binaryExpr->operatorKind))
            {
            case BinaryComparison:
                if (left.flags & ASTTypeFloat4)
                    if (!(left.flags & TypeArrayFlag))
                        InvalidBinary(binaryExpr->operatorKind, left);
                binaryExpr->operandType = left;
                node->type = Type(ASTTypeBool);
                node->type.isConstant = left.isConstant && right.isConstant;
                return node->type;
            case BinaryLogical:
                if ((left.flags & TypeArrayFlag) || (right.flags & TypeArrayFlag))
                    InvalidBinary(binaryExpr->operatorKind, left);
                CheckEqual(left, Type(ASTTypeBool));
                binaryExpr->operandType = Type(ASTTypeBool);
                return node->type = Type(ASTTypeBool);
            case BinaryArithmetic:
                if ((left.flags & TypeArrayFlag) || (right.flags & TypeArrayFlag))
                    InvalidBinary(binaryExpr->operatorKind, left);
                if (left.flags == ASTTypeBool)
                    InvalidBinary(binaryExpr->operatorKind, left);
                if (binaryExpr->operatorKind == ASTBinExpr::Div && (left.flags & ASTTypeFloat4))
                    ErrorPrefix()
                        << "): the operator '/' is not defined for operands of type 'float4'."
                        << std::endl;
                binaryExpr->operandType = Type(left, right);
                return node->type = binaryExpr->operandType;
            }
            break;
        }
        case ASTExpr::Unary:
        {
            ScopedNode scope(node);
            ASTUnExpr *unaryExpr = static_cast<ASTUnExpr *>(node);
            Type operand = Check(unaryExpr->operand);
            switch (unaryExpr->operatorKind)
            {
            case ASTUnExpr::Not:
                CheckEqual(operand, Type(ASTTypeBool));
                node->type = operand;
                return unaryExpr->operandType = operand;
            case ASTUnExpr::Negate:
                if (operand.flags == ASTTypeBool)
                    ErrorPrefix() << "): unary '-' is not defined for operands of type '" << operand
                                  << "'" << std::endl;
                unaryExpr->operandType = operand;
                return node->type = operand;
            case ASTUnExpr::ToInt:
                if (operand.flags - ASTTypeBool > ASTTypeFloat - ASTTypeBool)
                    ErrorPrefix() << "): the operator 'int()' is not defined for operands of type '"
                                  << operand << "'" << std::endl;
                unaryExpr->operandType = operand;
                return node->type = Type(ASTTypeInt);
            case ASTUnExpr::ToFloat4:
                unaryExpr->operandType = Type(ASTTypeFloat);
                CheckEqual(operand, Type(ASTTypeFloat));
                return node->type = Type(ASTTypeFloat4);
            case ASTUnExpr::ToFloat:
                unaryExpr->operandType = Type(ASTTypeFloat);
                unaryExpr->operandType.componentBits = TypeComponentX;
                CheckEqual(operand, Type(ASTTypeInt));
                return node->type = unaryExpr->operandType;
            }
            break;
        }
        case ASTExpr::Constant:
        {
            ScopedNode scope(node);
            return node->type;
        }
        case ASTExpr::LValue:
        {
            ScopedNode scope(node);
            return node->type = Check(static_cast<ASTLValExpr *>(node));
        }
        case ASTExpr::Call:
        {
            ScopedNode scope(node);
            ASTFunCallExpr *callExpr = static_cast<ASTFunCallExpr *>(node);
            Check(callExpr->call);
            return node->type = callExpr->call->callee->entry->returnType;
        }
        }
    return Type(ASTTypeError);
}

Type Check(ASTLValExpr *node)
{
    if (node)
        switch (node->lvalKind)
        {
        case ASTLValExpr::Identifier:
        {
            ScopedNode scope(node);
            node->type = node->entry->type;
            return node->type;
        }
        case ASTLValExpr::Array:
        {
            ScopedNode scope(node);
            ASTLValArrayExpr *arrayExpr = static_cast<ASTLValArrayExpr *>(node);
            Type base = Check(arrayExpr->base);
            CheckEqual(base, Type(base.flags | TypeArrayFlag));
            CheckEqual(Check(arrayExpr->index), Type(ASTTypeInt));
            if (base.arrayLength && !arrayExpr->index->type.isConstant)
                ErrorPrefix() << "): the indexing expression of a fixed length array must be a "
                                 "compile time constant (all terms constants)"
                              << std::endl;
            node->type = base;
            node->type.flags &= ~static_cast<unsigned>(TypeArrayFlag);
            return node->type;
        }
        case ASTLValExpr::Member:
        {
            ScopedNode scope(node);
            ASTLValMemExpr *memberExpr = static_cast<ASTLValMemExpr *>(node);
            Type base = Check(memberExpr->base);
            if (base.flags & ASTTypeFloat4)
            {
                memberExpr->member->entry->type.unsizedArray = base.unsizedArray;
                node->type = memberExpr->member->entry->type;
                return node->type;
            }
        }
        case ASTLValExpr::InvalidLValue:
        default:
            break;
        }
    return Type(ASTTypeError);
}

static inline void AddFormalTypes(ASTFuncDecl *decl)
{
    ASTNodeList<ASTVarDecl *> &parameters = decl->parameters;
    std::vector<Type> &params = decl->entry->params;
    for (int i = 0; i < parameters.Size(); ++i)
        params.push_back(parameters[i]->entry->type);
}

template <class T> void Check(ASTNodeList<T> &list)
{
    for (int i = 0; i < list.length; ++i)
        Check(list.entries[i]);
}

void Check(ASTDecl *node)
{
    if (!node)
        return;
    switch (node->kind)
    {
    case ASTDecl::Invalid:
        return;
    case ASTDecl::Variable:
    {
        ScopedNode scope(node);
        ASTVarDecl *decl = static_cast<ASTVarDecl *>(node);
        if (__builtin_expect((decl->type.flags & 3) == 3, 1))
            decl->type.componentBits = TypeComponentX;
        decl->entry->type = decl->type;
        if (decl->initializer)
            Check(decl->initializer);
        break;
    }
    case ASTDecl::ArrayVariable:
    {
        ScopedNode scope(node);
        ASTArrayVarDecl *decl = static_cast<ASTArrayVarDecl *>(node);
        decl->entry->type = decl->type;
        if (decl->initializer)
            Check(decl->initializer);
        break;
    }
    case ASTDecl::FunctionSignature:
    {
        ScopedNode scope(node);
        ASTFuncDecl *decl = static_cast<ASTFuncDecl *>(node);
        decl->entry->type = Type(ASTTypeFunction);
        ASTNodeList<ASTVarDecl *> &parameters = decl->parameters;
        Check(parameters);
        for (int i = 0; i < parameters.Size(); ++i)
            parameters[i]->entry->type.isParameter = true;
        AddFormalTypes(decl);
        break;
    }
    case ASTDecl::Function:
    {
        ScopedNode scope(node);
        ASTFunctionDecl *decl = static_cast<ASTFunctionDecl *>(node);
        Check(decl->signature);
        decl->signature->entry->type = Type(ASTTypeFunction);
        decl->signature->entry->returnType = decl->returnType;
        decl->signature->result->type = decl->returnType;
        decl->signature->result->type.isParameter = true;
        Check(decl->body);
    }
        return;
    }
}

void Semant_Check(ASTModule *module)
{
    Check(module->constants);
    Check(module->functions);
}
