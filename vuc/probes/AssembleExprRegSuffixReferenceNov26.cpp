// Protected provisional partial for AssembleExprReg at 0x08051cd0.
// Natural reference lifetime for the destination channel mask.
#include "../src/MLGameString.h"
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
struct Register {
    MLGameString name;
    unsigned channels;
    Register(const MLGameString &n,unsigned c):name(n),channels(c) {}
};
}
class InstructionList { public: void Add(const char *,...); };
IR::Register Assemble(const IR::Register &,IR::Expr_Data *,InstructionList &);
IR::Register BroadcastMove(const IR::Register &,const IR::Register &,InstructionList &);
static inline void EmitFloatZero(const IR::Register &target,InstructionList &out)
{
    const char *name=target.name.c_str();
    const unsigned &channels=target.channels;
    if (channels==15 || channels==0)
        out.Add("mul%s %s, vf00, vf00[x]","",name);
    else {
        MLTempString suffix(".");
        suffix+=MLTempString(channels&1 ? "x":"");
        suffix+=MLTempString(channels&2 ? "y":"");
        suffix+=MLTempString(channels&4 ? "z":"");
        suffix+=MLTempString(channels&8 ? "w":"");
        out.Add("mul%s %s, vf00, vf00[x]",suffix.text,name);
    }
}
IR::Register AssembleExprReg(const IR::Register &target,IR::Expr_Data *expr,InstructionList &out,int channels)
{
    using namespace IR;
    if (expr->kind==6) {
        ConstExpr_Data *c=static_cast<ConstExpr_Data *>(expr);
        Register value=Assemble(target,expr,out);
        if (c->type->kind==3 || c->type->kind==4) return BroadcastMove(target,value,out);
        if (c->type->kind==2) {
            out.Add("iaddi %s, vi00, %s",target.name.c_str(),value.name.c_str());
            return target;
        }
        if (c->type->kind==1) {
            out.Add("iaddiu %s, vi00, %s",target.name.c_str(),value.name.c_str());
            return target;
        }
        return Assemble(target,expr,out);
    }
    if (__builtin_expect(expr->kind==4 && static_cast<UnOp_Data *>(expr)->op->kind==1,0)) {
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
        } else if (reg->type->kind==4) {
            unsigned mask=static_cast<Float_Data *>(reg->type)->width;
            if (mask==target.channels) return Register(reg->name,mask);
            return BroadcastMove(target,Assemble(target,expr,out),out);
        }
        return Assemble(target,expr,out);
    }
    if (expr->kind==1) {
        Mem_Data *mem=static_cast<Mem_Data *>(expr);
        if (mem->type->kind==3) {
            if (static_cast<Float4_Data *>(mem->type)->width)
                return BroadcastMove(target,Assemble(target,expr,out),out);
        } else if (mem->type->kind==4)
            return BroadcastMove(target,Assemble(target,expr,out),out);
    }
    return Assemble(target,expr,out);
}
