#include "CompilationStorage.h"
#include "IRKinds.h"
#include "MLGameString.h"
#include <iostream>
#include <cctype>
#include <cstdlib>
#include <new>

#include "ASTNodeList.h"

#include "IRTypes.h"
#include "IROperators.h"
#include "IRExpression.h"
#include "IRUnaryOperators.h"
#include "IRExpressions.h"
#include "IRBinaryExpression.h"
#include "IRCallInfo.h"
#include "IRRegister.h"

#include "Instruction.h"

IR::Register Assemble(const IR::Register &, IR::Expr_Data *, InstructionList &);
IR::Register AssembleExprReg(const IR::Register &, IR::Expr_Data *, InstructionList &, int);
IR::Register AssembleBinOp(const IR::Register &, IR::Expr_Data *, InstructionList &);
IR::Register AssembleFunCall(const IR::FunCallInfo &, const IR::Register &, const MLGameString &,
                             ASTNodeList<IR::Expr_Data *> &, InstructionList &);
IR::Register BroadcastMove(const IR::Register &, const IR::Register &, InstructionList &);
extern bool error;
extern "C" long __strtol_internal(const char *, char **, int, int);

inline __attribute__((noinline)) IR::Type_Data *GetOpType(IR::Expr_Data *expr)
{
    if (expr->kind == IR::ExprBinary)
    {
        IR::Operator_Data *binaryOperator = static_cast<IR::BinOp_Data *>(expr)->operation;
        if (binaryOperator->kind == IR::OpMultiply)
            return static_cast<IR::Mul_Data *>(binaryOperator)->type;
        if (binaryOperator->kind == IR::OpAdd)
            return static_cast<IR::Add_Data *>(binaryOperator)->type;
        if (binaryOperator->kind == IR::OpSubtract)
            return static_cast<IR::Sub_Data *>(binaryOperator)->type;
        if (binaryOperator->kind == IR::OpDivide)
            return static_cast<IR::Div_Data *>(binaryOperator)->type;
        if (binaryOperator->kind == IR::OpEqual)
            return static_cast<IR::Eq_Data *>(binaryOperator)->type;
        if (binaryOperator->kind == IR::OpNotEqual)
            return static_cast<IR::NEq_Data *>(binaryOperator)->type;
        if (binaryOperator->kind == IR::OpGreater)
            return static_cast<IR::Gt_Data *>(binaryOperator)->type;
        if (binaryOperator->kind == IR::OpLess)
            return static_cast<IR::Lt_Data *>(binaryOperator)->type;
        if (binaryOperator->kind == IR::OpGreaterEqual)
            return static_cast<IR::Gte_Data *>(binaryOperator)->type;
        if (binaryOperator->kind == IR::OpLessEqual)
            return static_cast<IR::Lte_Data *>(binaryOperator)->type;
    }
    return VUC_OWN(new IR::UInt_Data());
}

inline __attribute__((noinline)) bool IsAccumulatorable(IR::Operator_Data *op_base)
{
    IR::Operator_Data *binaryOperator = op_base;
    int operatorKind = binaryOperator->kind;
    if (__builtin_expect(operatorKind == IR::OpMultiply, 0))
    {
        if (static_cast<IR::Mul_Data *>(binaryOperator)->type->kind != IR::TypeFloat4)
            goto next_case11;
        return true;
    }
next_case11:
    if (__builtin_expect(operatorKind == IR::OpAdd, 0))
    {
        if (static_cast<IR::Add_Data *>(binaryOperator)->type->kind == IR::TypeFloat4)
            return true;
    }
    if (operatorKind == IR::OpSubtract)
    {
        if (__builtin_expect(
                static_cast<IR::Sub_Data *>(binaryOperator)->type->kind == IR::TypeFloat4, 0))
            return true;
    }
    return false;
}

using namespace IR;

static inline __attribute__((always_inline)) const char *Suffix(unsigned mask)
{
    if (mask == IR::ChannelAll || mask == IR::ChannelNone)
        return "";
    MLTempString suffix(".");
    suffix += MLTempString(mask & IR::ChannelX ? "x" : "");
    suffix += MLTempString(mask & IR::ChannelY ? "y" : "");
    suffix += MLTempString(mask & IR::ChannelZ ? "z" : "");
    suffix += MLTempString(mask & IR::ChannelW ? "w" : "");
    return suffix.text;
}
static inline bool EqLit(const MLGameString &literal, const char *lit)
{
    return literal == MLGameString(lit, false);
}
static inline __attribute__((always_inline)) void
EmitCompare(const Register &target, Expr_Data *&leftArg, Expr_Data *&rightArg, InstructionList &out,
            const char *opcode)
{
    MLTempString branch(opcode);
    Expr_Data *left = leftArg;
    Expr_Data *right = rightArg;
    Type_Data *operandType = VUC_OWN(new Float_Data(1));
    Operator_Data *binaryOperator = VUC_OWN(new Sub_Data(operandType));
    Expr_Data *diff = VUC_OWN(new BinOp_Data(binaryOperator, left, right));
    Assemble(Register(InstructionList::GenTmp("cmp"), IR::ChannelX), diff, out);
    MLGameString yes = InstructionList::GenLabel("CMP_TRUE");
    MLGameString end = InstructionList::GenLabel("CMP_END");
    out.Add("%s %s", branch.text, yes.c_str());
    out.Add("iaddiu %s, vi00, 0", target.name.c_str());
    out.AddB("b %s", end.c_str());
    out.AddL(yes);
    out.Add("iaddiu %s, vi00, 1", target.name.c_str());
    out.AddL(end);
}
static inline __attribute__((always_inline)) void
EmitOrdinary(const Register &target, Expr_Data *&left, Expr_Data *&right, InstructionList &out,
             const char *format, unsigned mask, bool flag = false)
{
    MLTempString opcode(format, Suffix(mask));
    Expr_Data *lExpr = left;
    Expr_Data *rExpr = right;
    unsigned lChannels = target.channels;
    Register leftRegister = AssembleExprReg(Register(InstructionList::GenTmp("tmp"), lChannels),
                                            lExpr, out, IR::ChannelAll);
    unsigned rChannels = target.channels;
    Register rightRegister =
        flag ? Assemble(Register("q", rChannels), rExpr, out)
             : Assemble(Register(InstructionList::GenTmp("tmp"), rChannels), rExpr, out);
    out.Add("%s %s, %s, %s", opcode.text, target.name.c_str(), leftRegister.name.c_str(),
            rightRegister.name.c_str());
}
static inline __attribute__((always_inline)) void
EmitAccumulator(const Register &target, BinOp_Data *acc, BinOp_Data *mul, Float4_Data *vectorType,
                InstructionList &out, const char *format)
{
    unsigned lChannels = target.channels;
    Register leftRegister =
        Assemble(Register(InstructionList::GenTmp("tmp"), lChannels), mul->left, out);
    unsigned rChannels = target.channels;
    Register rightRegister =
        Assemble(Register(InstructionList::GenTmp("tmp"), rChannels), mul->right, out);
    Expr_Data *copy = VUC_OWN(new BinOp_Data(acc->operation, acc->left, acc->right));
    AssembleExprReg(Register("acc", vectorType->channels), copy, out, IR::ChannelAll);
    out.Add(format, Suffix(vectorType->channels), target.name.c_str(), leftRegister.name.c_str(),
            rightRegister.name.c_str());
}
IR::Register AssembleBinOpFloat4(const IR::Register &target, IR::Expr_Data *expr,
                                 InstructionList &out)
{
    if (expr->kind == IR::ExprBinary)
    {
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(expr);
        if (binaryExpr->operation->kind == IR::OpAdd)
        {
            Type_Data *operandType = static_cast<Add_Data *>(binaryExpr->operation)->type;
            if (operandType->kind == IR::TypeFloat4)
            {
                Expr_Data *acc = binaryExpr->left;
                if (acc->kind == IR::ExprBinary)
                {
                    Expr_Data *mul = binaryExpr->right;
                    if (mul->kind == IR::ExprBinary)
                    {
                        Operator_Data *mop = static_cast<BinOp_Data *>(mul)->operation;
                        if (mop->kind == IR::OpMultiply &&
                            static_cast<Mul_Data *>(mop)->type->kind == IR::TypeFloat4)
                        {
                            if (IsAccumulatorable(static_cast<BinOp_Data *>(acc)->operation))
                            {
                                EmitAccumulator(target, static_cast<BinOp_Data *>(acc),
                                                static_cast<BinOp_Data *>(mul),
                                                static_cast<Float4_Data *>(operandType), out,
                                                "madd%s %s, %s, %s");
                                return target;
                            }
                            goto after_acc;
                        }
                    }
                }
            }
        }
    }
    if (expr->kind == IR::ExprBinary)
    {
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(expr);
        if (binaryExpr->operation->kind == IR::OpSubtract)
        {
            Type_Data *operandType = static_cast<Sub_Data *>(binaryExpr->operation)->type;
            if (operandType->kind == IR::TypeFloat4)
            {
                Expr_Data *acc = binaryExpr->left;
                if (acc->kind == IR::ExprBinary)
                {
                    Expr_Data *mul = binaryExpr->right;
                    if (mul->kind == IR::ExprBinary)
                    {
                        Operator_Data *mop = static_cast<BinOp_Data *>(mul)->operation;
                        if (mop->kind == IR::OpMultiply &&
                            static_cast<Mul_Data *>(mop)->type->kind == IR::TypeFloat4)
                        {
                            if (IsAccumulatorable(static_cast<BinOp_Data *>(acc)->operation))
                            {
                                EmitAccumulator(target, static_cast<BinOp_Data *>(acc),
                                                static_cast<BinOp_Data *>(mul),
                                                static_cast<Float4_Data *>(operandType), out,
                                                "msub%s %s, %s, %s");
                                return target;
                            }
                        }
                    }
                }
            }
        }
    }
after_acc:
    if (expr->kind == IR::ExprBinary)
    {
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(expr);
        if (binaryExpr->operation->kind == IR::OpMultiply &&
            static_cast<Mul_Data *>(binaryExpr->operation)->type->kind == IR::TypeFloat4)
        {
            EmitOrdinary(
                target, binaryExpr->left, binaryExpr->right, out, "mul%s",
                static_cast<Float4_Data *>(static_cast<Mul_Data *>(binaryExpr->operation)->type)
                    ->channels);
            return target;
        }
    }
    if (expr->kind == IR::ExprBinary)
    {
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(expr);
        if (binaryExpr->operation->kind == IR::OpAdd &&
            static_cast<Add_Data *>(binaryExpr->operation)->type->kind == IR::TypeFloat4)
        {
            EmitOrdinary(
                target, binaryExpr->left, binaryExpr->right, out, "add%s",
                static_cast<Float4_Data *>(static_cast<Add_Data *>(binaryExpr->operation)->type)
                    ->channels);
            return target;
        }
    }
    if (expr->kind == IR::ExprBinary)
    {
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(expr);
        if (binaryExpr->operation->kind == IR::OpSubtract &&
            static_cast<Sub_Data *>(binaryExpr->operation)->type->kind == IR::TypeFloat4)
        {
            EmitOrdinary(
                target, binaryExpr->left, binaryExpr->right, out, "sub%s",
                static_cast<Float4_Data *>(static_cast<Sub_Data *>(binaryExpr->operation)->type)
                    ->channels);
            return target;
        }
    }
    if (expr->kind == IR::ExprBinary)
    {
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(expr);
        if (binaryExpr->operation->kind == IR::OpMultiply &&
            static_cast<Mul_Data *>(binaryExpr->operation)->type->kind == IR::TypeFloat)
        {
            EmitOrdinary(target, binaryExpr->left, binaryExpr->right, out, "mul%s",
                         target.channels);
            return target;
        }
    }
    if (expr->kind == IR::ExprBinary)
    {
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(expr);
        if (binaryExpr->operation->kind == IR::OpAdd &&
            static_cast<Add_Data *>(binaryExpr->operation)->type->kind == IR::TypeFloat)
        {
            EmitOrdinary(target, binaryExpr->left, binaryExpr->right, out, "add%s",
                         target.channels);
            return target;
        }
    }
    if (expr->kind == IR::ExprBinary)
    {
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(expr);
        if (binaryExpr->operation->kind == IR::OpSubtract &&
            static_cast<Sub_Data *>(binaryExpr->operation)->type->kind == IR::TypeFloat)
        {
            EmitOrdinary(target, binaryExpr->left, binaryExpr->right, out, "sub%s",
                         target.channels);
            return target;
        }
    }
    if (expr->kind == IR::ExprBinary)
    {
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(expr);
        if (binaryExpr->operation->kind == IR::OpDivide &&
            static_cast<Div_Data *>(binaryExpr->operation)->type->kind == IR::TypeFloat &&
            binaryExpr->left->kind == IR::ExprConstant &&
            static_cast<ConstExpr_Data *>(binaryExpr->left)->type->kind == IR::TypeFloat &&
            static_cast<ConstExpr_Data *>(binaryExpr->left)->expr->kind == IR::ExprLiteral &&
            EqLit(
                static_cast<ConstLit_Data *>(static_cast<ConstExpr_Data *>(binaryExpr->left)->expr)
                    ->value,
                "1.000000e+000"))
        {
            Register right = Assemble(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone),
                                      binaryExpr->right, out);
            out.Add("div q, vf00[w], %s", right.name.c_str());
            return BroadcastMove(target, Register("q", 0), out);
        }
    }
    if (expr->kind == IR::ExprBinary)
    {
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(expr);
        if (binaryExpr->operation->kind == IR::OpDivide &&
            static_cast<Div_Data *>(binaryExpr->operation)->type->kind == IR::TypeFloat &&
            binaryExpr->left->kind == IR::ExprConstant &&
            static_cast<ConstExpr_Data *>(binaryExpr->left)->type->kind == IR::TypeFloat &&
            static_cast<ConstExpr_Data *>(binaryExpr->left)->expr->kind == IR::ExprLiteral &&
            EqLit(
                static_cast<ConstLit_Data *>(static_cast<ConstExpr_Data *>(binaryExpr->left)->expr)
                    ->value,
                "1.000000e+00"))
        {
            Register right = Assemble(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone),
                                      binaryExpr->right, out);
            out.Add("div q, vf00[w], %s", right.name.c_str());
            return BroadcastMove(target, Register("q", 0), out);
        }
    }
    if (expr->kind == IR::ExprBinary)
    {
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(expr);
        if (binaryExpr->operation->kind == IR::OpDivide &&
            static_cast<Div_Data *>(binaryExpr->operation)->type->kind == IR::TypeFloat)
        {
            Register left = AssembleExprReg(Register(InstructionList::GenTmp("tmp"), IR::ChannelX),
                                            binaryExpr->left, out, IR::ChannelAll);
            Register right = AssembleExprReg(Register(InstructionList::GenTmp("tmp"), IR::ChannelX),
                                             binaryExpr->right, out, IR::ChannelAll);
            out.Add("div q, %s[x], %s[x]", left.name.c_str(), right.name.c_str());
            BroadcastMove(target, Register("q", 0), out);
            return target;
        }
    }
    if (expr->kind == IR::ExprBinary)
    {
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(expr);
        if (binaryExpr->operation->kind == IR::OpEqual)
        {
            EmitCompare(target, binaryExpr->left, binaryExpr->right, out, "_float_BEQZ");
            return target;
        }
        if (binaryExpr->operation->kind == IR::OpNotEqual)
        {
            EmitCompare(target, binaryExpr->left, binaryExpr->right, out, "_float_BNEZ");
            return target;
        }
        if (binaryExpr->operation->kind == IR::OpGreater)
        {
            EmitCompare(target, binaryExpr->left, binaryExpr->right, out, "_float_BGTZ");
            return target;
        }
        if (binaryExpr->operation->kind == IR::OpLess)
        {
            EmitCompare(target, binaryExpr->left, binaryExpr->right, out, "_float_BLTZ");
            return target;
        }
        if (binaryExpr->operation->kind == IR::OpGreaterEqual)
        {
            EmitCompare(target, binaryExpr->left, binaryExpr->right, out, "_float_BGEZ");
            return target;
        }
        if (binaryExpr->operation->kind == IR::OpLessEqual)
        {
            EmitCompare(target, binaryExpr->left, binaryExpr->right, out, "_float_BLEZ");
            return target;
        }
    }
    error = true;
    std::cout << "Float4 bin expr (eq | ne | gt | lt | ge | le | and | or) not implemented yet\n";
    return target;
}

static inline __attribute__((always_inline)) void
Arithmetic(const Register &target, Expr_Data *leftOperand, Expr_Data *rightOperand,
           InstructionList &out, const MLTempString &mnemonic, bool registerRight)
{
    unsigned lChannels = target.channels;
    Register left = AssembleExprReg(Register(InstructionList::GenTmp("tmp"), lChannels),
                                    leftOperand, out, IR::ChannelAll);
    unsigned rChannels = target.channels;
    MLGameString rTmp = InstructionList::GenTmp("tmp");
    Register right = registerRight ? AssembleExprReg(Register(rTmp, rChannels), rightOperand, out,
                                                     IR::ChannelAll)
                                   : Assemble(Register(rTmp, rChannels), rightOperand, out);
    out.Add("%s %s, %s, %s", mnemonic.text, target.name.c_str(), left.name.c_str(),
            right.name.c_str());
}
static inline __attribute__((always_inline)) void
ArithmeticImm(const Register &target, Expr_Data *leftOperand, Expr_Data *rightOperand,
              InstructionList &out, const MLTempString &mnemonic, bool registerRight = false)
{
    unsigned lChannels = target.channels;
    Register left = AssembleExprReg(Register(InstructionList::GenTmp("tmp"), lChannels),
                                    leftOperand, out, IR::ChannelAll);
    unsigned rChannels = target.channels;
    Register right =
        registerRight
            ? AssembleExprReg(Register(target.name, rChannels), rightOperand, out, IR::ChannelAll)
            : Assemble(Register(InstructionList::GenTmp("tmp"), rChannels), rightOperand, out);
    out.Add("%s %s, %s, %s", mnemonic.text, target.name.c_str(), left.name.c_str(),
            right.name.c_str());
}
static inline __attribute__((always_inline)) void
Compare(const Register &target, Expr_Data *leftOperand, Expr_Data *rightOperand,
        InstructionList &out, const MLTempString &mnemonic)
{
    Type_Data *type = VUC_OWN(new UInt_Data);
    Operator_Data *sub = VUC_OWN(new Sub_Data(type));
    Expr_Data *difference = VUC_OWN(new BinOp_Data(sub, leftOperand, rightOperand));
    Register cmp =
        Assemble(Register(InstructionList::GenTmp("cmp"), IR::ChannelNone), difference, out);
    MLGameString yes = InstructionList::GenLabel("CMP_TRUE");
    MLGameString end = InstructionList::GenLabel("CMP_END");
    out.Add("%s %s, %s", mnemonic.text, cmp.name.c_str(), yes.c_str());
    out.Add("iaddiu %s, vi00, 0", target.name.c_str());
    out.AddB("b %s", end.c_str());
    out.AddL(yes);
    out.Add("iaddiu %s, vi00, 1", target.name.c_str());
    out.AddL(end);
}
static inline __attribute__((always_inline)) void
Equality(const Register &target, Expr_Data *leftOperand, Expr_Data *rightOperand,
         InstructionList &out, const MLTempString &mnemonic)
{
    Register left = AssembleExprReg(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone),
                                    leftOperand, out, IR::ChannelAll);
    Register right = AssembleExprReg(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone),
                                     rightOperand, out, IR::ChannelAll);
    MLGameString end = InstructionList::GenLabel("END");
    out.Add("iaddiu %s, vi00, 0", target.name.c_str());
    out.Add("%s %s, %s, %s", mnemonic.text, left.name.c_str(), right.name.c_str(), end.c_str());
    out.Add("iaddiu %s, vi00, 1", target.name.c_str());
    out.AddL(end);
}

IR::Register AssembleBinOpInt(const IR::Register &target, IR::Expr_Data *expr, InstructionList &out)
{
    if (expr->kind == IR::ExprBinary &&
        static_cast<BinOp_Data *>(expr)->operation->kind == IR::OpMultiply)
    {
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(expr);
        if (binaryExpr->right->kind == IR::ExprConstant)
        {
            ConstExpr_Data *constantExpr = static_cast<ConstExpr_Data *>(binaryExpr->right);
            if (constantExpr->type->kind == IR::TypeUInt &&
                constantExpr->expr->kind == IR::ExprLiteral)
            {
                const MLGameString &literal =
                    static_cast<ConstLit_Data *>(constantExpr->expr)->value;
                if (isdigit(literal.c_str()[0]) &&
                    __strtol_internal(literal.c_str(), 0, 10, 0) <= 8)
                {
                    Register left =
                        AssembleExprReg(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone),
                                        binaryExpr->left, out, IR::ChannelAll);
                    out.Add("_imul %s, %s, %s", target.name.c_str(), left.name.c_str(),
                            literal.c_str());
                    return target;
                }
            }
        }
    }
    if (expr->kind == IR::ExprBinary &&
        static_cast<BinOp_Data *>(expr)->operation->kind == IR::OpAdd)
    {
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(expr);
        Expr_Data *rightExpr = binaryExpr->right;
        if (rightExpr->kind == IR::ExprConstant &&
            static_cast<ConstExpr_Data *>(rightExpr)->type->kind == IR::TypeUInt)
        {
            MLTempString mnemonic("iaddiu");
            Expr_Data *left = binaryExpr->left;
            Type_Data *type = VUC_OWN(new UInt_Data);
            Expr_Data *imm =
                VUC_OWN(new ConstExpr_Data(type, static_cast<ConstExpr_Data *>(rightExpr)->expr));
            ArithmeticImm(target, left, imm, out, mnemonic);
            return target;
        }
    }
    if (expr->kind == IR::ExprBinary &&
        static_cast<BinOp_Data *>(expr)->operation->kind == IR::OpAdd)
    {
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(expr);
        Expr_Data *rightExpr = binaryExpr->right;
        if (rightExpr->kind == IR::ExprConstant)
        {
            MLTempString mnemonic("iaddi");
            Expr_Data *left = binaryExpr->left;
            ConstExpr_Data *constantExpr = static_cast<ConstExpr_Data *>(rightExpr);
            Expr_Data *imm = VUC_OWN(new ConstExpr_Data(constantExpr->type, constantExpr->expr));
            Arithmetic(target, left, imm, out, mnemonic, false);
            return target;
        }
    }
    if (expr->kind == IR::ExprBinary &&
        static_cast<BinOp_Data *>(expr)->operation->kind == IR::OpAdd)
    {
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(expr);
        MLTempString mnemonic("iadd");
        Arithmetic(target, binaryExpr->left, binaryExpr->right, out, mnemonic, false);
        return target;
    }
    if (expr->kind == IR::ExprBinary &&
        static_cast<BinOp_Data *>(expr)->operation->kind == IR::OpSubtract)
    {
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(expr);
        Expr_Data *rightExpr = binaryExpr->right;
        if (rightExpr->kind == IR::ExprConstant)
        {
            MLTempString mnemonic("isubiu");
            Expr_Data *left = binaryExpr->left;
            ConstExpr_Data *constantExpr = static_cast<ConstExpr_Data *>(rightExpr);
            Expr_Data *imm = VUC_OWN(new ConstExpr_Data(constantExpr->type, constantExpr->expr));
            Arithmetic(target, left, imm, out, mnemonic, false);
            return target;
        }
    }
    if (expr->kind == IR::ExprBinary &&
        static_cast<BinOp_Data *>(expr)->operation->kind == IR::OpSubtract)
    {
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(expr);
        MLTempString mnemonic("isub");
        Arithmetic(target, binaryExpr->left, binaryExpr->right, out, mnemonic, false);
        return target;
    }
    if (expr->kind == IR::ExprBinary &&
        static_cast<BinOp_Data *>(expr)->operation->kind == IR::OpMultiply)
    {
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(expr);
        Register left = AssembleExprReg(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone),
                                        binaryExpr->left, out, IR::ChannelAll);
        Register right = AssembleExprReg(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone),
                                         binaryExpr->right, out, IR::ChannelAll);
        MLGameString fleft = InstructionList::GenTmp("tmp");
        MLGameString fright = InstructionList::GenTmp("tmp");
        out.Add("mfir.x %s, %s", fleft.c_str(), left.name.c_str());
        out.Add("mfir.x %s, %s", fright.c_str(), right.name.c_str());
        MLGameString result = InstructionList::GenTmp("tmp");
        out.Add("mul.x %s, %s, %s", result.c_str(), fleft.c_str(), fright.c_str());
        out.Add("ftoi0.x %s, %s", result.c_str(), result.c_str());
        out.Add("mtir %s, %s[x]", target.name.c_str(), result.c_str());
        return target;
    }
    if (expr->kind == IR::ExprBinary &&
        static_cast<BinOp_Data *>(expr)->operation->kind == IR::OpDivide)
    {
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(expr);
        Register left = AssembleExprReg(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone),
                                        binaryExpr->left, out, IR::ChannelAll);
        Register right = AssembleExprReg(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone),
                                         binaryExpr->right, out, IR::ChannelAll);
        MLGameString fleft = InstructionList::GenTmp("tmp");
        MLGameString fright = InstructionList::GenTmp("tmp");
        out.Add("mfir.x %s, %s", fleft.c_str(), left.name.c_str());
        out.Add("mfir.x %s, %s", fright.c_str(), right.name.c_str());
        MLGameString result = InstructionList::GenTmp("tmp");
        out.Add("div q, %s[x], %s[x]", fleft.c_str(), fright.c_str());
        out.Add("add.x %s, vf00, q", result.c_str());
        out.Add("ftoi0.x %s, %s", result.c_str(), result.c_str());
        out.Add("mtir %s, %s[x]", target.name.c_str(), result.c_str());
        return target;
    }
    if (expr->kind == IR::ExprBinary &&
        static_cast<BinOp_Data *>(expr)->operation->kind == IR::OpEqual)
    {
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(expr);
        MLTempString mnemonic("ibne");
        Equality(target, binaryExpr->left, binaryExpr->right, out, mnemonic);
        return target;
    }
    if (expr->kind == IR::ExprBinary &&
        static_cast<BinOp_Data *>(expr)->operation->kind == IR::OpNotEqual)
    {
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(expr);
        MLTempString mnemonic("ibeq");
        Equality(target, binaryExpr->left, binaryExpr->right, out, mnemonic);
        return target;
    }
    if (expr->kind == IR::ExprBinary &&
        static_cast<BinOp_Data *>(expr)->operation->kind == IR::OpGreater)
    {
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(expr);
        MLTempString mnemonic("ibgtz");
        Compare(target, binaryExpr->left, binaryExpr->right, out, mnemonic);
        return target;
    }
    if (expr->kind == IR::ExprBinary &&
        static_cast<BinOp_Data *>(expr)->operation->kind == IR::OpLess)
    {
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(expr);
        MLTempString mnemonic("ibltz");
        Compare(target, binaryExpr->left, binaryExpr->right, out, mnemonic);
        return target;
    }
    if (expr->kind == IR::ExprBinary &&
        static_cast<BinOp_Data *>(expr)->operation->kind == IR::OpGreaterEqual)
    {
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(expr);
        MLTempString mnemonic("ibgez");
        Compare(target, binaryExpr->left, binaryExpr->right, out, mnemonic);
        return target;
    }
    if (expr->kind == IR::ExprBinary &&
        static_cast<BinOp_Data *>(expr)->operation->kind == IR::OpLessEqual)
    {
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(expr);
        MLTempString mnemonic("iblez");
        Compare(target, binaryExpr->left, binaryExpr->right, out, mnemonic);
        return target;
    }
    if (expr->kind == IR::ExprBinary &&
        static_cast<BinOp_Data *>(expr)->operation->kind == IR::OpLogicalOr)
    {
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(expr);
        Register left = AssembleExprReg(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone),
                                        binaryExpr->left, out, IR::ChannelAll);
        Register right = AssembleExprReg(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone),
                                         binaryExpr->right, out, IR::ChannelAll);
        MLGameString yes = InstructionList::GenLabel("OR_TRUE");
        MLGameString end = InstructionList::GenLabel("OR_END");
        out.Add("ibne %s, vi00, %s", left.name.c_str(), yes.c_str());
        out.Add("ibne %s, vi00, %s", right.name.c_str(), yes.c_str());
        out.Add("iaddiu %s, vi00, 0", target.name.c_str());
        out.AddB("b %s", end.c_str());
        out.AddL(yes);
        out.Add("iaddiu %s, vi00, 1", target.name.c_str());
        out.AddL(end);
        return target;
    }
    if (expr->kind == IR::ExprBinary)
    {
        BinOp_Data *binaryExpr = static_cast<BinOp_Data *>(expr);
        int operatorKind = binaryExpr->operation->kind;
        if (operatorKind == IR::OpLogicalAnd)
        {
            Register left =
                AssembleExprReg(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone),
                                binaryExpr->left, out, IR::ChannelAll);
            Register right =
                AssembleExprReg(Register(InstructionList::GenTmp("tmp"), IR::ChannelNone),
                                binaryExpr->right, out, IR::ChannelAll);
            MLGameString falseLabel = InstructionList::GenLabel("AND_FALSE");
            MLGameString end = InstructionList::GenLabel("AND_END");
            out.AddB("ibeq %s, vi00, %s", left.name.c_str(), falseLabel.c_str());
            out.AddB("ibeq %s, vi00, %s", right.name.c_str(), falseLabel.c_str());
            out.Add("iaddi %s, vi00, 1", target.name.c_str());
            out.AddB("b %s", end.c_str());
            out.AddL(falseLabel);
            out.Add("iaddi %s, vi00, 0", target.name.c_str());
            out.AddL(end);
            return target;
        }
        else if (operatorKind == IR::OpBitwiseAnd)
        {
            MLTempString mnemonic("iand");
            Arithmetic(target, binaryExpr->left, binaryExpr->right, out, mnemonic, true);
            return target;
        }
        else if (operatorKind == IR::OpBitwiseOr)
        {
            MLTempString mnemonic("ior");
            Arithmetic(target, binaryExpr->left, binaryExpr->right, out, mnemonic, true);
            return target;
        }
    }
    error = true;
    std::cout << "int bin expr (eq | ne | gt | lt | ge | le | and | or) not implemented yet";
    return target;
}

IR::Register AssembleBinOp(const IR::Register &target, IR::Expr_Data *expr,
                           InstructionList &instructions)
{
    const int code = GetOpType(expr)->kind;
    if (code == 3)
        return AssembleBinOpFloat4(target, expr, instructions);
    if (code == 4)
        return AssembleBinOpFloat4(target, expr, instructions);
    if (code == 2)
        return AssembleBinOpInt(target, expr, instructions);
    if (__builtin_expect(code == 1, 0))
        return AssembleBinOpInt(target, expr, instructions);
    return target;
}
