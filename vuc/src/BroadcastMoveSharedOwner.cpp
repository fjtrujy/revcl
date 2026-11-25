// Historical match-only shared channel formatter; BroadcastMove is byte-exact.
// AssembleExprReg remains a provisional neighbor, not an accepted exact function.
// C++03 source model of original odd masked-vector broadcast.
// The redundant 15 check is visible in the original ELF despite &7.
#include "MLGameString.h"
namespace IR {
struct Type_Data { virtual void zzzzMakeRTTIWork(); int kind; };
struct Float4_Data : Type_Data { unsigned channel,width; };
struct Float_Data : Type_Data { unsigned width; };
struct Expr_Data { virtual void zzzzMakeRTTIWork(); int kind; };
struct UnOperator_Data { virtual void zzzzMakeRTTIWork(); int kind; };
struct UnOp_Data : Expr_Data { UnOperator_Data *op; Expr_Data *expr; };
struct ConstExpr_Data : Expr_Data { Type_Data *type; Expr_Data *expr; };
struct Mem_Data : Expr_Data { Type_Data *type; Expr_Data *address; };
struct Reg_Data : Expr_Data { MLGameString name; Type_Data *type; };
struct Literal_Data : Expr_Data { MLGameString value; };
struct Register { MLGameString name; unsigned channels; Register(const MLGameString &n,unsigned c):name(n),channels(c) {} };
}
class InstructionList { public: void Add(const char *format, ...); };
static inline __attribute__((always_inline)) const char *ChannelSuffix(unsigned mask) {

    if (mask == 15 || mask == 0) return "";
    {
            MLTempString channels(".");
            MLTempString first((mask & 1) ? "x" : "");
            channels += first;
            MLTempString second((mask & 2) ? "y" : "");
            channels += second;
            MLTempString third((mask & 4) ? "z" : "");
            channels += third;
            MLTempString fourth((mask & 8) ? "w" : "");
            channels += fourth;
            return channels.text;
        }

}
IR::Register Assemble(const IR::Register &,IR::Expr_Data *,InstructionList &);
IR::Register BroadcastMove(const IR::Register &,const IR::Register &,InstructionList &);
static inline void EmitFloatZero(const IR::Register &target,InstructionList &out)
{
    const char *name=target.name.c_str();
    unsigned channels=target.channels;
    out.Add("mul%s %s, vf00, vf00[x]",ChannelSuffix(channels),name);
}
IR::Register AssembleExprReg(const IR::Register &target,IR::Expr_Data *expr,InstructionList &out,int channels)
{
    using namespace IR;
    if (expr->kind==6) {
        ConstExpr_Data *c=static_cast<ConstExpr_Data *>(expr);
        Register value=Assemble(target,expr,out);
        if (c->type->kind==3) return BroadcastMove(target,value,out);
        if (c->type->kind==4) return BroadcastMove(target,value,out);
        if (c->type->kind==2) {
            out.Add("iaddi %s, vi00, %s",target.name.c_str(),value.name.c_str());
            return target;
        }
        if (c->type->kind==1) {
            out.Add("iaddiu %s, vi00, %s",target.name.c_str(),value.name.c_str());
            return target;
        }
    }
    if (expr->kind==4 && static_cast<UnOp_Data *>(expr)->op->kind==1) {
        Expr_Data *arg=static_cast<UnOp_Data *>(expr)->expr;
        if (arg->kind==6) {
            Expr_Data *literal=static_cast<ConstExpr_Data *>(arg)->expr;
            if (literal->kind==7 && static_cast<Literal_Data *>(literal)->value==MLGameString("0.000000e+00",false)) {
                EmitFloatZero(target,out);
                return target;
            }
        }
    }
    if (expr->kind==4 && static_cast<UnOp_Data *>(expr)->op->kind==1) {
        Expr_Data *arg=static_cast<UnOp_Data *>(expr)->expr;
        if (arg->kind==6) {
            Expr_Data *literal=static_cast<ConstExpr_Data *>(arg)->expr;
            if (literal->kind==7 && static_cast<Literal_Data *>(literal)->value==MLGameString("0.000000e+000",false)) {
                EmitFloatZero(target,out);
                return target;
            }
        }
    }
    if (expr->kind==4 && static_cast<UnOp_Data *>(expr)->op->kind==1)
        return AssembleExprReg(target,static_cast<UnOp_Data *>(expr)->expr,out,15);
    if (expr->kind==3) {
        Reg_Data *reg=static_cast<Reg_Data *>(expr);
        if (reg->type->kind==3) {
            if (static_cast<Float4_Data *>(reg->type)->width)
                return BroadcastMove(target,Assemble(target,expr,out),out);
        } if (reg->type->kind==4) {
            unsigned mask=static_cast<Float_Data *>(reg->type)->width;
            if (mask==target.channels) return Register(reg->name,mask);
            return BroadcastMove(target,Assemble(target,expr,out),out);
        }
    }
    if (expr->kind==1) {
        Mem_Data *mem=static_cast<Mem_Data *>(expr);
        if (mem->type->kind==3) {
            if (static_cast<Float4_Data *>(mem->type)->width)
                return BroadcastMove(target,Assemble(target,expr,out),out);
        } if (mem->type->kind==4)
            return BroadcastMove(target,Assemble(target,expr,out),out);
    }
    return Assemble(target,expr,out);
}

IR::Register BroadcastMove(const IR::Register &result,
                           const IR::Register &input,
                           InstructionList &output)
{
    if (result.channels & 7) {
        const char *inputName=input.name.c_str();
        const char *resultName=result.name.c_str();
        unsigned mask=result.channels & 7;
        const char *suffix=ChannelSuffix(mask);
        output.Add("add%s %s, vf00, %s", suffix, resultName, inputName);
    }
    if (result.channels & 8) {
        output.Add("mul.w %s, vf00, %s", result.name.c_str(), input.name.c_str());
    }
    return result;
}
