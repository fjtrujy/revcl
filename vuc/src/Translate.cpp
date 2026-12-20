#include "CompilationStorage.h"
#include "AST.h"
#ifdef REVCL_VUC_NATIVE_ABI
#include "NativeNumeric.h"
extern bool error;
#endif
#include "TypeFlags.h"
#include "IRKinds.h"
#include <iostream>
// Translate AST fragments, parameters, statements and expressions into IR.
#include <cstdlib>
extern "C" double __strtod_internal(const char *, char **, int);
#include "MLGameString.h"
#include <vector>
#include <cstring>
#include "Type.h"

#include "ASTNode.h"

#include "SymbolTableEntry.h"

#include "MatchStack.h"

#include "ASTNodeList.h"

struct ASTStmt;

#include "IRTypes.h"
#include "IROperators.h"
#include "IRExpression.h"
#include "IRBinaryExpression.h"
#include "IRUnaryOperators.h"
#include "IRExpressions.h"
#include "IRCallInfo.h"
#include "IRStatement.h"
#include "IRFragment.h"
#include "IRModule.h"
#include "IRStatements.h"
namespace IR
{

static inline __attribute__((always_inline)) Stmt_Data *
MakeDo(const int &line, Expr_Data *condition, Stmt_Data *body, const MLGameString &label)
{
    return VUC_OWN(new Do_Data(condition, body, label, line));
}
static inline __attribute__((always_inline)) Stmt_Data *MakeFor(const int &line, Stmt_Data *initial,
                                                                Expr_Data *condition,
                                                                Stmt_Data *step, Stmt_Data *body,
                                                                const MLGameString &label)
{
    return VUC_OWN(new For_Data(initial, condition, step, body, label, line));
}
static inline __attribute__((always_inline)) Stmt_Data *
MakeIf(const int &line, Expr_Data *condition, Stmt_Data *body, Stmt_Data *otherwise)
{
    return VUC_OWN(new If_Data(condition, body, otherwise, line));
}
static inline __attribute__((always_inline)) Stmt_Data *MakeAssign(const int &line, Expr_Data *left,
                                                                   Expr_Data *right)
{
    return VUC_OWN(new Assign_Data(left, right, line));
}
static inline __attribute__((always_inline)) Stmt_Data *
MakeFunCallStmt(const int &line, const MLGameString &name, const ASTNodeList<Expr_Data *> &args,
                const FunCallInfo &info)
{
    return VUC_OWN(new FunCallStmt_Data(name, args, info, line));
}
static inline __attribute__((always_inline)) Stmt_Data *
MakeAsm(const MLGameString &text, const std::vector<AsmVariable> &variables, const int &line)
{
    return VUC_OWN(new Asm_Data(text, variables, line));
}

static inline __attribute__((always_inline)) Stmt_Data *MakeJump(const int &line,
                                                                 const MLGameString &label)
{
    return VUC_OWN(new Jump_Data(line, label));
}
static inline __attribute__((always_inline)) Stmt_Data *
MakeReturnSequence(Stmt_Data *const &value, const MLGameString &label, const int &line)
{
    Stmt_Data *jump = VUC_OWN(new Jump_Data(line, label));
    return VUC_OWN(new Seq_Data(value, jump));
}

} // namespace IR
#include "Instruction.h"
IR::Stmt_Data *Translate(ASTStmt *);
IR::Stmt_Data *Translate(ASTDecl *);
IR::Stmt_Data *Translate(ASTNodeList<ASTStmt *> &);
IR::Expr_Data *Translate(ASTExpr *, unsigned = TypeComponents, int = 0);
IR::Expr_Data *Translate(ASTLValExpr *, unsigned, int, const Type *);
ASTNodeList<IR::Expr_Data *> Translate(ASTNodeList<ASTExpr *> &);
IR::FunCallInfo TranslateCallInfo(ASTFunCall *);

IR::Type_Data *Translate(const Type &, unsigned, int);
inline IR::Operator_Data *Translate(ASTBinExpr::Operator operatorKind, Type type,
                                    unsigned int channels, unsigned int allocation)
{
    switch (operatorKind)
    {
    case ASTBinExpr::Add:
    {
        IR::Type_Data *operandType = Translate(type, channels, allocation);
        return VUC_OWN(new IR::Add_Data(operandType));
    }
    case ASTBinExpr::Sub:
    {
        IR::Type_Data *operandType = Translate(type, channels, allocation);
        return VUC_OWN(new IR::Sub_Data(operandType));
    }
    case ASTBinExpr::Mul:
    {
        IR::Type_Data *operandType = Translate(type, channels, allocation);
        return VUC_OWN(new IR::Mul_Data(operandType));
    }
    case ASTBinExpr::Div:
    {
        IR::Type_Data *operandType = Translate(type, channels, allocation);
        return VUC_OWN(new IR::Div_Data(operandType));
    }
    case ASTBinExpr::Equal:
    {
        IR::Type_Data *operandType = Translate(type, channels, allocation);
        return VUC_OWN(new IR::Eq_Data(operandType));
    }
    case ASTBinExpr::NEq:
    {
        IR::Type_Data *operandType = Translate(type, channels, allocation);
        return VUC_OWN(new IR::NEq_Data(operandType));
    }
    case ASTBinExpr::GreaterThan:
    {
        IR::Type_Data *operandType = Translate(type, channels, allocation);
        return VUC_OWN(new IR::Gt_Data(operandType));
    }
    case ASTBinExpr::LessThan:
    {
        IR::Type_Data *operandType = Translate(type, channels, allocation);
        return VUC_OWN(new IR::Lt_Data(operandType));
    }
    case ASTBinExpr::Gte:
    {
        IR::Type_Data *operandType = Translate(type, channels, allocation);
        return VUC_OWN(new IR::Gte_Data(operandType));
    }
    case ASTBinExpr::Lte:
    {
        IR::Type_Data *operandType = Translate(type, channels, allocation);
        return VUC_OWN(new IR::Lte_Data(operandType));
    }
    case ASTBinExpr::And:
        return VUC_OWN(new IR::And_Data());
    case ASTBinExpr::LogicalOr:
        return VUC_OWN(new IR::Or_Data());
    case ASTBinExpr::BitwiseAnd:
        return VUC_OWN(new IR::BitwiseAnd_Data());
    case ASTBinExpr::BitwiseOr:
        return VUC_OWN(new IR::BitwiseOr_Data());
    }
    return 0;
}
IR::Expr_Data *TranslateConst(const MLGameString &, const Type &);
IR::Type_Data *Translate(const Type &type, unsigned options, int allocation)
{
    int kind = type.flags & ~static_cast<unsigned>(TypeComponents);
    switch (kind)
    {
    case ASTTypeInt:
        if (!type.isUnsigned)
            return VUC_OWN(new IR::Int_Data);
        // Fall through to unsigned integer construction.
    case ASTTypeBool:
    make_uint:
        return VUC_OWN(new IR::UInt_Data);
    case ASTTypeFloat:
    {
        int componentBits = type.componentBits;
        return VUC_OWN(new IR::Float_Data(componentBits >> TypeComponentShift));
    }
    }
    if (type.flags & TypeArrayFlag)
    {
        if (!type.arrayLength)
            return VUC_OWN(new IR::UInt_Data);
        else
        {
            unsigned width = ((int)(type.componentBits | allocation)) >> TypeComponentShift;
            IR::Type_Data *element = VUC_OWN(new IR::Float4_Data(IR::ChannelNone, width));
            return VUC_OWN(new IR::Array_Data(element, type.arrayLength));
        }
    }
    if (type.flags & ASTTypeFloat4)
    {
        unsigned channelMask =
            (type.flags & options & static_cast<unsigned>(TypeComponents)) >> TypeComponentShift;
        unsigned width = ((int)(type.componentBits | allocation)) >> TypeComponentShift;
        return VUC_OWN(new IR::Float4_Data(channelMask, width));
    }
    return 0;
}

static inline unsigned RegisterMask(const Type &valueType)
{
    if (valueType.flags == ASTTypeFloat)
        return IR::ChannelX;
    if (valueType.flags & ASTTypeFloat4)
    {
        if (!(valueType.flags & TypeArrayFlag))
            return IR::ChannelAll;
    }
    return IR::ChannelNone;
}
IR::FunCallInfo TranslateCallInfo(ASTFunCall *call)
{
    ASTNodeList<bool> format;
    ASTNodeList<unsigned> flags;
    std::vector<Type> &types = call->callee->entry->params;
    for (int i = 0; i < call->args.Size(); ++i)
    {
        format.Add(types[i].isConstant);
        flags.Add(RegisterMask(types[i]));
    }
    return IR::FunCallInfo((call->callee->entry->returnType.flags & ASTTypeVoid) != ASTTypeVoid,
                           format, flags);
}

IR::Stmt_Data *Translate(ASTNodeList<ASTStmt *> &statements)
{
    IR::Stmt_Data *result = 0;
    for (int i = 0; i < statements.length; ++i)
    {
        IR::Stmt_Data *item = Translate(statements.entries[i]);
        if (item)
        {
            if (result)
                result = VUC_OWN(new IR::Seq_Data(result, item));
            else
                result = item;
        }
    }
    return result;
}

ASTNodeList<IR::Expr_Data *> Translate(ASTNodeList<ASTExpr *> &input)
{
    ASTNodeList<IR::Expr_Data *> result;
    for (int i = 0; i < input.length; ++i)
    {
        ASTExpr *const &expr = input.entries[i];
        result.Add(Translate(expr, TypeComponents, 0));
    }
    return result;
}

IR::Stmt_Data *Translate(ASTStmt *node)
{
    using namespace IR;
    if (node)
        switch (node->kind)
        {
        case ASTStmt::Invalid:
            return 0;
        case ASTStmt::IfStmt:
        {
            ScopedNode scope(node);
            ASTIfStmt *conditional = static_cast<ASTIfStmt *>(node);
            Expr_Data *condition = Translate(conditional->condition);
            Stmt_Data *body = Translate(conditional->body);
            Stmt_Data *otherwise = Translate(conditional->otherwise);
            return MakeIf(conditional->line, condition, body, otherwise);
        }
        case ASTStmt::DoStmt:
        {
            ScopedNode scope(node);
            ASTDoStmt *doLoop = static_cast<ASTDoStmt *>(node);
            MLGameString label = InstructionList::GenLabel("DO_END");
            doLoop->loop->registerName = label;
            Expr_Data *condition = Translate(doLoop->condition);
            Stmt_Data *body = Translate(doLoop->body);
            return MakeDo(doLoop->line, condition, body, label);
        }
        case ASTStmt::For:
        {
            ScopedNode scope(node);
            ASTForStmt *forLoop = static_cast<ASTForStmt *>(node);
            MLGameString label = InstructionList::GenLabel("FOR_END");
            forLoop->loop->registerName = label;
            Stmt_Data *initial = Translate(forLoop->initial);
            Expr_Data *condition = Translate(forLoop->condition);
            Stmt_Data *step = Translate(forLoop->step);
            Stmt_Data *body = Translate(forLoop->body);
            return MakeFor(forLoop->line, initial, condition, step, body, label);
        }
        case ASTStmt::Assign:
        {
            ScopedNode scope(node);
            ASTAssignStmt *assignment = static_cast<ASTAssignStmt *>(node);
            Expr_Data *left = Translate(assignment->left, TypeComponents, 0, 0);
            unsigned mask = assignment->type.flags & TypeComponents;
            int width = assignment->type.componentBits;
            Expr_Data *right = Translate(assignment->right, mask, width);
            return MakeAssign(assignment->line, left, right);
        }
        case ASTStmt::Block:
        {
            ScopedNode scope(node);
            return Translate(static_cast<ASTBlockStmt *>(node)->statements);
        }
        case ASTStmt::Call:
        {
            ScopedNode scope(node);
            ASTFunCallStmt *callStatement = static_cast<ASTFunCallStmt *>(node);
            MLGameString name(MLTempString("_") +
                              VUC_TEMP_LITERAL(callStatement->call->callee->entry->name.c_str()));
            ASTNodeList<Expr_Data *> args = Translate(callStatement->call->args);
            FunCallInfo info = TranslateCallInfo(callStatement->call);
            return MakeFunCallStmt(callStatement->line, name, args, info);
        }
        case ASTStmt::Declaration:
        {
            ScopedNode scope(node);
            return Translate(static_cast<ASTVarDeclStmt *>(node)->decl);
        }
        case ASTStmt::Return:
        {
            ScopedNode scope(node);
            ASTReturnStmt *returnStatement = static_cast<ASTReturnStmt *>(node);
            Stmt_Data *value = Translate(returnStatement->value);
            if (value)
                return MakeReturnSequence(value, returnStatement->function->registerName,
                                          returnStatement->line);
            const MLGameString &label = returnStatement->function->registerName;
            const int &line = returnStatement->line;
            return MakeJump(line, label);
        }
        case ASTStmt::Break:
        {
            ScopedNode scope(node);
            ASTBreakStmt *breakStatement = static_cast<ASTBreakStmt *>(node);
            const MLGameString &label = breakStatement->loop->registerName;
            const int &line = breakStatement->line;
            return MakeJump(line, label);
        }
        case ASTStmt::InlineAsm:
        {
            ScopedNode scope(node);
            ASTAsmStmt *assembly = static_cast<ASTAsmStmt *>(node);
            return MakeAsm(assembly->text, assembly->variables, assembly->line);
        }
        }
    return 0;
}

IR::Expr_Data *TranslateConst(const MLGameString &value, const Type &type)
{
    MLGameString text("", false);
    switch (type.flags)
    {
#ifdef REVCL_VUC_NATIVE_ABI
    case ASTTypeInt:
    {
        // Integer literal tokens carry unsigned magnitude; unary minus is
        // represented separately. Keep the original text for VCL emission.
        unsigned magnitude;
        if (!NativeNumeric::ParseUInt(value.c_str(), magnitude)) {
            error = true;
            std::cout << "Error: Integer literal outside the 32-bit range." << std::endl;
            text = MLGameString("0", false);
        } else text = value;
        break;
    }
#endif
    case ASTTypeBool:
    {
        text = MLGameString(value == MLGameString("true", false) ? "1" : "0", false);
        break;
    }
    case ASTTypeFloat:
    {
#ifdef REVCL_VUC_NATIVE_ABI
        float scalar;
        if (!NativeNumeric::ParseFloat(value.c_str(), scalar, true)) {
            error = true;
            std::cout << "Error: Floating-point literal outside the finite float range." << std::endl;
            scalar = 0.0f;
        }
#elif defined(__GNUC__) && __GNUC__ == 3 && defined(__linux__)
        float scalar = (float)__strtod_internal(value.c_str(), 0, 0);
#else
        float scalar = (float)std::strtod(value.c_str(), 0);
#endif
        text = MLGameString(MLTempString("%e", (double)scalar));
        break;
    }
    default:
        text = value;
        break;
    }
    return VUC_OWN(new IR::ConstLit_Data(text));
}

static inline __attribute__((always_inline)) IR::UnOperator_Data *
TranslateUnary(int operation, Type type, unsigned channels, int width)
{
    using namespace IR;
    switch (operation)
    {
    case ASTUnExpr::Negate:
    {
        Type_Data *valueType = Translate(type, channels, width);
        return VUC_OWN(new Neg_Data(valueType));
    }
    case ASTUnExpr::Not:
        return VUC_OWN(new Not_Data);
    case ASTUnExpr::ToInt:
    {
        Type_Data *valueType = Translate(type, channels, width);
        return VUC_OWN(new IntCast_Data(valueType));
    }
    case ASTUnExpr::ToFloat:
        return VUC_OWN(new FloatCast_Data);
    case ASTUnExpr::ToFloat4:
        return VUC_OWN(new Float4Cast_Data);
    }
    return 0;
}
IR::Expr_Data *Translate(ASTExpr *node, unsigned channels, int width)
{
    using namespace IR;
    if (node)
        switch (node->kind)
        {
        case ASTExpr::Invalid:
            return 0;
        case ASTExpr::Binary:
        {
            ScopedNode scope(node);
            ASTBinExpr *binaryExpr = static_cast<ASTBinExpr *>(node);
            Operator_Data *binaryOperator =
                Translate(binaryExpr->operatorKind, binaryExpr->operandType, channels, width);
            Expr_Data *left = Translate(binaryExpr->left, channels, width);
            Expr_Data *right = Translate(binaryExpr->right, channels, width);
            Expr_Data *result = VUC_OWN(new BinOp_Data(binaryOperator, left, right));
            if (node->type.isConstant)
            {
                Type_Data *valueType = Translate(node->type, channels, width);
                return VUC_OWN(new ConstExpr_Data(valueType, result));
            }
            return result;
        }
        case ASTExpr::Unary:
        {
            ScopedNode scope(node);
            ASTUnExpr *unaryExpr = static_cast<ASTUnExpr *>(node);
            UnOperator_Data *unaryOperator =
                TranslateUnary(unaryExpr->operatorKind, unaryExpr->operandType, channels, width);
            Expr_Data *operand = Translate(unaryExpr->operand, channels, width);
            Expr_Data *result = VUC_OWN(new UnOp_Data(unaryOperator, operand));
            if (node->type.isConstant)
            {
                Type_Data *valueType = Translate(node->type, channels, width);
                return VUC_OWN(new ConstExpr_Data(valueType, result));
            }
            return result;
        }
        case ASTExpr::Constant:
        {
            ScopedNode scope(node);
            ASTConstValExpr *constantExpr = static_cast<ASTConstValExpr *>(node);
            Type_Data *valueType = Translate(constantExpr->type, channels, width);
            Expr_Data *literalExpr = TranslateConst(constantExpr->value, constantExpr->type);
            return VUC_OWN(new ConstExpr_Data(valueType, literalExpr));
        }
        case ASTExpr::LValue:
        {
            ScopedNode scope(node);
            return Translate(static_cast<ASTLValExpr *>(node), channels, width, 0);
        }
        case ASTExpr::Call:
        {
            ScopedNode scope(node);
            ASTFunCallExpr *callExpr = static_cast<ASTFunCallExpr *>(node);
            MLGameString name(MLTempString("_") +
                              VUC_TEMP_LITERAL(callExpr->call->callee->entry->name.c_str()));
            ASTNodeList<Expr_Data *> args = Translate(callExpr->call->args);
            FunCallInfo info = TranslateCallInfo(callExpr->call);
            return VUC_OWN(new FunCall_Data(name, args, info));
        }
        }
    return 0;
}

static inline MLGameString PrepareRegister(ASTVarDecl *decl, MLGameString name)
{
    return decl->entry->GetType().isParameter
               ? MLGameString(MLTempString("\\") + VUC_TEMP_LITERAL(name.c_str()))
               : name;
}

namespace IR
{
static inline __attribute__((always_inline)) Expr_Data *MakeReg_Data(const MLGameString &name,
                                                                     Type_Data *valueType)
{
    return VUC_OWN(new Reg_Data(name, valueType));
}
static inline __attribute__((always_inline)) Expr_Data *
MakeIndReg_Data(const MLGameString &name, Type_Data *valueType, Expr_Data *index)
{
    return VUC_OWN(new IndReg_Data(name, valueType, index));
}
} // namespace IR
IR::Expr_Data *Translate(ASTLValExpr *node, unsigned channels, int width, const Type *overrideType)
{
    using namespace IR;
    if (node)
    {
        int kind = node->lvalKind;
        switch (kind)
        {
        case ASTLValExpr::Identifier:
        {
            ScopedNode scope(node);
            ASTLValIDExpr *identifierExpr = static_cast<ASTLValIDExpr *>(node);
            if (identifierExpr->type.isConstant)
            {
                Type_Data *const &valueType = Translate(identifierExpr->type, channels, width);
                MLGameString name(identifierExpr->entry->registerName.c_str(), false);
                Expr_Data *lit = VUC_OWN(new ConstLit_Data(name));
                return VUC_OWN(new ConstExpr_Data(valueType, lit));
            }
            MLGameString name(MLTempString("%s", identifierExpr->entry->registerName.c_str()));
            return MakeReg_Data(name, Translate(overrideType ? *overrideType : identifierExpr->type,
                                                channels, width));
        }

        case ASTLValExpr::Array:
        {
            ScopedNode scope(node);
            ASTLValArrayExpr *arrayExpr = static_cast<ASTLValArrayExpr *>(node);
            if (!arrayExpr->type.arrayLength)
            {
                Type_Data *const &valueType =
                    Translate(overrideType ? *overrideType : arrayExpr->type, channels, width);
                Type_Data *integer = VUC_OWN(new UInt_Data);
                Operator_Data *binaryOperator = VUC_OWN(new Add_Data(integer));
                Expr_Data *left = Translate(arrayExpr->base, TypeComponents, 0, 0);
                Expr_Data *right = Translate(arrayExpr->index, TypeComponents, 0);
                Expr_Data *address = VUC_OWN(new BinOp_Data(binaryOperator, left, right));
                return VUC_OWN(new Mem_Data(valueType, address));
            }
            const MLGameString &name = arrayExpr->base->entry->registerName;
            Type_Data *const &valueType =
                Translate(overrideType ? *overrideType : arrayExpr->type, channels, width);
#ifdef REVCL_VUC_NATIVE_ABI
            IndReg_Data *indexed = static_cast<IndReg_Data *>(
                MakeIndReg_Data(name, valueType, Translate(arrayExpr->index, TypeComponents, 0)));
            indexed->arrayLength = arrayExpr->type.arrayLength;
            return indexed;
#else
            return MakeIndReg_Data(name, valueType, Translate(arrayExpr->index, TypeComponents, 0));
#endif
        }

        case ASTLValExpr::Member:
        {
            ScopedNode scope(node);
            ASTLValMemExpr *memberExpr = static_cast<ASTLValMemExpr *>(node);
            return Translate(memberExpr->base, memberExpr->type.flags & TypeComponents,
                             memberExpr->type.componentBits, &memberExpr->type);
        }

        case ASTLValExpr::InvalidLValue:
        default:
            break;
        }
    }
    return 0;
}

IR::Stmt_Data *Translate(ASTDecl *node)
{
    if (node)
    {
        switch (node->kind)
        {
        case ASTDecl::Invalid:
            return 0;
        case ASTDecl::Variable:
        {
            ScopedNode scope(node);
            ASTVarDecl *decl = static_cast<ASTVarDecl *>(node);
            SymbolTableEntry *entry = decl->entry;
            MLGameString *reg = &entry->registerName;
            entry->registerName =
                entry->GetType().isParameter
                    ? MLGameString(MLTempString("\\") + VUC_TEMP_LITERAL(reg->c_str()))
                    : *reg;
            if (__builtin_expect(decl->initializer != 0, 0))
                return Translate(decl->initializer);
            return 0;
        }
        case ASTDecl::ArrayVariable:
        {
            ScopedNode scope(node);
            ASTArrayVarDecl *decl = static_cast<ASTArrayVarDecl *>(node);
            SymbolTableEntry *entry = decl->entry;
            entry->registerName =
                PrepareRegister(decl, InstructionList::GenTmp(entry->name.c_str()));
            if (__builtin_expect(decl->initializer != 0, 0))
                return Translate(decl->initializer);
        }
        break;
        case ASTDecl::FunctionSignature:
        {
            ScopedNode scope(node);
            break;
        }
        case ASTDecl::Function:
        {
            ScopedNode scope(node);
        }
            return 0;
        }
    }
    return 0;
}

// These views follow the actual parser AST layout, including native pointer widths.

namespace IR
{
struct Stmt_Data;
} // namespace IR
#include "IRFragments.h"
IR::Stmt_Data *Translate(ASTStmt *);
template <class T> void Translate(ASTNodeList<T> &list)
{
    for (int i = 0; i < list.length; ++i)
        Translate(list.entries[i]);
}
static inline __attribute__((always_inline)) MLGameString FragmentRegister(MLGameString name,
                                                                           Type type)
{
    if (type.isParameter)
        return MLGameString(MLTempString("\\") + VUC_TEMP_LITERAL(name.c_str()));
    return name;
}
static inline __attribute__((always_inline)) ASTNodeList<MLGameString>
ParameterNames(ASTNodeList<ASTVarDecl *> &decls)
{
    ASTNodeList<MLGameString> args;
    int i = 0;
    if (i < decls.Size())
        do
        {
            SymbolTableEntry *entry = decls[i]->entry;
            entry->registerName = InstructionList::GenTmp(entry->name.c_str());
            args.Add(decls[i]->entry->registerName);
            SymbolTableEntry *parameterEntry = decls[i]->entry;
            MLGameString &name = parameterEntry->registerName;
            Type type = parameterEntry->type;
            parameterEntry->registerName =
                type.isParameter ? MLGameString(MLTempString("\\") + VUC_TEMP_LITERAL(name.c_str()))
                                 : name;
        } while (++i < decls.Size());
    return args;
}
IR::Fragment_Data *TranslateFrag(ASTDecl *node)
{
    using namespace IR;
    if (node)
        switch (node->kind)
        {
        case ASTDecl::Invalid:
            return 0;
        case ASTDecl::Variable:
        {
            ScopedNode scope(node);
            ASTVarDecl *variableDecl = static_cast<ASTVarDecl *>(node);
            SymbolTableEntry *entry = variableDecl->entry;
            entry->registerName =
                FragmentRegister(InstructionList::GenTmp(entry->name.c_str()), variableDecl->type);
            if (__builtin_expect(variableDecl->initializer != 0, 0))
            {
                ASTAssignStmt *init = static_cast<ASTAssignStmt *>(variableDecl->initializer);
                const MLGameString &constantName = variableDecl->entry->registerName;
                const MLGameString &constantValue =
                    static_cast<ASTConstValExpr *>(init->right)->value;
                return VUC_OWN(new FragConstant_Data(constantName, constantValue));
            }
            return 0;
        }
        case ASTDecl::ArrayVariable:
        {
            ScopedNode scope(node);
            return 0;
        }
        case ASTDecl::FunctionSignature:
        {
            ScopedNode scope(node);
            Translate(static_cast<ASTFuncDecl *>(node)->parameters);
        }
        break;
        case ASTDecl::Function:
        {
            ScopedNode scope(node);
            ASTFunctionDecl *functionDecl = static_cast<ASTFunctionDecl *>(node);
            ASTNodeList<MLGameString> params;
            MLGameString exit = InstructionList::GenLabel("RETURN");
            functionDecl->signature->entry->registerName = exit;
            if ((functionDecl->signature->entry->returnType.flags & ASTTypeVoid) != ASTTypeVoid)
            {
                SymbolTableEntry *entry = functionDecl->signature->result;
                entry->registerName = entry->name;
                params.Add(entry->registerName);
                SymbolTableEntry *resultEntry = functionDecl->signature->result;
                MLGameString &name = resultEntry->registerName;
                Type type = resultEntry->type;
                resultEntry->registerName =
                    type.isParameter ? MLGameString(MLTempString("\\") + VUC_TEMP_LITERAL(name.c_str()))
                                     : name;
            }
            ASTNodeList<MLGameString> args = ParameterNames(functionDecl->signature->parameters);
            params += args;
            const MLGameString &functionName = functionDecl->signature->name;
            MLGameString name(MLTempString("_") + VUC_TEMP_LITERAL(functionName.c_str()));
            Stmt_Data *body = Translate(functionDecl->body);
            FragFunction_Data *result = VUC_OWN(new FragFunction_Data(name, params, body, exit));
            return result;
        }
        }
    return 0;
}

IR::Fragment_Data *TranslateFrag(const MLGameString &name)
{
    return VUC_OWN(new IR::FragImport_Data(name));
}

#include "IRModules.h"

template <class T> ASTNodeList<IR::Fragment_Data *> TranslateFragList(ASTNodeList<T> &input)
{
    ASTNodeList<IR::Fragment_Data *> result;
    for (int i = 0; i < input.length; ++i)
        result.Add(TranslateFrag(input.entries[i]));
    return result;
}

IR::Module_Data *Translate_Translate(ASTModule *module)
{
    ASTNodeList<IR::Fragment_Data *> fragments = TranslateFragList(module->imports);
    fragments += TranslateFragList(module->constants);
    fragments += TranslateFragList(module->functions);
    return VUC_OWN(new IR::OrdModule_Data(fragments));
}
