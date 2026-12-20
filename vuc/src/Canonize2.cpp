#include "CompilationStorage.h"
#include "IRKinds.h"
#include <iostream>
#include <cctype>
#include <cstdlib>
#ifdef REVCL_VUC_NATIVE_ABI
#include <limits>
#include <set>
#include "NativeNumeric.h"
#endif
#include "MLGameString.h"
#include "MLHashFunGameString.h"
#include "ASTNodeList.h"

#include "MLHashTable.h"

#include "IRFragments.h"
#include "IRTypes.h"
#include "IROperators.h"
#include "IRUnaryOperators.h"
#include "IRExpression.h"
#include "IRValueExpressions.h"
#include "IRUnaryExpression.h"
#include "IRBinaryExpression.h"
#include "IRConstantExpressions.h"

#include "IRStatement.h"
#include "IRModules.h"
#include "IRStatements.h"

typedef MLHashTable<MLGameString, MLGameString, MLHashFun<MLGameString>, 513> Env;

extern bool error;
extern "C" double __strtod_internal(const char *, char **, int);
extern "C" long __strtol_internal(const char *, char **, int, int);

static Env globalEnv;
static Env localEnv;
#ifdef REVCL_VUC_NATIVE_ABI
// Environments can contain symbolic aliases. Stop if malformed input
// introduces a cycle, rather than following the same chain indefinitely.
static bool ResolveLiteral(Env &environment, MLGameString &name)
{
    std::set<const char *> seen;
    while (MLGameString *value=environment.FindPtr(name)) {
        if (!seen.insert(name.c_str()).second) return false;
        name=*value;
    }
    return true;
}
#endif

bool IsFoldable(IR::Operator_Data *);
IR::Expr_Data *Canonize_Reduce(IR::Expr_Data *);
IR::Expr_Data *Canonize_Rotate(IR::Expr_Data *);
template <class T> static bool Canonize_TryReduceExpr(IR::Expr_Data *, T &);
template <class T> static bool ReduceBinOp(IR::Operator_Data *, const T &, const T &, T &);

inline bool IsCommutative(IR::Operator_Data *binaryOperator)
{
    if (binaryOperator->kind == IR::OpAdd)
        return true;
    if (binaryOperator->kind == IR::OpMultiply)
        return true;
    if (binaryOperator->kind == IR::OpEqual)
        return true;
    if (binaryOperator->kind == IR::OpNotEqual)
        return true;
    if (binaryOperator->kind == IR::OpLogicalAnd)
        return true;
    if (binaryOperator->kind == IR::OpLogicalOr)
        return true;
    if (binaryOperator->kind == IR::OpBitwiseAnd)
        return true;
    return binaryOperator->kind == IR::OpBitwiseOr;
}

static MLGameString ConcatenateBinOp(IR::Operator_Data *binaryOperator, const MLGameString &lhs,
                                     const MLGameString &rhs)
{
    const char *word = "";
    if (binaryOperator->kind == IR::OpAdd)
        word = "+";
    else if (binaryOperator->kind == IR::OpSubtract)
        word = "-";
    else if (binaryOperator->kind == IR::OpMultiply)
        word = "*";
    else if (binaryOperator->kind == IR::OpDivide)
        word = "/";
    else if (binaryOperator->kind == IR::OpEqual)
        word = "==";
    else if (binaryOperator->kind == IR::OpNotEqual)
        word = "!=";
    else if (binaryOperator->kind == IR::OpGreater)
        word = ">";
    else if (binaryOperator->kind == IR::OpLess)
        word = "<";
    else if (binaryOperator->kind == IR::OpGreaterEqual)
        word = ">=";
    else if (binaryOperator->kind == IR::OpLessEqual)
        word = "<=";
    else if (binaryOperator->kind == IR::OpLogicalAnd)
        word = "&&";
    else if (binaryOperator->kind == IR::OpLogicalOr)
        word = "||";
    else if (binaryOperator->kind == IR::OpBitwiseAnd)
        word = "&";
    else if (binaryOperator->kind == IR::OpBitwiseOr)
        word = "|";
    MLTempString temporary("(%s%s%s)", lhs.c_str(), word, rhs.c_str());
    return MLGameString(temporary);
}

struct LiteralCopy
{
    IR::Expr_Data *copy;
    LiteralCopy(const MLGameString &literal) : copy(VUC_OWN(new IR::ConstLit_Data(literal)))
    {
    }
    operator IR::Expr_Data *() const
    {
        return copy;
    }
};

static IR::Expr_Data *Canonize_FoldExpr(IR::Expr_Data *expr)
{
    if (expr->kind == IR::ExprConstant)
    {
        IR::ConstExpr_Data *wrapper = (IR::ConstExpr_Data *)expr;
        IR::Expr_Data *child = wrapper->expr;
        if (!__builtin_expect(child->kind == IR::ExprBinary || child->kind == IR::ExprLiteral, 0))
            goto illegal;
        if (child->kind == IR::ExprBinary)
        {
            IR::BinOp_Data *binary = (IR::BinOp_Data *)child;
            binary->left = Canonize_FoldExpr(binary->left);
            IR::Expr_Data *right = Canonize_FoldExpr(binary->right);
            binary->right = right;
            if (IsFoldable(binary->operation))
            {
                IR::Expr_Data *left = binary->left;
                if (left->kind == IR::ExprConstant)
                {
                    IR::Expr_Data *leftLiteral = ((IR::ConstExpr_Data *)left)->expr;
                    if (leftLiteral->kind == IR::ExprLiteral)
                    {
                        const MLGameString &leftText = ((IR::ConstLit_Data *)leftLiteral)->value;
                        if (right->kind == IR::ExprConstant)
                        {
                            IR::Expr_Data *rightLiteral = ((IR::ConstExpr_Data *)right)->expr;
                            if (rightLiteral->kind == IR::ExprLiteral)
                            {
                                const MLGameString &rightText =
                                    ((IR::ConstLit_Data *)rightLiteral)->value;
                                MLGameString text =
                                    ConcatenateBinOp(binary->operation, leftText, rightText);
                                IR::ConstLit_Data *copy = VUC_OWN(new IR::ConstLit_Data(text));
                                return VUC_OWN(new IR::ConstExpr_Data(
                                    ((IR::ConstExpr_Data *)right)->type, copy));
                            }
                        }
                    }
                }
            }
            return expr;
        }
        else
        {
            const MLGameString &name = ((IR::ConstLit_Data *)child)->value;
            LiteralCopy lit(name);
            child = lit;
            return VUC_OWN(new IR::ConstExpr_Data(wrapper->type, child));
        }
    }
illegal:
    error = true;
    std::cout << "illegal operand in const expr!";
    return expr;
}

bool IsFoldable(IR::Operator_Data *binaryOperator)
{
    bool found = false;
    if (binaryOperator->kind == IR::OpAdd)
        found = true;
    else if (binaryOperator->kind == IR::OpSubtract)
        found = true;
    else if (binaryOperator->kind == IR::OpMultiply)
        found = true;
    else if (binaryOperator->kind == IR::OpDivide)
        found = true;
    return found;
}

bool ConvVal(const MLGameString &string, float &value)
{
#ifdef REVCL_VUC_NATIVE_ABI
    return NativeNumeric::ParseFloat(string.c_str(), value);
#else
    value = __strtod_internal(string.c_str(), 0, 0);
    return true;
#endif
}
bool ConvVal(const MLGameString &string, int &value)
{
#ifdef REVCL_VUC_NATIVE_ABI
    return NativeNumeric::ParseInt(string.c_str(), value);
#else
    value = __strtol_internal(string.c_str(), 0, 10, 0);
    return true;
#endif
}
bool ConvVal(const MLGameString &string, unsigned &value)
{
#ifdef REVCL_VUC_NATIVE_ABI
    return NativeNumeric::ParseUInt(string.c_str(), value);
#else
    value = __strtol_internal(string.c_str(), 0, 10, 0);
    return true;
#endif
}

IR::Expr_Data *Canonize_Reduce(IR::Expr_Data *expr)
{
    using namespace IR;
    if (expr->kind == IR::ExprConstant)
    {
        ConstExpr_Data *constantExpr = static_cast<ConstExpr_Data *>(expr);
        if (constantExpr->expr->kind == IR::ExprUnary)
        {
            UnOp_Data *unaryExpr = static_cast<UnOp_Data *>(constantExpr->expr);
            Expr_Data *child = Canonize_FoldExpr(unaryExpr->expr);
            return VUC_OWN(new UnOp_Data(unaryExpr->operation, child));
        }
        return Canonize_FoldExpr(expr);
    }
    else if (expr->kind == IR::ExprBinary)
    {
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(expr);
        binaryExpr->left = Canonize_Reduce(binaryExpr->left);
        binaryExpr->right = Canonize_Reduce(binaryExpr->right);
        if (binaryExpr->left->kind == IR::ExprConstant && IsCommutative(binaryExpr->operation))
        {
            Expr_Data *left = binaryExpr->left;
            binaryExpr->left = binaryExpr->right;
            binaryExpr->right = left;
        }
        return expr;
    }
    else if (expr->kind == IR::ExprUnary)
    {
        UnOp_Data *unaryExpr = static_cast<UnOp_Data *>(expr);
        Expr_Data *child = Canonize_Reduce(unaryExpr->expr);
        return VUC_OWN(new UnOp_Data(unaryExpr->operation, child));
    }
    else if (expr->kind == IR::ExprMemory)
    {
        Mem_Data *memoryExpr = static_cast<Mem_Data *>(expr);
        memoryExpr->address = Canonize_Reduce(memoryExpr->address);
    }
    else if (expr->kind == IR::ExprCall)
    {
        FunCall_Data *functionCall = static_cast<FunCall_Data *>(expr);
        ASTNodeList<Expr_Data *> &args = functionCall->args;
        for (int i = 0; i < args.Size(); ++i)
            args[i] = Canonize_Reduce(args[i]);
        return expr;
    }
    else if (expr->kind == IR::ExprIndexedRegister)
    {
        IndReg_Data *indexedRegister = static_cast<IndReg_Data *>(expr);
        if (indexedRegister->index->kind == IR::ExprConstant)
        {
            ConstExpr_Data *constantExpr = static_cast<ConstExpr_Data *>(indexedRegister->index);
            const MLGameString &name = indexedRegister->name;
            Type_Data *const &channels = indexedRegister->type;
            if (constantExpr->type->kind == IR::TypeUInt)
            {
                unsigned index;
                ConstExpr_Data *copy = VUC_OWN(new ConstExpr_Data(*constantExpr));
                if (Canonize_TryReduceExpr(copy, index))
                {
#ifdef REVCL_VUC_NATIVE_ABI
                    if (indexedRegister->arrayLength && (index >= indexedRegister->arrayLength)) {
                        error = true;
                        std::cout << "Error: Fixed array index out of bounds." << std::endl;
                        return VUC_OWN(new Reg_Data(MLGameString("invalid_index", false), indexedRegister->type));
                    }
#endif
                    MLGameString text(MLTempString("%s[%d]", name.c_str(), index));
                    return VUC_OWN(new Reg_Data(text, indexedRegister->type));
                }
            }
            else if (constantExpr->type->kind == IR::TypeInt)
            {
                int index;
                ConstExpr_Data *copy = VUC_OWN(new ConstExpr_Data(*constantExpr));
                if (Canonize_TryReduceExpr(copy, index))
                {
#ifdef REVCL_VUC_NATIVE_ABI
                    if (indexedRegister->arrayLength && (index < 0 || static_cast<unsigned>(index) >= indexedRegister->arrayLength)) {
                        error = true;
                        std::cout << "Error: Fixed array index out of bounds." << std::endl;
                        return VUC_OWN(new Reg_Data(MLGameString("invalid_index", false), indexedRegister->type));
                    }
#endif
                    MLGameString text(MLTempString("%s[%d]", name.c_str(), index));
                    return VUC_OWN(new Reg_Data(text, indexedRegister->type));
                }
            }
            const char *registerName = name.c_str();
            error = true;
            std::cout << "Unable to determine register index for var \x27";
            std::cout << registerName
                      << "\x27 are you using a param or imported global as index?\n";
            MLGameString text(MLTempString("%s[???]", name.c_str()));
            return VUC_OWN(new Reg_Data(text, channels));
        }
    }
    return expr;
}

IR::Expr_Data *Canonize_Rotate(IR::Expr_Data *expr)
{
    using namespace IR;
    if (__builtin_expect(expr->kind == IR::ExprBinary, 0))
    {
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(expr);
        Expr_Data *&left = binaryExpr->left;
        Expr_Data *&right = binaryExpr->right;
        left = Canonize_Rotate(left);
        right = Canonize_Rotate(right);
        if (left->kind == IR::ExprBinary)
        {
            BinOp_Data *child = static_cast<BinOp_Data *>(left);
            if (child->operation->kind == IR::OpAdd &&
                static_cast<Add_Data *>(child->operation)->type->kind == IR::TypeInt &&
                child->right->kind == IR::ExprConstant)
            {
                ConstExpr_Data *constant = static_cast<ConstExpr_Data *>(child->right);
                Type_Data *outerType = VUC_OWN(new Int_Data);
                Add_Data *outer = VUC_OWN(new Add_Data(outerType));
                Type_Data *innerType = VUC_OWN(new Int_Data);
                Add_Data *inner = VUC_OWN(new Add_Data(innerType));
                Expr_Data *combined = VUC_OWN(new BinOp_Data(inner, child->left, right));
                Expr_Data *copy = VUC_OWN(new ConstExpr_Data(*constant));
                return VUC_OWN(new BinOp_Data(outer, combined, copy));
            }
        }
        if (left->kind == IR::ExprBinary)
        {
            BinOp_Data *child = static_cast<BinOp_Data *>(left);
            if (child->operation->kind == IR::OpAdd &&
                static_cast<Add_Data *>(child->operation)->type->kind == IR::TypeUInt &&
                child->right->kind == IR::ExprConstant)
            {
                ConstExpr_Data *constant = static_cast<ConstExpr_Data *>(child->right);
                Type_Data *outerType = VUC_OWN(new UInt_Data);
                Add_Data *outer = VUC_OWN(new Add_Data(outerType));
                Type_Data *innerType = VUC_OWN(new UInt_Data);
                Add_Data *inner = VUC_OWN(new Add_Data(innerType));
                Expr_Data *combined = VUC_OWN(new BinOp_Data(inner, child->left, right));
                Expr_Data *copy = VUC_OWN(new ConstExpr_Data(*constant));
                return VUC_OWN(new BinOp_Data(outer, combined, copy));
            }
        }
        if (right->kind == IR::ExprBinary)
        {
            BinOp_Data *child = static_cast<BinOp_Data *>(right);
            if (child->operation->kind == IR::OpAdd &&
                static_cast<Add_Data *>(child->operation)->type->kind == IR::TypeInt &&
                child->right->kind == IR::ExprConstant)
            {
                ConstExpr_Data *constant = static_cast<ConstExpr_Data *>(child->right);
                Type_Data *outerType = VUC_OWN(new Int_Data);
                Add_Data *outer = VUC_OWN(new Add_Data(outerType));
                Type_Data *innerType = VUC_OWN(new Int_Data);
                Add_Data *inner = VUC_OWN(new Add_Data(innerType));
                Expr_Data *combined = VUC_OWN(new BinOp_Data(inner, child->left, left));
                Expr_Data *copy = VUC_OWN(new ConstExpr_Data(*constant));
                return VUC_OWN(new BinOp_Data(outer, combined, copy));
            }
        }
        if (right->kind == IR::ExprBinary)
        {
            BinOp_Data *child = static_cast<BinOp_Data *>(right);
            if (child->operation->kind == IR::OpAdd &&
                static_cast<Add_Data *>(child->operation)->type->kind == IR::TypeUInt &&
                child->right->kind == IR::ExprConstant)
            {
                ConstExpr_Data *constant = static_cast<ConstExpr_Data *>(child->right);
                Type_Data *outerType = VUC_OWN(new UInt_Data);
                Add_Data *outer = VUC_OWN(new Add_Data(outerType));
                Type_Data *innerType = VUC_OWN(new UInt_Data);
                Add_Data *inner = VUC_OWN(new Add_Data(innerType));
                Expr_Data *combined = VUC_OWN(new BinOp_Data(inner, child->left, left));
                Expr_Data *copy = VUC_OWN(new ConstExpr_Data(*constant));
                return VUC_OWN(new BinOp_Data(outer, combined, copy));
            }
        }
    }
    else if (expr->kind == IR::ExprUnary)
    {
        UnOp_Data *unaryExpr = static_cast<UnOp_Data *>(expr);
        Expr_Data *child = Canonize_Rotate(unaryExpr->expr);
        return VUC_OWN(new UnOp_Data(unaryExpr->operation, child));
    }
    else if (expr->kind == IR::ExprMemory)
    {
        Mem_Data *memoryExpr = static_cast<Mem_Data *>(expr);
        memoryExpr->address = Canonize_Rotate(memoryExpr->address);
    }
    else if (expr->kind == IR::ExprCall)
    {
        FunCall_Data *functionCall = static_cast<FunCall_Data *>(expr);
        ASTNodeList<Expr_Data *> &args = functionCall->args;
        for (int i = 0; i < args.Size(); ++i)
            args[i] = Canonize_Rotate(args[i]);
    }
    return expr;
}

static void Canonize_Reduce(IR::Stmt_Data *stmt)
{
#ifdef REVCL_VUC_NATIVE_ABI
    // Translation represents an empty block as a null statement.
    if (!stmt) return;
#endif
    using namespace IR;
    if (stmt->kind == IR::StmtIf)
    {
        If_Data *conditional = static_cast<If_Data *>(stmt);
        conditional->condition = Canonize_Rotate(Canonize_Reduce(conditional->condition));
        Canonize_Reduce(conditional->body);
        if (conditional->otherwise)
            Canonize_Reduce(conditional->otherwise);
    }
    else if (stmt->kind == IR::StmtDo)
    {
        Do_Data *doLoop = static_cast<Do_Data *>(stmt);
        Canonize_Reduce(doLoop->body);
        doLoop->condition = Canonize_Rotate(Canonize_Reduce(doLoop->condition));
    }
    else if (stmt->kind == IR::StmtFor)
    {
        For_Data *forLoop = static_cast<For_Data *>(stmt);
        if (forLoop->initial)
            Canonize_Reduce(forLoop->initial);
        if (forLoop->condition)
            forLoop->condition = Canonize_Rotate(Canonize_Reduce(forLoop->condition));
        Canonize_Reduce(forLoop->body);
        if (forLoop->step)
            Canonize_Reduce(forLoop->step);
    }
    else if (__builtin_expect(stmt->kind == IR::StmtAssign, 0))
    {
        Assign_Data *assignment = static_cast<Assign_Data *>(stmt);
        Expr_Data *&lhs = assignment->left;
        Expr_Data *&rhs = assignment->right;
        if (lhs->kind == IR::ExprConstant)
        {
            Expr_Data *child = static_cast<ConstExpr_Data *>(lhs)->expr;
            if (child->kind == IR::ExprLiteral)
            {
                const MLGameString &name = static_cast<ConstLit_Data *>(child)->value;
                int value;
                if (Canonize_TryReduceExpr(rhs, value))
                {
                    MLGameString text(MLTempString("%d", value));
                    Env::Node *node =
                        new Env::Node(name, MLHashFun<MLGameString>().Hash(name), text);
                    unsigned index = node->hash % 513;
                    node->next = localEnv.heads[index];
                    localEnv.heads[index] = node;
                }
            }
        }
        rhs = Canonize_Rotate(Canonize_Reduce(rhs));
        lhs = Canonize_Rotate(Canonize_Reduce(lhs));
    }
    else if (stmt->kind == IR::StmtCall)
    {
        FunCallStmt_Data *callStatement = static_cast<FunCallStmt_Data *>(stmt);
        ASTNodeList<Expr_Data *> &args = callStatement->args;
        for (int i = 0; i < args.length; ++i)
        {
            Expr_Data *&entry = args.entries[i];
            entry = Canonize_Rotate(Canonize_Reduce(entry));
        }
    }
    else if (stmt->kind == IR::StmtJump)
    {
        return;
    }
    else if (stmt->kind == IR::StmtSequence)
    {
#ifdef REVCL_VUC_NATIVE_ABI
        // The translator emits a left-deep sequence for flat blocks. Visit
        // its leaves in source order without growing the machine stack.
        std::vector<Stmt_Data *> pending;
        pending.push_back(stmt);
        while (!pending.empty()) {
            Stmt_Data *item = pending.back();
            pending.pop_back();
            if (!item) continue;
            if (item->kind == IR::StmtSequence) {
                Seq_Data *sequence = static_cast<Seq_Data *>(item);
                pending.push_back(sequence->second);
                pending.push_back(sequence->first);
            } else Canonize_Reduce(item);
        }
#else
        Seq_Data *sequence = static_cast<Seq_Data *>(stmt);
        Canonize_Reduce(sequence->first);
        Canonize_Reduce(sequence->second);
#endif
    }
}

static void Canonize_Reduce(IR::Fragment_Data *fragment)
{
    if (fragment->kind == IR::FragmentFunction)
    {
        IR::FragFunction_Data *functionFragment = static_cast<IR::FragFunction_Data *>(fragment);
        if (functionFragment->body)
        {
            localEnv.clear();
            Canonize_Reduce(functionFragment->body);
        }
    }
    else if (fragment->kind == IR::FragmentConstant)
    {
        IR::FragConstant_Data *constantFragment = static_cast<IR::FragConstant_Data *>(fragment);
        const MLGameString &name = constantFragment->name;
        const MLGameString &value = constantFragment->value;
        Env::Node *node = new Env::Node(name, MLHashFun<MLGameString>().Hash(name), value);
        unsigned index = node->hash % 513;
        node->next = globalEnv.heads[index];
        globalEnv.heads[index] = node;
    }
}

void Canonize2_Reduce(IR::Module_Data *module)
{
    if (module->kind)
        return;
    ASTNodeList<IR::Fragment_Data *> &fragments =
        static_cast<IR::OrdModule_Data *>(module)->fragments;
    globalEnv.clear();
    for (int i = 0; i < fragments.length; ++i)
        Canonize_Reduce(fragments.entries[i]);
}

template <class T> static bool Canonize_TryReduceExpr(IR::Expr_Data *expr, T &out)
{
    switch (expr->kind)
    {
    case IR::ExprBinary:
    {
        T left = 0, right = 0;
        T accepted = 0;
        if (Canonize_TryReduceExpr(static_cast<IR::BinOp_Data *>(expr)->left, left) &&
            Canonize_TryReduceExpr(static_cast<IR::BinOp_Data *>(expr)->right, right) &&
            ReduceBinOp(static_cast<IR::BinOp_Data *>(expr)->operation, left, right, out))
            accepted = 1;
        return accepted & 1;
    }
    case IR::ExprConstant:
    {
        IR::Expr_Data *child = static_cast<IR::ConstExpr_Data *>(expr)->expr;
        if (child->kind != IR::ExprLiteral)
            return Canonize_TryReduceExpr(child, out);
        MLGameString name(static_cast<IR::ConstLit_Data *>(child)->value);
#ifdef REVCL_VUC_NATIVE_ABI
        if (!ResolveLiteral(localEnv,name) || !ResolveLiteral(globalEnv,name)) return false;
#else
        for (;;)
        {
            MLGameString *value = localEnv.FindPtr(name);
            if (!value)
                break;
            name = *value;
        }
        for (;;)
        {
            MLGameString *value = globalEnv.FindPtr(name);
            if (!value)
                break;
            name = *value;
        }
#endif
#ifdef REVCL_VUC_NATIVE_ABI
        if (ConvVal(name, out)) return true;
#else
        if (std::isdigit(name.c_str()[0]))
        {
            out = (T)__strtol_internal(name.c_str(), 0, 10, 0);
            return true;
        }
#endif
        break;
    }
    }
    return false;
}

template <class T>
static bool ReduceBinOp(IR::Operator_Data *binaryOperator, const T &lhs, const T &rhs, T &out)
{
    unsigned operation = binaryOperator->kind;
#ifdef REVCL_VUC_NATIVE_ABI
    if (operation == IR::OpDivide && (rhs == 0 ||
        (std::numeric_limits<T>::is_signed && lhs == std::numeric_limits<T>::min() && rhs == static_cast<T>(-1)))) {
        error=true;
        std::cout << "Error: Invalid constant integer division." << std::endl;
        return false;
    }
    if (std::numeric_limits<T>::is_signed && (operation == IR::OpAdd || operation == IR::OpSubtract || operation == IR::OpMultiply)) {
        const long long left=lhs, right=rhs;
        const long long value=operation==IR::OpAdd ? left+right : operation==IR::OpSubtract ? left-right : left*right;
        if (value < std::numeric_limits<T>::min() || value > std::numeric_limits<T>::max()) {
            error=true;
            std::cout << "Error: Constant integer arithmetic overflow." << std::endl;
            return false;
        }
        out=static_cast<T>(value);
        return true;
    }
#endif
    if (operation == IR::OpAdd)
        out = lhs + rhs;
    else if (operation == IR::OpSubtract)
        out = lhs - rhs;
    else if (operation == IR::OpMultiply)
        out = lhs * rhs;
    else if (__builtin_expect(operation == IR::OpDivide, 0))
        out = lhs / rhs;
    else if (operation == IR::OpEqual)
        out = lhs == rhs;
    else if (operation == IR::OpNotEqual)
        out = lhs != rhs;
    else if (operation == IR::OpGreater)
        out = lhs > rhs;
    else if (operation == IR::OpLess)
        out = lhs < rhs;
    else if (operation == IR::OpGreaterEqual)
        out = lhs >= rhs;
    else if (operation == IR::OpLessEqual)
        out = lhs <= rhs;
    else if (operation == IR::OpLogicalAnd)
        out = lhs && rhs;
    else if (operation == IR::OpLogicalOr)
        out = lhs || rhs;
    else if (operation == IR::OpBitwiseAnd)
        out = lhs & rhs;
    else if (operation == IR::OpBitwiseOr)
        out = lhs | rhs;
    else
        return true;
    return true;
}

template <class Key, class Value, class Hasher, int Buckets>
Value *MLHashTable<Key, Value, Hasher, Buckets>::FindPtr(const Key &key)
{
    unsigned hash = Hasher().Hash(key);
    Node *node = heads[hash % Buckets];
    while (node)
    {
        if (node->hash == hash && Hasher().IsEqual(node->key, key))
            return &node->value;
        node = node->next;
    }
    return 0;
}
