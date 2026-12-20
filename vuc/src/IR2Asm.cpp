#include "CompilationStorage.h"
#include "IRKinds.h"
// Lower intermediate representation to vector-unit assembly.
// Shared IR declarations preserve the historical class and RTTI order.
#include <iostream>
#include <vector>
#include <cstring>
#include "MLGameString.h"
struct AsmVariable;
#include "ASTNodeList.h"
#include "IRFragments.h"
#include "IRTypes.h"
#include "IROperators.h"
#include "IRExpression.h"
#include "IRUnaryOperators.h"
#include "IRExpressions.h"
#include "IRBinaryExpression.h"
namespace IR
{

typedef ConstLit_Data Literal_Data;
} // namespace IR
#include "IRCallInfo.h"
#include "IRRegister.h"
#include "IRStatement.h"
#include "IRStatements.h"
#include "Instruction.h"
void GenInlineAsm(MLGameString &, std::vector<AsmVariable> &, InstructionList &);
static void AssembleAssign(IR::Stmt_Data *, InstructionList &);
IR::Register Assemble(const IR::Register &, IR::Expr_Data *, InstructionList &);
IR::Register AssembleExprReg(const IR::Register &, IR::Expr_Data *, InstructionList &, int);
static IR::Register AssembleFunCall(const IR::FunCallInfo &, const IR::Register &,
                                    const MLGameString &, ASTNodeList<IR::Expr_Data *> &,
                                    InstructionList &);

IR::Register BroadcastMove(const IR::Register &, const IR::Register &, InstructionList &);
IR::Register AssembleBinOp(const IR::Register &, IR::Expr_Data *, InstructionList &);
using namespace IR;
namespace IR
{
struct Stmt_Data;

} // namespace IR

static void Assemble(IR::Stmt_Data *, InstructionList &);
static inline __attribute__((always_inline)) const char *Suffix(unsigned channels)
{
    const char *result;
    if (channels == IR::ChannelAll || channels == IR::ChannelNone)
        result = "";
    else
    {
        MLTempString suffix(".");
        suffix += MLTempString((channels & IR::ChannelX) ? "x" : "");
        suffix += MLTempString((channels & IR::ChannelY) ? "y" : "");
        suffix += MLTempString((channels & IR::ChannelZ) ? "z" : "");
        suffix += MLTempString((channels & IR::ChannelW) ? "w" : "");
        result = suffix.text;
    }
    return result;
}
static inline __attribute__((always_inline)) unsigned ExprChannels(Type_Data *valueType)
{
    if (valueType->kind == IR::TypeFloat4)
        return static_cast<Float4_Data *>(valueType)->channels;
    if (valueType->kind == IR::TypeFloat)
        return static_cast<Float_Data *>(valueType)->selectedComponents;
    return IR::ChannelAll;
}
static inline __attribute__((always_inline)) unsigned Component(Type_Data *valueType)
{
    if (valueType->kind == IR::TypeFloat4)
        return static_cast<Float4_Data *>(valueType)->selectedComponents;
    if (valueType->kind == IR::TypeFloat)
        return static_cast<Float_Data *>(valueType)->selectedComponents;
    return 0;
}
static inline __attribute__((always_inline)) const char *ComponentSuffix(int mask)
{
    MLTempString suffix("");
    if (mask)
    {
        suffix += MLTempString("[");
        suffix += MLTempString(mask & IR::ChannelX ? "x" : "");
        suffix += MLTempString(mask & IR::ChannelY ? "y" : "");
        suffix += MLTempString(mask & IR::ChannelZ ? "z" : "");
        suffix += MLTempString(mask & IR::ChannelW ? "w" : "");
        suffix += MLTempString("]");
    }
    return suffix.text;
}
static inline bool IsUnary(Expr_Data *expression, int operatorKind)
{
    return expression->kind == IR::ExprUnary &&
           static_cast<UnOp_Data *>(expression)->operation->kind == operatorKind;
}
static inline bool ConstAdd(Expr_Data *expression)
{
    return expression->kind == IR::ExprBinary &&
           static_cast<BinOp_Data *>(expression)->operation->kind == IR::OpAdd &&
           static_cast<BinOp_Data *>(expression)->right->kind == IR::ExprConstant;
}
IR::Register BroadcastMove(const IR::Register &result, const IR::Register &input,
                           InstructionList &output)
{
    if (result.channels & 7)
    {
        const char *inputName = input.name.c_str();
        const char *resultName = result.name.c_str();
        unsigned mask = result.channels & 7;
        const char *suffix = Suffix(mask);
        output.Add("add%s %s, vf00, %s", suffix, resultName, inputName);
    }
    if (result.channels & IR::ChannelW)
    {
        output.Add("mul.w %s, vf00, %s", result.name.c_str(), input.name.c_str());
    }
    return result;
}
IR::Register AssembleExprReg(const IR::Register &target, IR::Expr_Data *expr, InstructionList &out,
                             int channels)
{
    using namespace IR;
    if (expr->kind == IR::ExprConstant)
    {
        ConstExpr_Data *constantExpr = static_cast<ConstExpr_Data *>(expr);
        Register value = Assemble(target, expr, out);
        Type_Data *type = constantExpr->type;
        if (type->kind == IR::TypeFloat4)
            return BroadcastMove(target, value, out);
        if (type->kind == IR::TypeFloat)
            return BroadcastMove(target, value, out);
        if (type->kind == IR::TypeInt)
        {
            out.Add("iaddi %s, vi00, %s", target.name.c_str(), value.name.c_str());
            return target;
        }
        if (type->kind != IR::TypeUInt)
            goto fallback;
        out.Add("iaddiu %s, vi00, %s", target.name.c_str(), value.name.c_str());
        goto integer_return;
    integer_return:
        return target;
    }
    if (expr->kind == IR::ExprUnary &&
        static_cast<UnOp_Data *>(expr)->operation->kind == IR::UnaryFloat4Cast)
    {
        Expr_Data *operand = static_cast<UnOp_Data *>(expr)->expr;
        if (operand->kind == IR::ExprConstant)
        {
            Expr_Data *literal = static_cast<ConstExpr_Data *>(operand)->expr;
            if (__builtin_expect((literal->kind == IR::ExprLiteral), 0))
            {
                const MLGameString &name = MLGameString("0.000000e+00", false);
                if (static_cast<Literal_Data *>(literal)->value == name)
                {
                    out.Add("mul%s %s, vf00, vf00[x]", Suffix(target.channels),
                            target.name.c_str());
                    return target;
                }
            }
        }
    }
    if (expr->kind == IR::ExprUnary &&
        static_cast<UnOp_Data *>(expr)->operation->kind == IR::UnaryFloat4Cast)
    {
        Expr_Data *operand = static_cast<UnOp_Data *>(expr)->expr;
        if (operand->kind == IR::ExprConstant)
        {
            Expr_Data *literal = static_cast<ConstExpr_Data *>(operand)->expr;
            if (literal->kind == IR::ExprLiteral)
            {
                const MLGameString &name = MLGameString("0.000000e+000", false);
                if (static_cast<Literal_Data *>(literal)->value == name)
                {
                    out.Add("mul%s %s, vf00, vf00[x]", Suffix(target.channels),
                            target.name.c_str());
                    return target;
                }
            }
        }
    }
    if (expr->kind == IR::ExprUnary &&
        static_cast<UnOp_Data *>(expr)->operation->kind == IR::UnaryFloat4Cast)
        return AssembleExprReg(target, static_cast<UnOp_Data *>(expr)->expr, out, IR::ChannelAll);

    if (expr->kind == IR::ExprRegister)
    {
        Reg_Data *reg = static_cast<Reg_Data *>(expr);
        Type_Data *type = reg->type;
        if (type->kind == IR::TypeFloat4)
        {
            if (!static_cast<Float4_Data *>(type)->selectedComponents)
                goto fallback;
            const Register &valueRegister = Assemble(target, expr, out);
            return BroadcastMove(target, valueRegister, out);
        }
        else if (type->kind == IR::TypeFloat)
        {
            const unsigned mask = static_cast<Float_Data *>(type)->selectedComponents;
            const MLGameString &regName = reg->name;
            if (__builtin_expect((mask != target.channels), 1))
                return BroadcastMove(target, Assemble(target, expr, out), out);
            return Register(regName, mask);
        }
    }

    if (expr->kind == IR::ExprMemory)
    {
        Mem_Data *mem = static_cast<Mem_Data *>(expr);
        Type_Data *type = mem->type;
        if (type->kind == IR::TypeFloat4)
        {
            if (!static_cast<Float4_Data *>(type)->selectedComponents)
                goto fallback;
            const Register &valueRegister = Assemble(target, expr, out);
            return BroadcastMove(target, valueRegister, out);
        }
        else if (type->kind == IR::TypeFloat)
            return BroadcastMove(target, Assemble(target, expr, out), out);
    }

fallback:
    return Assemble(target, expr, out);
return_target:
    return target;
}
static inline __attribute__((always_inline)) unsigned MemoryChannels(Type_Data *valueType)
{
    if (valueType->kind == IR::TypeFloat4)
        return static_cast<Float4_Data *>(valueType)->channels;
    if (valueType->kind == IR::TypeFloat)
        return static_cast<Float_Data *>(valueType)->selectedComponents;
    return IR::ChannelAll;
}
static inline __attribute__((always_inline)) Register MakeTmp(unsigned channelMask = 0)
{
    return Register(InstructionList::GenTmp("tmp"), channelMask);
}
static inline __attribute__((always_inline)) Type_Data *Int()
{
    return VUC_OWN(new Int_Data);
}
static inline __attribute__((always_inline)) Operator_Data *Sub(Type_Data *const &operandType)
{
    return VUC_OWN(new Sub_Data(operandType));
}
static inline __attribute__((always_inline)) Expr_Data *Reg(const MLGameString &registerName,
                                                            Type_Data *const &valueType)
{
    return VUC_OWN(new Reg_Data(registerName, valueType));
}
static inline __attribute__((always_inline)) Expr_Data *
Binary(Operator_Data *binaryOperator, Expr_Data *const &leftOperand, Expr_Data *const &rightOperand)
{
    return VUC_OWN(new BinOp_Data(binaryOperator, leftOperand, rightOperand));
}
static inline __attribute__((always_inline)) bool
MatchScalarMemory(Expr_Data *expression, Float_Data *&type, Expr_Data *const *&address)
{
    if (expression->kind != IR::ExprMemory)
        return false;
    Mem_Data *memoryExpr = static_cast<Mem_Data *>(expression);
    if (memoryExpr->type->kind != IR::TypeFloat)
        return false;
    type = static_cast<Float_Data *>(memoryExpr->type);
    address = &memoryExpr->address;
    return true;
}
static inline __attribute__((always_inline)) void
EmitNeg(InstructionList &output, unsigned channelMask, const MLGameString &destination,
        const MLGameString &zeroRegister, const MLGameString &operand)
{
    output.Add("sub%s %s, %s, %s", Suffix(channelMask), destination.c_str(), zeroRegister.c_str(),
               operand.c_str());
}
static inline __attribute__((always_inline)) void
EmitNeg(InstructionList &output, unsigned channelMask, const MLGameString &destination,
        const char *zeroRegister, const MLGameString &operand)
{
    output.Add("sub%s %s, %s, %s", Suffix(channelMask), destination.c_str(), zeroRegister,
               operand.c_str());
}
static inline __attribute__((always_inline)) const char *NegSuffix1(unsigned channelMask)
{
    if (channelMask == IR::ChannelAll || channelMask == IR::ChannelNone)
        return "";
    MLTempString suffix(".");
    unsigned xBit = (channelMask & IR::ChannelX);
    suffix += MLTempString(xBit ? "x" : "");
    unsigned yBit = (channelMask & IR::ChannelY);
    suffix += MLTempString(yBit ? "y" : "");
    unsigned zBit = (channelMask & IR::ChannelZ);
    suffix += MLTempString(zBit ? "z" : "");
    unsigned wBit = (channelMask & IR::ChannelW);
    suffix += MLTempString(wBit ? "w" : "");
    return suffix.text;
}
static inline __attribute__((always_inline)) void
EmitSide1(InstructionList &output, unsigned channelMask, const MLGameString &destination,
          const char *zeroRegister, const MLGameString &operand)
{
    output.Add("sub%s %s, %s, %s", NegSuffix1(channelMask), destination.c_str(), zeroRegister,
               operand.c_str());
}
static inline __attribute__((always_inline)) void
LateScalar(InstructionList &output, const unsigned &channelMask, const MLGameString &destination,
           const char *zeroRegister, const MLGameString &operand)
{
    output.Add("sub%s %s, %s, %s", Suffix(channelMask), destination.c_str(), zeroRegister,
               operand.c_str());
}
static inline __attribute__((always_inline)) bool MatchRegFields(Expr_Data *expression,
                                                                 const MLGameString *&registerName,
                                                                 Type_Data *const *&valueType)
{
    if (expression->kind != IR::ExprRegister)
        return false;
    Reg_Data *sourceReg = static_cast<Reg_Data *>(expression);
    registerName = &sourceReg->name;
    valueType = &sourceReg->type;
    return true;
}
static inline __attribute__((always_inline)) bool MatchScalarReg(Expr_Data *expression,
                                                                 const MLGameString *&registerName,
                                                                 const unsigned *&componentMask)
{
    if (expression->kind != IR::ExprRegister)
        return false;
    Reg_Data *sourceReg = static_cast<Reg_Data *>(expression);
    if (sourceReg->type->kind != IR::TypeFloat)
        return false;
    registerName = &sourceReg->name;
    componentMask = &static_cast<Float_Data *>(sourceReg->type)->selectedComponents;
    return true;
}
static inline __attribute__((always_inline)) const char *ScalarSuffix0(unsigned input)
{
    const unsigned channelMask = input;
    if (channelMask == IR::ChannelAll || channelMask == IR::ChannelNone)
        return "";
    const unsigned firstBit = channelMask & IR::ChannelX;
    MLTempString suffix(".");
    const char *itemx = firstBit ? "x" : "";
    suffix += MLTempString(itemx);
    const char *itemy = (channelMask & IR::ChannelY) ? "y" : "";
    suffix += MLTempString(itemy);
    const char *itemz = (channelMask & IR::ChannelZ) ? "z" : "";
    suffix += MLTempString(itemz);
    const char *itemw = (channelMask & IR::ChannelW) ? "w" : "";
    suffix += MLTempString(itemw);
    return suffix.text;
}
static IR::Register AssembleFunCall(const IR::FunCallInfo &info, const IR::Register &target,
                                    const MLGameString &function,
                                    ASTNodeList<IR::Expr_Data *> &arguments,
                                    InstructionList &instructions)
{
    ASTNodeList<IR::Register> registers;
    for (int i = 0; i < arguments.length; ++i)
    {
        if (info.format[i])
        {
            IR::Expr_Data *&argument = arguments[i];
            IR::Register assembled =
                Assemble(IR::Register(InstructionList::GenTmp("tmp"), IR::ChannelNone), argument,
                         instructions);
            registers.Add(assembled);
        }
        else
        {
            IR::Expr_Data *&argument = arguments[i];
            unsigned mask = info.parameterFlags[i];
            IR::Register assembled =
                AssembleExprReg(IR::Register(InstructionList::GenTmp("tmp"), mask), argument,
                                instructions, IR::ChannelAll);
            registers.Add(assembled);
        }
    }
    MLTempString call("%s%s", function.c_str(), " ");
    if (info.registerReturn)
    {
        call += VUC_TEMP_LITERAL(target.name.c_str());
        call += MLTempString(" ");
    }
    for (int i = 0; i < registers.length; ++i)
        call += VUC_TEMP_LITERAL(registers[i].name.c_str()) + MLTempString(" ");
    instructions.Add(call.text);
    return target;
}

IR::Register Assemble(const IR::Register &target, IR::Expr_Data *expr, InstructionList &out)
{
    if (expr->kind == IR::ExprBinary)
        return AssembleBinOp(target, expr, out);
    if (expr->kind == IR::ExprUnary &&
        static_cast<UnOp_Data *>(expr)->operation->kind == IR::UnaryNegate &&
        static_cast<Neg_Data *>(static_cast<UnOp_Data *>(expr)->operation)->type->kind ==
            IR::TypeFloat4)
    {
        UnOp_Data *unaryExpr = static_cast<UnOp_Data *>(expr);
        Float4_Data *type =
            static_cast<Float4_Data *>(static_cast<Neg_Data *>(unaryExpr->operation)->type);
        Register value = Assemble(target, unaryExpr->expr, out);
        Register zero(InstructionList::GenTmp("zero"), 0);
        if (type->channels & IR::ChannelW)
        {
            out.Add("mul %s, vf00, vf00[x]", zero.name.c_str());
            out.Add("sub%s %s, %s, %s", Suffix(type->channels), target.name.c_str(),
                    zero.name.c_str(), value.name.c_str());
        }
        else
        {
            out.Add("sub%s %s, %s, %s", Suffix(type->channels), target.name.c_str(), "vf00",
                    value.name.c_str());
        }
        return target;
    }
    if (expr->kind == IR::ExprUnary &&
        static_cast<UnOp_Data *>(expr)->operation->kind == IR::UnaryNegate &&
        static_cast<Neg_Data *>(static_cast<UnOp_Data *>(expr)->operation)->type->kind ==
            IR::TypeFloat)
    {
        UnOp_Data *unaryExpr = static_cast<UnOp_Data *>(expr);
        Float_Data *type =
            static_cast<Float_Data *>(static_cast<Neg_Data *>(unaryExpr->operation)->type);
        Register value = Assemble(target, unaryExpr->expr, out);
        Register zero(InstructionList::GenTmp("zero"), 0);
        if (type->selectedComponents & IR::ChannelW)
        {
            out.Add("mul %s, vf00, vf00[x]", zero.name.c_str());
            out.Add("sub%s %s, %s, %s", Suffix(target.channels), target.name.c_str(),
                    zero.name.c_str(), value.name.c_str());
        }
        else
        {
            out.Add("sub%s %s, %s, %s", Suffix(target.channels), target.name.c_str(), "vf00",
                    value.name.c_str());
        }
        return target;
    }
    if (expr->kind == IR::ExprUnary &&
        static_cast<UnOp_Data *>(expr)->operation->kind == IR::UnaryNegate)
    {
        UnOp_Data *unaryExpr = static_cast<UnOp_Data *>(expr);
        Operator_Data *binaryOperator = Sub(Int());
        const MLGameString &zero = MLGameString("vi00", false);
        Expr_Data *zeroExpr = Reg(zero, Int());
        Expr_Data *neg = Binary(binaryOperator, zeroExpr, unaryExpr->expr);
        return Assemble(target, neg, out);
    }
    if (expr->kind == IR::ExprUnary &&
        static_cast<UnOp_Data *>(expr)->operation->kind == IR::UnaryLogicalNot)
    {
        out.Add("iaddiu %s, vi00, 0", target.name.c_str());
        MLGameString end = InstructionList::GenLabel("END");
        Register value = AssembleExprReg(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone),
                                         static_cast<UnOp_Data *>(expr)->expr, out, IR::ChannelAll);
        out.Add("ibne %s, vi00, %s", value.name.c_str(), end.c_str());
        out.Add("iaddiu %s, vi00, 1", target.name.c_str());
        out.AddL(end);
        return target;
    }
    if (expr->kind == IR::ExprUnary &&
        static_cast<UnOp_Data *>(expr)->operation->kind == IR::UnaryIntCast &&
        static_cast<UnOp_Data *>(expr)->expr->kind == IR::ExprMemory &&
        static_cast<Mem_Data *>(static_cast<UnOp_Data *>(expr)->expr)->type->kind ==
            IR::TypeFloat &&
        static_cast<Mem_Data *>(static_cast<UnOp_Data *>(expr)->expr)->address->kind ==
            IR::ExprBinary &&
        static_cast<BinOp_Data *>(
            static_cast<Mem_Data *>(static_cast<UnOp_Data *>(expr)->expr)->address)
                ->operation->kind == IR::OpAdd &&
        static_cast<BinOp_Data *>(
            static_cast<Mem_Data *>(static_cast<UnOp_Data *>(expr)->expr)->address)
                ->right->kind == IR::ExprConstant)
    {
        Mem_Data *memoryExpr = static_cast<Mem_Data *>(static_cast<UnOp_Data *>(expr)->expr);
        Float_Data *scalarType = static_cast<Float_Data *>(memoryExpr->type);
        BinOp_Data *addressExpr = static_cast<BinOp_Data *>(memoryExpr->address);
        ConstExpr_Data *constantExpr = static_cast<ConstExpr_Data *>(addressExpr->right);
        Expr_Data *copy = VUC_OWN(new ConstExpr_Data(constantExpr->type, constantExpr->expr));
        Register offset =
            Assemble(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone), copy, out);
        Register base = AssembleExprReg(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone),
                                        addressExpr->left, out, IR::ChannelAll);
        out.Add("ilw%s %s, %s(%s)", Suffix(scalarType->selectedComponents), target.name.c_str(),
                offset.name.c_str(), base.name.c_str());
        goto return_target;
    }
    if (expr->kind == IR::ExprUnary &&
        static_cast<UnOp_Data *>(expr)->operation->kind == IR::UnaryIntCast &&
        static_cast<UnOp_Data *>(expr)->expr->kind == IR::ExprMemory &&
        static_cast<Mem_Data *>(static_cast<UnOp_Data *>(expr)->expr)->type->kind == IR::TypeFloat)
    {
        Mem_Data *memoryExpr = static_cast<Mem_Data *>(static_cast<UnOp_Data *>(expr)->expr);
        Float_Data *scalarType = static_cast<Float_Data *>(memoryExpr->type);
        Register base = AssembleExprReg(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone),
                                        memoryExpr->address, out, IR::ChannelAll);
        out.Add("ilw%s %s, 0(%s)", Suffix(scalarType->selectedComponents), target.name.c_str(),
                base.name.c_str());
        goto return_target;
    }
    if (expr->kind == IR::ExprUnary &&
        static_cast<UnOp_Data *>(expr)->operation->kind == IR::UnaryIntCast &&
        static_cast<IntCast_Data *>(static_cast<UnOp_Data *>(expr)->operation)->type->kind ==
            IR::TypeFloat)
    {
        UnOp_Data *unaryExpr = static_cast<UnOp_Data *>(expr);
        Float_Data *scalarType =
            static_cast<Float_Data *>(static_cast<IntCast_Data *>(unaryExpr->operation)->type);
        Register value = AssembleExprReg(MakeTmp(scalarType->selectedComponents), unaryExpr->expr,
                                         out, IR::ChannelAll);
        const char *component = ComponentSuffix(value.channels);
        out.Add("mtir %s, %s%s", target.name.c_str(), value.name.c_str(), component);
        goto return_target;
    }
    if (expr->kind == IR::ExprUnary &&
        static_cast<UnOp_Data *>(expr)->operation->kind == IR::UnaryIntCast)
        return AssembleExprReg(target, static_cast<UnOp_Data *>(expr)->expr, out, IR::ChannelAll);
    if (expr->kind == IR::ExprUnary &&
        static_cast<UnOp_Data *>(expr)->operation->kind == IR::UnaryFloat4Cast)
        return Assemble(target, static_cast<UnOp_Data *>(expr)->expr, out);
    if (expr->kind == IR::ExprUnary &&
        static_cast<UnOp_Data *>(expr)->operation->kind == IR::UnaryFloatCast)
    {
        Register value = AssembleExprReg(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone),
                                         static_cast<UnOp_Data *>(expr)->expr, out, IR::ChannelAll);
        out.Add("mfir%s %s, %s", Suffix(target.channels), target.name.c_str(), value.name.c_str());
        return target;
    }
    if (expr->kind == IR::ExprConstant &&
        static_cast<ConstExpr_Data *>(expr)->type->kind == IR::TypeFloat4 &&
        static_cast<ConstExpr_Data *>(expr)->expr->kind == IR::ExprLiteral)
    {
        ConstExpr_Data *constantExpr = static_cast<ConstExpr_Data *>(expr);
        out.Add("loi %s", static_cast<ConstLit_Data *>(constantExpr->expr)->value.c_str());
        return Register("i", 0);
    }
    if (expr->kind == IR::ExprConstant &&
        static_cast<ConstExpr_Data *>(expr)->type->kind == IR::TypeFloat &&
        static_cast<ConstExpr_Data *>(expr)->expr->kind == IR::ExprLiteral)
    {
        ConstExpr_Data *constantExpr = static_cast<ConstExpr_Data *>(expr);
        out.Add("loi %s", static_cast<ConstLit_Data *>(constantExpr->expr)->value.c_str());
        return Register("i", 0);
    }
    if (expr->kind == IR::ExprConstant &&
        static_cast<ConstExpr_Data *>(expr)->expr->kind == IR::ExprLiteral)
        return Register(
            static_cast<ConstLit_Data *>(static_cast<ConstExpr_Data *>(expr)->expr)->value, 0);
    if (expr->kind == IR::ExprConstant &&
        static_cast<ConstExpr_Data *>(expr)->expr->kind == IR::ExprBinary)
    {
        ConstExpr_Data *constantExpr = static_cast<ConstExpr_Data *>(expr);
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(constantExpr->expr);
        Register left = Assemble(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone),
                                 binaryExpr->left, out);
        Register right = Assemble(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone),
                                  binaryExpr->right, out);
        const char *mnemonic = "";
        if (binaryExpr->operation->kind == IR::OpEqual)
            mnemonic = "_const_bool_rel EQ, ";
        else if (binaryExpr->operation->kind == IR::OpNotEqual)
            mnemonic = "_const_bool_rel NE, ";
        else if (binaryExpr->operation->kind == IR::OpGreater)
            mnemonic = "_const_bool_rel GT, ";
        else if (binaryExpr->operation->kind == IR::OpLess)
            mnemonic = "_const_bool_rel LT, ";
        else if (binaryExpr->operation->kind == IR::OpGreaterEqual)
            mnemonic = "_const_bool_rel GE, ";
        else if (binaryExpr->operation->kind == IR::OpLessEqual)
            mnemonic = "_const_bool_rel LE, ";
        else if (binaryExpr->operation->kind == IR::OpLogicalAnd)
            mnemonic = "_const_bool_and";
        else if (binaryExpr->operation->kind == IR::OpLogicalOr)
            mnemonic = "_const_bool_or";
        out.Add("%s %s, %s, %s", mnemonic, target.name.c_str(), left.name.c_str(), right.name.c_str());
        goto return_target;
    }
    if (expr->kind == IR::ExprRegister &&
        static_cast<Reg_Data *>(expr)->type->kind == IR::TypeFloat)
    {
        Reg_Data *sourceReg = static_cast<Reg_Data *>(expr);
        const MLGameString &regName = sourceReg->name;
        const char *component =
            ComponentSuffix(static_cast<Float_Data *>(sourceReg->type)->selectedComponents);
        return Register(MLTempString("%s%s", regName.c_str(), component), 0);
    }
    if (expr->kind == IR::ExprRegister)
    {
        Reg_Data *sourceReg = static_cast<Reg_Data *>(expr);
        const MLGameString &regName = sourceReg->name;
        return Register(regName, 0);
    }
    if (expr->kind == IR::ExprMemory && ConstAdd(static_cast<Mem_Data *>(expr)->address))
    {
        Mem_Data *memoryExpr = static_cast<Mem_Data *>(expr);
        Type_Data *const &type = memoryExpr->type;
        BinOp_Data *addressExpr = static_cast<BinOp_Data *>(memoryExpr->address);
        Expr_Data *const &lhs = addressExpr->left;
        ConstExpr_Data *rhs = static_cast<ConstExpr_Data *>(addressExpr->right);
        Type_Data *const &constantType = rhs->type;
        Expr_Data *const &constantValue = rhs->expr;
        Register base = AssembleExprReg(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone),
                                        lhs, out, MemoryChannels(type));
        Expr_Data *copy = VUC_OWN(new ConstExpr_Data(constantType, constantValue));
        Register offset =
            Assemble(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone), copy, out);
        out.Add("lq%s %s, %s(%s)", Suffix(MemoryChannels(type)), target.name.c_str(),
                offset.name.c_str(), base.name.c_str());
        const char *component = ComponentSuffix(Component(type));
        return Register(MLTempString("%s%s", target.name.c_str(), component), 0);
    }
    if (expr->kind == IR::ExprMemory)
    {
        Mem_Data *memoryExpr = static_cast<Mem_Data *>(expr);
        Type_Data *const &type = memoryExpr->type;
        Expr_Data *const &address = memoryExpr->address;
        Register base = AssembleExprReg(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone),
                                        address, out, MemoryChannels(type));
        out.Add("lq%s %s, 0(%s)", Suffix(MemoryChannels(type)), target.name.c_str(),
                base.name.c_str());
        const char *component = ComponentSuffix(Component(type));
        return Register(MLTempString("%s%s", target.name.c_str(), component), 0);
    }
    if (expr->kind == IR::ExprCall)
    {
        FunCall_Data *functionCall = static_cast<FunCall_Data *>(expr);
        const MLGameString &calleeName = functionCall->name;
        ASTNodeList<Expr_Data *> &args = functionCall->args;
        const FunCallInfo &info = functionCall->info;
        return AssembleFunCall(info, target, calleeName, args, out);
    }
return_target:
    return target;
}

namespace IR
{
struct Fragment_Data;
} // namespace IR
#include "IRModules.h"
static void Assemble(IR::Fragment_Data *frag, InstructionList &instructions);

static void Assemble(IR::Fragment_Data *fragment, InstructionList &instructions)
{
    if (fragment->kind == IR::FragmentFunction)
    {
        {
            IR::FragFunction_Data *macro = static_cast<IR::FragFunction_Data *>(fragment);
            const ASTNodeList<MLGameString> &parameters = macro->params;
            IR::Stmt_Data *const &statement = macro->body;
            const MLGameString &endingLabel = macro->exit;
            const MLGameString &macroName = macro->name;
            if (!statement)
                return;
            MLTempString space(" ");
            MLTempString prefix(".macro ");
            MLTempString line = MLTempString("%s%s", prefix.text, macroName.c_str()) + space;
            for (int i = 0; i < parameters.length; ++i)
            {
                MLTempString parameter("%s%s", parameters.entries[i].c_str(), " ");
                line += parameter;
            }
            instructions.Add(line.text);
            Assemble(statement, instructions);
            instructions.AddL(endingLabel);
            instructions.Add(".endm");
            return;
        }
    }
    if (fragment->kind == IR::FragmentConstant)
    {
        {
            IR::FragConstant_Data *assignment = static_cast<IR::FragConstant_Data *>(fragment);
            const MLGameString &name = assignment->name;
            const MLGameString &value = assignment->value;
            instructions.Add("%s .assign %s", name.c_str(), value.c_str());
            return;
        }
    }
    if (fragment->kind == IR::FragmentImport)
    {

        instructions.Add(".include \"%s.i\"",
                         static_cast<IR::FragImport_Data *>(fragment)->name.c_str());
        return;
    }
}

static inline unsigned Channels(Type_Data *type)
{
    if (type->kind == IR::TypeFloat4)
        return static_cast<Float4_Data *>(type)->channels;
    if (type->kind == IR::TypeFloat)
        return static_cast<Float_Data *>(type)->selectedComponents;
    return IR::ChannelAll;
}
static inline const char *AssignSuffix(unsigned mask)
{
    if (mask == IR::ChannelAll || mask == IR::ChannelNone)
        return "";
    MLTempString channels(".");
    channels += MLTempString(mask & IR::ChannelX ? "x" : "");
    channels += MLTempString(mask & IR::ChannelY ? "y" : "");
    channels += MLTempString(mask & IR::ChannelZ ? "z" : "");
    channels += MLTempString(mask & IR::ChannelW ? "w" : "");
    return channels.text;
}
static inline bool ConstantAdd(Expr_Data *expression)
{
    return expression->kind == IR::ExprBinary &&
           static_cast<BinOp_Data *>(expression)->operation->kind == IR::OpAdd &&
           static_cast<BinOp_Data *>(expression)->right->kind == IR::ExprConstant;
}
static inline bool IsFloatCast(Expr_Data *expression)
{
    return expression->kind == IR::ExprUnary &&
           static_cast<UnOp_Data *>(expression)->operation->kind == IR::UnaryFloatCast;
}
static inline __attribute__((always_inline)) Register
ScalarValue(const MLGameString &registerName, Expr_Data *const &expression, InstructionList &out)
{
    const Register &target = Register(registerName, 0);
    Register result = Assemble(target, expression, out);
    return result;
}
static inline __attribute__((always_inline)) void
AssembleRegisterTarget(const MLGameString &registerName, Type_Data *const &type,
                       Expr_Data *const &expression, InstructionList &out)
{
    const Register &target = Register(registerName, Channels(type));
    AssembleExprReg(target, expression, out, IR::ChannelAll);
}
static inline __attribute__((always_inline)) Expr_Data *CopyReg(const MLGameString &registerName,
                                                                Type_Data *valueType)
{
    return VUC_OWN(new Reg_Data(registerName, valueType));
}
static inline __attribute__((always_inline)) Expr_Data *
CopyVectorReg(const MLGameString &registerName, const Float4_Data &vectorType)
{
    const Float4_Data &type = vectorType;
    Float4_Data *copiedType = VUC_OWN(new Float4_Data(type));
    return CopyReg(registerName, copiedType);
}
static inline __attribute__((always_inline)) unsigned TypeChannels(Type_Data &valueType)
{
    if (valueType.kind == IR::TypeFloat4)
        return static_cast<Float4_Data *>(&valueType)->channels;
    if (valueType.kind == IR::TypeFloat)
        return static_cast<Float_Data *>(&valueType)->selectedComponents;
    return IR::ChannelAll;
}
static inline __attribute__((always_inline)) bool
MatchInteger(Mem_Data *destination, Assign_Data *assignment, Type_Data *const *&matchedType,
             Expr_Data *const *&baseAddress, Expr_Data *const *&operand)
{
    Expr_Data *sourceExpr = assignment->right;
    if (sourceExpr->kind != IR::ExprUnary)
        return false;
    UnOp_Data *unaryExpr = static_cast<UnOp_Data *>(sourceExpr);
    if (unaryExpr->operation->kind != IR::UnaryFloatCast)
        return false;
    matchedType = &destination->type;
    baseAddress = &destination->address;
    operand = &unaryExpr->expr;
    return true;
}
static void AssembleAssign(IR::Stmt_Data *stmt, InstructionList &out)
{
    if (stmt->kind == IR::StmtAssign &&
        static_cast<Assign_Data *>(stmt)->left->kind == IR::ExprRegister)
    {
        Assign_Data *assignment = static_cast<Assign_Data *>(stmt);
        Reg_Data *destinationReg = static_cast<Reg_Data *>(assignment->left);
        Type_Data *type = destinationReg->type;
        if (type->kind == IR::TypeArray && assignment->right->kind == IR::ExprRegister &&
            static_cast<Reg_Data *>(assignment->right)->type->kind == IR::TypeArray)
        {
            Reg_Data *sourceReg = static_cast<Reg_Data *>(assignment->right);
            const MLGameString &destName = destinationReg->name;
            const MLGameString &sourceName = sourceReg->name;
            const char *source = sourceName.c_str();
            const char *dest = destName.c_str();
            out.Add("_GenericArrayCopy %s, %s, %d", dest, source,
                    static_cast<Array_Data *>(type)->count);
            return;
        }
    }
    if (stmt->kind == IR::StmtAssign &&
        static_cast<Assign_Data *>(stmt)->left->kind == IR::ExprRegister)
    {
        Assign_Data *assignment = static_cast<Assign_Data *>(stmt);
        Reg_Data *destinationReg = static_cast<Reg_Data *>(assignment->left);
        Type_Data *type = destinationReg->type;
        if (type->kind == IR::TypeArray && ConstantAdd(assignment->right))
        {
            const MLGameString &destName = destinationReg->name;
            BinOp_Data *sourceBinaryExpr = static_cast<BinOp_Data *>(assignment->right);
            ConstExpr_Data *constant = static_cast<ConstExpr_Data *>(sourceBinaryExpr->right);
            Expr_Data *offset = VUC_OWN(new ConstExpr_Data(*constant));
            Register offs =
                Assemble(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone), offset, out);
            Register base =
                AssembleExprReg(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone),
                                sourceBinaryExpr->left, out, IR::ChannelAll);
            const char *offsetText = offs.name.c_str();
            const char *baseText = base.name.c_str();
            const char *dest = destName.c_str();
            out.Add("_GenericArrayLoad %s, %s, %s, %d", dest, baseText, offsetText,
                    static_cast<Array_Data *>(type)->count);
            return;
        }
    }
    if (stmt->kind == IR::StmtAssign &&
        static_cast<Assign_Data *>(stmt)->left->kind == IR::ExprRegister)
    {
        Assign_Data *assignment = static_cast<Assign_Data *>(stmt);
        Reg_Data *destinationReg = static_cast<Reg_Data *>(assignment->left);
        Type_Data *type = destinationReg->type;
        if (type->kind == IR::TypeArray)
        {
            const MLGameString &destName = destinationReg->name;
            Register base =
                AssembleExprReg(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone),
                                assignment->right, out, IR::ChannelAll);
            const char *baseText = base.name.c_str();
            const char *dest = destName.c_str();
            out.Add("_GenericArrayLoad %s, %s, 0, %d", dest, baseText,
                    static_cast<Array_Data *>(type)->count);
            return;
        }
    }
    if (stmt->kind == IR::StmtAssign &&
        static_cast<Assign_Data *>(stmt)->left->kind == IR::ExprMemory)
    {
        Assign_Data *assignment = static_cast<Assign_Data *>(stmt);
        Mem_Data *memoryExpr = static_cast<Mem_Data *>(assignment->left);
        if (ConstantAdd(memoryExpr->address) && IsFloatCast(assignment->right))
        {
            BinOp_Data *addressExpr = static_cast<BinOp_Data *>(memoryExpr->address);
            Type_Data *const &type = memoryExpr->type;
            Expr_Data *const &baseExpr = addressExpr->left;
            Expr_Data *const &operand = static_cast<UnOp_Data *>(assignment->right)->expr;
            ConstExpr_Data *constantExpr = static_cast<ConstExpr_Data *>(addressExpr->right);
            Expr_Data *offset = VUC_OWN(new ConstExpr_Data(*constantExpr));
            const Register &offs =
                Assemble(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone), offset, out);

            const Register &value =
                AssembleExprReg(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone), operand,
                                out, Channels(memoryExpr->type));
            Register base =
                AssembleExprReg(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone), baseExpr,
                                out, IR::ChannelAll);
            const char *baseText = base.name.c_str();
            const char *offsetText = offs.name.c_str();
            const char *valueText = value.name.c_str();
            out.Add("isw%s %s, %s(%s)", AssignSuffix(Channels(type)), valueText, offsetText,
                    baseText);
            return;
        }
    }
    if (stmt->kind == IR::StmtAssign &&
        static_cast<Assign_Data *>(stmt)->left->kind == IR::ExprMemory)
    {
        Assign_Data *assignment = static_cast<Assign_Data *>(stmt);
        Mem_Data *memoryExpr = static_cast<Mem_Data *>(assignment->left);
        Type_Data *const *matchedType;
        Expr_Data *const *matchedBase;
        Expr_Data *const *matchedOperand;
        if (MatchInteger(memoryExpr, assignment, matchedType, matchedBase, matchedOperand))
        {
            Type_Data *const &type = *matchedType;
            Expr_Data *const &baseExpr = *matchedBase;
            Expr_Data *const &operand = *matchedOperand;
            const Register &value =
                AssembleExprReg(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone), operand,
                                out, Channels(memoryExpr->type));
            Register base =
                AssembleExprReg(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone), baseExpr,
                                out, IR::ChannelAll);
            const char *baseText = base.name.c_str();
            const char *valueText = value.name.c_str();
            out.Add("isw%s %s, 0(%s)", AssignSuffix(Channels(type)), valueText, baseText);
            return;
        }
    }
    if (stmt->kind == IR::StmtAssign &&
        static_cast<Assign_Data *>(stmt)->left->kind == IR::ExprMemory)
    {
        Assign_Data *assignment = static_cast<Assign_Data *>(stmt);
        Mem_Data *memoryExpr = static_cast<Mem_Data *>(assignment->left);

        if (ConstantAdd(memoryExpr->address))
        {
            BinOp_Data *addressExpr = static_cast<BinOp_Data *>(memoryExpr->address);
            ConstExpr_Data *constant = static_cast<ConstExpr_Data *>(addressExpr->right);
            Type_Data *const &type = memoryExpr->type;
            Expr_Data *const &baseExpr = addressExpr->left;
            Expr_Data *const &right = assignment->right;
            Expr_Data *offset = VUC_OWN(new ConstExpr_Data(*constant));
            const Register &offs =
                Assemble(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone), offset, out);
            unsigned mask = Channels(memoryExpr->type);
            unsigned channel = Channels(type);
            const Register &value = AssembleExprReg(
                Register(InstructionList::GenTmp("tmp"), channel), right, out, mask);
            Register base =
                AssembleExprReg(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone), baseExpr,
                                out, IR::ChannelAll);
            out.Add("sq%s %s, %s(%s)", AssignSuffix(Channels(type)), value.name.c_str(),
                    offs.name.c_str(), base.name.c_str());
            return;
        }
    }
    if (stmt->kind == IR::StmtAssign)
    {
        Assign_Data *assignment = static_cast<Assign_Data *>(stmt);
        if (assignment->left->kind == IR::ExprMemory)
        {
            Mem_Data *memoryExpr = static_cast<Mem_Data *>(assignment->left);
            Type_Data *const &type = memoryExpr->type;
            Expr_Data *const &baseExpr = memoryExpr->address;
            Expr_Data *const &right = assignment->right;
            const unsigned mask = TypeChannels(*memoryExpr->type);
            const unsigned channel = TypeChannels(*type);
            const Register &value = AssembleExprReg(
                Register(InstructionList::GenTmp("tmp"), channel), right, out, mask);
            Register base =
                AssembleExprReg(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone), baseExpr,
                                out, IR::ChannelAll);
            const char *baseText = base.name.c_str();
            const char *valueText = value.name.c_str();
            out.Add("sq%s %s, 0(%s)", AssignSuffix(Channels(type)), valueText, baseText);
            return;
        }
        if (assignment->left->kind == IR::ExprRegister &&
            static_cast<Reg_Data *>(assignment->left)->type->kind == IR::TypeFloat4 &&
            assignment->right->kind == IR::ExprRegister &&
            static_cast<Reg_Data *>(assignment->right)->type->kind == IR::TypeFloat4)
        {
            Reg_Data *destinationReg = static_cast<Reg_Data *>(assignment->left),
                     *sourceReg = static_cast<Reg_Data *>(assignment->right);
            Float4_Data *destinationType = static_cast<Float4_Data *>(destinationReg->type);
            Type_Data *const &rightType = sourceReg->type;
            const MLGameString &destinationName = destinationReg->name;
            const MLGameString &sourceName = sourceReg->name;
            if (static_cast<Float4_Data *>(rightType)->selectedComponents)
            {
                AssembleExprReg(Register(destinationName, 0),
                                CopyVectorReg(sourceName, *static_cast<Float4_Data *>(rightType)),
                                out, destinationType->channels);
            }
            else
                out.Add("move%s %s, %s", AssignSuffix(destinationType->channels),
                        destinationName.c_str(), sourceName.c_str());
            return;
        }
    }
    if (stmt->kind == IR::StmtAssign &&
        static_cast<Assign_Data *>(stmt)->left->kind == IR::ExprRegister)
    {
        Assign_Data *assignment = static_cast<Assign_Data *>(stmt);
        Reg_Data *destinationReg = static_cast<Reg_Data *>(assignment->left);
        Type_Data *leftType = destinationReg->type;
        if (leftType->kind == IR::TypeFloat && assignment->right->kind == IR::ExprRegister &&
            static_cast<Reg_Data *>(assignment->right)->type->kind == IR::TypeFloat)
        {
            Reg_Data *sourceReg = static_cast<Reg_Data *>(assignment->right);
            Float_Data *sourceType = static_cast<Float_Data *>(sourceReg->type);
            const MLGameString &destinationName = destinationReg->name;
            const MLGameString &sourceName = sourceReg->name;
            Float_Data *destinationType =
                VUC_OWN(new Float_Data(static_cast<Float_Data *>(leftType)->selectedComponents));
            const Register &dst = Register(destinationName, destinationType->selectedComponents);
            Float_Data *copyType = VUC_OWN(new Float_Data(sourceType->selectedComponents));
            const Register &value =
                Assemble(Register(sourceName, 0), CopyReg(sourceName, copyType), out);
            BroadcastMove(dst, value, out);
            return;
        }
    }
    if (stmt->kind == IR::StmtAssign &&
        static_cast<Assign_Data *>(stmt)->left->kind == IR::ExprRegister)
    {
        Assign_Data *assignment = static_cast<Assign_Data *>(stmt);
        Reg_Data *destinationReg = static_cast<Reg_Data *>(assignment->left);
        if (assignment->right->kind == IR::ExprRegister)
        {
            const MLGameString &destinationName = destinationReg->name,
                               &sourceName = static_cast<Reg_Data *>(assignment->right)->name;
            const char *source = sourceName.c_str();
            const char *dest = destinationName.c_str();
            out.Add("iadd %s, vi00, %s", dest, source);
            return;
        }
    }
    if (stmt->kind == IR::StmtAssign)
    {
        Assign_Data *assignment = static_cast<Assign_Data *>(stmt);
        if (assignment->left->kind == IR::ExprRegister)
        {
            Reg_Data *destinationReg = static_cast<Reg_Data *>(assignment->left);
            const MLGameString &destinationName = destinationReg->name;
            Expr_Data *const &right = assignment->right;
            AssembleRegisterTarget(destinationName, destinationReg->type, right, out);
        }
        else if (assignment->left->kind == IR::ExprConstant &&
                 static_cast<ConstExpr_Data *>(assignment->left)->expr->kind == IR::ExprLiteral)
        {
            Literal_Data *literalExpr =
                static_cast<Literal_Data *>(static_cast<ConstExpr_Data *>(assignment->left)->expr);
            const MLGameString &literal = literalExpr->value;
            const char *valueText =
                Assemble(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone),
                         assignment->right, out)
                    .name.c_str();
            out.Add("%s .equ %s", literal.c_str(), valueText);
        }
    }
}

static inline __attribute__((always_inline)) IR::ConstExpr_Data *CloneConstant(IR::Expr_Data *expr)
{
    using namespace IR;
    return VUC_OWN(new ConstExpr_Data(*static_cast<ConstExpr_Data *>(expr)));
}
static inline __attribute__((always_inline)) IR::Register
AssembleDoCondition(IR::Expr_Data *const &expr, InstructionList &out)
{
    using namespace IR;
    const Register &target = Register(InstructionList::GenTmp("tmp"), IR::ChannelNone);
    Register result = Assemble(target, expr, out);
    return result;
}
static void Assemble(IR::Stmt_Data *stmt, InstructionList &out)
{
#ifdef REVCL_VUC_NATIVE_ABI
    // Translation represents an empty block as a null statement.
    if (!stmt) return;
#endif
    using namespace IR;
    if (stmt->kind == IR::StmtIf)
    {
        If_Data *conditional = static_cast<If_Data *>(stmt);
        Expr_Data *conditionExpr = conditional->condition;
        if (__builtin_expect(conditionExpr->kind == IR::ExprConstant, 0))
        {
            out.AddLineComment(conditional->line);
            {
                Register target(InstructionList::GenTmp("tmp"), 0);
                Register condition = Assemble(target, CloneConstant(conditionExpr), out);
                out.Add(".aif %s NE 0", condition.name.c_str());
            }
            Assemble(conditional->body, out);
            if (conditional->otherwise)
            {
                out.Add(".aelse");
                Assemble(conditional->otherwise, out);
            }
            out.Add(".aendi");
            return;
        }
        out.AddLineComment(conditional->line);
        MLGameString otherwise = InstructionList::GenLabel("ELSE_BRANCH");
        MLGameString finish = InstructionList::GenLabel("END_IF");
        {
            const Register &condition =
                AssembleExprReg(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone),
                                conditional->condition, out, IR::ChannelAll);
            out.AddB("ibeq %s, vi00, %s", condition.name.c_str(), otherwise.c_str());
        }
        Assemble(conditional->body, out);
        if (conditional->otherwise)
            out.AddB("b %s", finish.c_str());
        out.AddL(otherwise);
        if (conditional->otherwise)
        {
            Assemble(conditional->otherwise, out);
            out.AddL(finish);
        }
    }
    else if (stmt->kind == IR::StmtDo)
    {
        Do_Data *doLoop = static_cast<Do_Data *>(stmt);
        const MLGameString &exit = doLoop->exit;
        out.AddLineComment(doLoop->line);
        MLGameString start = InstructionList::GenLabel("DO_START");
        out.AddL(start);
        Assemble(doLoop->body, out);
        out.AddLineComment(doLoop->line);
        const Register &condition = AssembleDoCondition(doLoop->condition, out);
        out.AddB("ibne %s, vi00, %s", condition.name.c_str(), start.c_str());
        out.AddL(exit);
    }
    else if (stmt->kind == IR::StmtFor)
    {
        For_Data *forLoop = static_cast<For_Data *>(stmt);
        const MLGameString &exit = forLoop->exit;
        out.AddLineComment(forLoop->line);
        Stmt_Data *initialStmt = forLoop->initial;
        if (__builtin_expect(initialStmt != 0, 0))
            Assemble(initialStmt, out);
        MLGameString start = InstructionList::GenLabel("FOR_START");
        out.AddL(start);
        if (__builtin_expect(forLoop->condition != 0, 0))
        {
            {
                const Register &condition =
                    Assemble(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone),
                             forLoop->condition, out);
                const MLGameString &conditionName = condition.name;
                out.AddB("ibeq %s, vi00, %s", conditionName.c_str(), exit.c_str());
            }
        }
        Assemble(forLoop->body, out);
        if (__builtin_expect(forLoop->step != 0, 0))
            Assemble(forLoop->step, out);
        out.AddB("b %s", start.c_str());
        out.AddL(exit);
    }
    else if (stmt->kind == IR::StmtAssign)
    {
        Assign_Data *assignment = static_cast<Assign_Data *>(stmt);
        out.AddLineComment(assignment->line);
        AssembleAssign(stmt, out);
    }
    else if (stmt->kind == IR::StmtCall)
    {
        FunCallStmt_Data *callStatement = static_cast<FunCallStmt_Data *>(stmt);
        const MLGameString &name = callStatement->name;
        ASTNodeList<Expr_Data *> &args = callStatement->args;
        const FunCallInfo &info = callStatement->info;
        out.AddLineComment(callStatement->line);
        AssembleFunCall(info, Register(InstructionList::GenTmp("dud_ret_val"), 0), name, args, out);
    }
    else if (stmt->kind == IR::StmtJump)
    {
        Jump_Data *jumpStatement = static_cast<Jump_Data *>(stmt);
        const MLGameString &label = jumpStatement->label;
        out.AddLineComment(jumpStatement->line);
        out.Add("b %s", label.c_str());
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
            } else Assemble(item, out);
        }
#else
        Seq_Data *sequence = static_cast<Seq_Data *>(stmt);
        Assemble(sequence->first, out);
        Assemble(sequence->second, out);
#endif
    }
    else if (stmt->kind == IR::StmtInlineAsm)
    {
        Asm_Data *assembly = static_cast<Asm_Data *>(stmt);
        MLGameString &text = assembly->text;
        std::vector<AsmVariable> &variables = assembly->variables;
        out.AddLineComment(assembly->line);
        GenInlineAsm(text, variables, out);
    }
}

void AssembleModule(IR::Module_Data *module, InstructionList &instructions)
{
    if (module->kind)
        return;
    ASTNodeList<IR::Fragment_Data *> &fragments =
        static_cast<IR::OrdModule_Data *>(module)->fragments;
    for (int i = 0; i < fragments.length; ++i)
    {
        IR::Fragment_Data **entries = fragments.entries;
        Assemble(entries[i], instructions);
    }
}
