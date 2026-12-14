#include "CompilationStorage.h"
#include "AST.h"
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
inline IR::Operator_Data *Translate(ASTBinExpr::Operator op, Type type, unsigned int channels,
                                    unsigned int allocation)
{
    switch (op)
    {
    case ASTBinExpr::Add:
    {
        IR::Type_Data *o = Translate(type, channels, allocation);
        return VUC_OWN(new IR::Add_Data(o));
    }
    case ASTBinExpr::Sub:
    {
        IR::Type_Data *o = Translate(type, channels, allocation);
        return VUC_OWN(new IR::Sub_Data(o));
    }
    case ASTBinExpr::Mul:
    {
        IR::Type_Data *o = Translate(type, channels, allocation);
        return VUC_OWN(new IR::Mul_Data(o));
    }
    case ASTBinExpr::Div:
    {
        IR::Type_Data *o = Translate(type, channels, allocation);
        return VUC_OWN(new IR::Div_Data(o));
    }
    case ASTBinExpr::Eq:
    {
        IR::Type_Data *o = Translate(type, channels, allocation);
        return VUC_OWN(new IR::Eq_Data(o));
    }
    case ASTBinExpr::NEq:
    {
        IR::Type_Data *o = Translate(type, channels, allocation);
        return VUC_OWN(new IR::NEq_Data(o));
    }
    case ASTBinExpr::Gt:
    {
        IR::Type_Data *o = Translate(type, channels, allocation);
        return VUC_OWN(new IR::Gt_Data(o));
    }
    case ASTBinExpr::Lt:
    {
        IR::Type_Data *o = Translate(type, channels, allocation);
        return VUC_OWN(new IR::Lt_Data(o));
    }
    case ASTBinExpr::Gte:
    {
        IR::Type_Data *o = Translate(type, channels, allocation);
        return VUC_OWN(new IR::Gte_Data(o));
    }
    case ASTBinExpr::Lte:
    {
        IR::Type_Data *o = Translate(type, channels, allocation);
        return VUC_OWN(new IR::Lte_Data(o));
    }
    case ASTBinExpr::And:
        return VUC_OWN(new IR::And_Data());
    case ASTBinExpr::Or:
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
        int w = type.width;
        return VUC_OWN(new IR::Float_Data(w >> TypeComponentShift));
    }
    }
    if (type.flags & TypeArrayFlag)
    {
        if (!type.component)
            return VUC_OWN(new IR::UInt_Data);
        else
        {
            unsigned width = ((int)(type.width | allocation)) >> TypeComponentShift;
            IR::Type_Data *element = VUC_OWN(new IR::Float4_Data(0, width));
            return VUC_OWN(new IR::Array_Data(element, type.component));
        }
    }
    if (type.flags & ASTTypeFloat4)
    {
        unsigned c = (type.flags & options & static_cast<unsigned>(TypeComponents)) >> TypeComponentShift;
        unsigned width = ((int)(type.width | allocation)) >> TypeComponentShift;
        return VUC_OWN(new IR::Float4_Data(c, width));
    }
    return 0;
}

static inline unsigned RegisterMask(const Type &t)
{
    if (t.flags == ASTTypeFloat)
        return 1;
    if (t.flags & ASTTypeFloat4)
    {
        if (!(t.flags & TypeArrayFlag))
            return 15;
    }
    return 0;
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
    return IR::FunCallInfo((call->callee->entry->returnType.flags & ASTTypeVoid) != ASTTypeVoid, format, flags);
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
        case ASTStmt::If:
        {
            ScopedNode scope(node);
            ASTIfStmt *s = static_cast<ASTIfStmt *>(node);
            Expr_Data *condition = Translate(s->condition);
            Stmt_Data *body = Translate(s->body);
            Stmt_Data *otherwise = Translate(s->otherwise);
            return MakeIf(s->line, condition, body, otherwise);
        }
        case ASTStmt::Do:
        {
            ScopedNode scope(node);
            ASTDoStmt *s = static_cast<ASTDoStmt *>(node);
            MLGameString label = InstructionList::GenLabel("DO_END");
            s->loop->registerName = label;
            Expr_Data *condition = Translate(s->condition);
            Stmt_Data *body = Translate(s->body);
            return MakeDo(s->line, condition, body, label);
        }
        case ASTStmt::For:
        {
            ScopedNode scope(node);
            ASTForStmt *s = static_cast<ASTForStmt *>(node);
            MLGameString label = InstructionList::GenLabel("FOR_END");
            s->loop->registerName = label;
            Stmt_Data *initial = Translate(s->initial);
            Expr_Data *condition = Translate(s->condition);
            Stmt_Data *step = Translate(s->step);
            Stmt_Data *body = Translate(s->body);
            return MakeFor(s->line, initial, condition, step, body, label);
        }
        case ASTStmt::Assign:
        {
            ScopedNode scope(node);
            ASTAssignStmt *s = static_cast<ASTAssignStmt *>(node);
            Expr_Data *left = Translate(s->left, TypeComponents, 0, 0);
            unsigned mask = s->type.flags & TypeComponents;
            int width = s->type.width;
            Expr_Data *right = Translate(s->right, mask, width);
            return MakeAssign(s->line, left, right);
        }
        case ASTStmt::Block:
        {
            ScopedNode scope(node);
            return Translate(static_cast<ASTBlockStmt *>(node)->statements);
        }
        case ASTStmt::Call:
        {
            ScopedNode scope(node);
            ASTFunCallStmt *s = static_cast<ASTFunCallStmt *>(node);
            MLGameString name(MLTempString("_") +
                              MLTempString(s->call->callee->entry->name.c_str()));
            ASTNodeList<Expr_Data *> args = Translate(s->call->args);
            FunCallInfo info = TranslateCallInfo(s->call);
            return MakeFunCallStmt(s->line, name, args, info);
        }
        case ASTStmt::Declaration:
        {
            ScopedNode scope(node);
            return Translate(static_cast<ASTVarDeclStmt *>(node)->decl);
        }
        case ASTStmt::Return:
        {
            ScopedNode scope(node);
            ASTReturnStmt *s = static_cast<ASTReturnStmt *>(node);
            Stmt_Data *value = Translate(s->value);
            if (value)
                return MakeReturnSequence(value, s->function->registerName, s->line);
            const MLGameString &label = s->function->registerName;
            const int &line = s->line;
            return MakeJump(line, label);
        }
        case ASTStmt::Break:
        {
            ScopedNode scope(node);
            ASTBreakStmt *s = static_cast<ASTBreakStmt *>(node);
            const MLGameString &label = s->loop->registerName;
            const int &line = s->line;
            return MakeJump(line, label);
        }
        case ASTStmt::InlineAsm:
        {
            ScopedNode scope(node);
            ASTAsmStmt *s = static_cast<ASTAsmStmt *>(node);
            return MakeAsm(s->text, s->variables, s->line);
        }
        }
    return 0;
}

IR::Expr_Data *TranslateConst(const MLGameString &value, const Type &type)
{
    MLGameString text("", false);
    switch (type.flags)
    {
    case ASTTypeBool:
    {
        text = MLGameString(value == MLGameString("true", false) ? "1" : "0", false);
        break;
    }
    case ASTTypeFloat:
    {
#if defined(__GNUC__) && __GNUC__ == 3 && defined(__linux__)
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
        Type_Data *t = Translate(type, channels, width);
        return VUC_OWN(new Neg_Data(t));
    }
    case ASTUnExpr::Not:
        return VUC_OWN(new Not_Data);
    case ASTUnExpr::ToInt:
    {
        Type_Data *t = Translate(type, channels, width);
        return VUC_OWN(new IntCast_Data(t));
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
            ASTBinExpr *n = static_cast<ASTBinExpr *>(node);
            Operator_Data *op = Translate(n->operatorKind, n->operandType, channels, width);
            Expr_Data *left = Translate(n->left, channels, width);
            Expr_Data *right = Translate(n->right, channels, width);
            Expr_Data *result = VUC_OWN(new BinOp_Data(op, left, right));
            if (node->type.isConstant)
            {
                Type_Data *t = Translate(node->type, channels, width);
                return VUC_OWN(new ConstExpr_Data(t, result));
            }
            return result;
        }
        case ASTExpr::Unary:
        {
            ScopedNode scope(node);
            ASTUnExpr *n = static_cast<ASTUnExpr *>(node);
            UnOperator_Data *op = TranslateUnary(n->operatorKind, n->operandType, channels, width);
            Expr_Data *operand = Translate(n->operand, channels, width);
            Expr_Data *result = VUC_OWN(new UnOp_Data(op, operand));
            if (node->type.isConstant)
            {
                Type_Data *t = Translate(node->type, channels, width);
                return VUC_OWN(new ConstExpr_Data(t, result));
            }
            return result;
        }
        case ASTExpr::Constant:
        {
            ScopedNode scope(node);
            ASTConstValExpr *n = static_cast<ASTConstValExpr *>(node);
            Type_Data *t = Translate(n->type, channels, width);
            Expr_Data *e = TranslateConst(n->value, n->type);
            return VUC_OWN(new ConstExpr_Data(t, e));
        }
        case ASTExpr::LValue:
        {
            ScopedNode scope(node);
            return Translate(static_cast<ASTLValExpr *>(node), channels, width, 0);
        }
        case ASTExpr::Call:
        {
            ScopedNode scope(node);
            ASTFunCallExpr *n = static_cast<ASTFunCallExpr *>(node);
            MLGameString name(MLTempString("_") +
                              MLTempString(n->call->callee->entry->name.c_str()));
            ASTNodeList<Expr_Data *> args = Translate(n->call->args);
            FunCallInfo info = TranslateCallInfo(n->call);
            return VUC_OWN(new FunCall_Data(name, args, info));
        }
        }
    return 0;
}

static inline MLGameString PrepareRegister(ASTVarDecl *decl, MLGameString name)
{
    return decl->entry->GetType().isParameter
               ? MLGameString(MLTempString("\\") + MLTempString(name.c_str()))
               : name;
}

namespace IR
{
static inline __attribute__((always_inline)) Expr_Data *MakeReg_Data(const MLGameString &name,
                                                                     Type_Data *t)
{
    return VUC_OWN(new Reg_Data(name, t));
}
static inline __attribute__((always_inline)) Expr_Data *
MakeIndReg_Data(const MLGameString &name, Type_Data *t, Expr_Data *index)
{
    return VUC_OWN(new IndReg_Data(name, t, index));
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
            ASTLValIDExpr *n = static_cast<ASTLValIDExpr *>(node);
            if (n->type.isConstant)
            {
                Type_Data *const &t = Translate(n->type, channels, width);
                MLGameString name(n->entry->registerName.c_str(), false);
                Expr_Data *lit = VUC_OWN(new ConstLit_Data(name));
                return VUC_OWN(new ConstExpr_Data(t, lit));
            }
            MLGameString name(MLTempString("%s", n->entry->registerName.c_str()));
            return MakeReg_Data(name,
                                Translate(overrideType ? *overrideType : n->type, channels, width));
        }

        case ASTLValExpr::Array:
        {
            ScopedNode scope(node);
            ASTLValArrayExpr *n = static_cast<ASTLValArrayExpr *>(node);
            if (!n->type.component)
            {
                Type_Data *const &t =
                    Translate(overrideType ? *overrideType : n->type, channels, width);
                Type_Data *integer = VUC_OWN(new UInt_Data);
                Operator_Data *op = VUC_OWN(new Add_Data(integer));
                Expr_Data *left = Translate(n->base, TypeComponents, 0, 0);
                Expr_Data *right = Translate(n->index, TypeComponents, 0);
                Expr_Data *address = VUC_OWN(new BinOp_Data(op, left, right));
                return VUC_OWN(new Mem_Data(t, address));
            }
            const MLGameString &name = n->base->entry->registerName;
            Type_Data *const &t =
                Translate(overrideType ? *overrideType : n->type, channels, width);
            return MakeIndReg_Data(name, t, Translate(n->index, TypeComponents, 0));
        }

        case ASTLValExpr::Member:
        {
            ScopedNode scope(node);
            ASTLValMemExpr *n = static_cast<ASTLValMemExpr *>(node);
            return Translate(n->base, n->type.flags & TypeComponents, n->type.width, &n->type);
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
                    ? MLGameString(MLTempString("\\") + MLTempString(reg->c_str()))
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
        return MLGameString(MLTempString("\\") + MLTempString(name.c_str()));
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
            SymbolTableEntry *r = decls[i]->entry;
            MLGameString &name = r->registerName;
            Type type = r->type;
            r->registerName = type.isParameter
                                  ? MLGameString(MLTempString("\\") + MLTempString(name.c_str()))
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
            ASTVarDecl *d = static_cast<ASTVarDecl *>(node);
            SymbolTableEntry *entry = d->entry;
            entry->registerName =
                FragmentRegister(InstructionList::GenTmp(entry->name.c_str()), d->type);
            if (__builtin_expect(d->initializer != 0, 0))
            {
                ASTAssignStmt *init = static_cast<ASTAssignStmt *>(d->initializer);
                const MLGameString &n = d->entry->registerName;
                const MLGameString &v = static_cast<ASTConstValExpr *>(init->right)->value;
                return VUC_OWN(new FragConstant_Data(n, v));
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
            ASTFunctionDecl *d = static_cast<ASTFunctionDecl *>(node);
            ASTNodeList<MLGameString> params;
            MLGameString exit = InstructionList::GenLabel("RETURN");
            d->signature->entry->registerName = exit;
            if ((d->signature->entry->returnType.flags & ASTTypeVoid) != ASTTypeVoid)
            {
                SymbolTableEntry *entry = d->signature->result;
                entry->registerName = entry->name;
                params.Add(entry->registerName);
                SymbolTableEntry *r = d->signature->result;
                MLGameString &name = r->registerName;
                Type type = r->type;
                r->registerName =
                    type.isParameter ? MLGameString(MLTempString("\\") + MLTempString(name.c_str()))
                                     : name;
            }
            ASTNodeList<MLGameString> args = ParameterNames(d->signature->parameters);
            params += args;
            const MLGameString &functionName = d->signature->name;
            MLGameString name(MLTempString("_") + MLTempString(functionName.c_str()));
            Stmt_Data *body = Translate(d->body);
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
