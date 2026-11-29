// Provisional reconstruction of the float4 binary assembler at 0x08056210.
// IR layout from the recovered translation functions; emission paths from ELF.
#include "../src/MLGameString.h"
#include <iostream>
template<class T> struct ASTNodeList { int length,capacity; T *entries; };
namespace IR {
struct Type_Data { virtual void zzzzMakeRTTIWork(); int kind; explicit Type_Data(int k=0):kind(k) {} };
struct Int_Data:Type_Data { Int_Data():Type_Data(2) {} };
struct Float_Data:Type_Data { unsigned width; Float_Data(unsigned w):Type_Data(4),width(w) {} };
struct Float4_Data:Type_Data { unsigned channels,width; };
struct Operator_Data { virtual void zzzzMakeRTTIWork(); int kind; explicit Operator_Data(int k):kind(k) {} };
struct Sub_Data:Operator_Data { Type_Data *type; Sub_Data(Type_Data *t):Operator_Data(12),type(t) {} };
struct Expr_Data { virtual void zzzzMakeRTTIWork(); int kind; explicit Expr_Data(int k=0):kind(k) {} };
struct UnOperator_Data { virtual void zzzzMakeRTTIWork(); int kind; };
struct Neg_Data:UnOperator_Data { Type_Data *type; };
struct IntCast_Data:UnOperator_Data { Type_Data *type; };
struct UnOp_Data:Expr_Data { UnOperator_Data *op; Expr_Data *expr; };
struct BinOp_Data:Expr_Data {
    Operator_Data *op; Expr_Data *left,*right;
    BinOp_Data(Operator_Data *o,Expr_Data *const &l,Expr_Data *const &r):Expr_Data(5),op(o),left(l),right(r) {}
};
struct Mem_Data:Expr_Data { Type_Data *type; Expr_Data *address; };
struct Reg_Data:Expr_Data {
    MLGameString name; Type_Data *type;
    Reg_Data(const MLGameString &n,Type_Data *t):Expr_Data(3),name(n),type(t) {}
};
struct ConstExpr_Data:Expr_Data {
    Type_Data *type; Expr_Data *expr;
    ConstExpr_Data(const ConstExpr_Data &o):Expr_Data(6),type(o.type),expr(o.expr) {}
};
struct ConstLit_Data:Expr_Data { MLGameString value; };
struct FunCallInfo { bool registerReturn; ASTNodeList<unsigned char> format; ASTNodeList<unsigned> parameterFlags; };
struct FunCall_Data:Expr_Data { MLGameString name; ASTNodeList<Expr_Data *> args; FunCallInfo info; };
struct Register {
    MLGameString name; unsigned channels;
    Register(const MLGameString &n,const unsigned &c):name(n),channels(c) {}
};
}
class InstructionList {
public:
    void Add(const char *,...);
    void AddB(const char *,...);
    void AddL(const MLGameString &);
    static MLGameString GenTmp(const char *);
    static MLGameString GenLabel(const char *);
};
IR::Register Assemble(const IR::Register &,IR::Expr_Data *,InstructionList &);
IR::Register AssembleExprReg(const IR::Register &,IR::Expr_Data *,InstructionList &,int);
IR::Register AssembleBinOp(const IR::Register &,IR::Expr_Data *,InstructionList &);
IR::Register AssembleFunCall(const IR::FunCallInfo &,const IR::Register &,const MLGameString &,ASTNodeList<IR::Expr_Data *> &,InstructionList &);
using namespace IR;
IR::Register BroadcastMove(const IR::Register &,const IR::Register &,InstructionList &);
bool IsAccumulatorable(IR::Operator_Data *);
extern int error;
static inline __attribute__((always_inline)) const char *Suffix(const unsigned &mask) {
    if(mask==15 || mask==0) return "";
    MLTempString s(".");
    s+=MLTempString(mask&1?"x":"");
    s+=MLTempString(mask&2?"y":"");
    s+=MLTempString(mask&4?"z":"");
    s+=MLTempString(mask&8?"w":"");
    return s.text;
}
static inline bool IsOp(Expr_Data *e,int op,int type) {
    return e->kind==5 && static_cast<BinOp_Data *>(e)->op->kind==op
        && static_cast<Sub_Data *>(static_cast<BinOp_Data *>(e)->op)->type->kind==type;
}
static inline bool IsOne(Expr_Data *e,const char *literal) {
    return e->kind==6 && static_cast<ConstExpr_Data *>(e)->type->kind==4
        && static_cast<ConstExpr_Data *>(e)->expr->kind==7
        && static_cast<ConstLit_Data *>(static_cast<ConstExpr_Data *>(e)->expr)->value==MLGameString(literal,false);
}
static inline __attribute__((always_inline)) void EmitCompare(const Register &target, Expr_Data *leftArg,Expr_Data *rightArg, InstructionList &out,const char *opcode) {
    MLTempString branch(opcode);
    Expr_Data *left=leftArg;
    Expr_Data *right=rightArg;
    Type_Data *t=new Float_Data(1);
    Operator_Data *op=new Sub_Data(t);
    Expr_Data *diff=new BinOp_Data(op,left,right);
    const Register cmp(InstructionList::GenTmp("cmp"),1); Assemble(cmp,diff,out);
    MLGameString yes=InstructionList::GenLabel("CMP_TRUE");
    MLGameString end=InstructionList::GenLabel("CMP_END");
    out.Add("%s %s",branch.text,yes.c_str());
    out.Add("iaddiu %s, vi00, 0",target.name.c_str());
    out.AddB("b %s",end.c_str());
    out.AddL(yes);
    out.Add("iaddiu %s, vi00, 1",target.name.c_str());
    out.AddL(end);
}
static inline __attribute__((always_inline)) void EmitOrdinary(const Register &target,Expr_Data *left,Expr_Data *right,InstructionList &out,const char *format,unsigned mask) {
    MLTempString opcode(format,Suffix(mask));
    Expr_Data *lExpr=left; unsigned lChannels=target.channels; Register l=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),lChannels),lExpr,out,15);
    Expr_Data *rExpr=right; unsigned rChannels=target.channels; Register r=Assemble(Register(InstructionList::GenTmp("tmp"),rChannels),rExpr,out);
    out.Add("%s %s, %s, %s",opcode.text,target.name.c_str(),l.name.c_str(),r.name.c_str());
}
static inline __attribute__((always_inline)) void EmitAccumulator(const Register &target,BinOp_Data *acc,Expr_Data *left,Expr_Data *right,unsigned mask,InstructionList &out,const char *format) {
    Expr_Data *lExpr=left; unsigned lChannels=target.channels; Register l=Assemble(Register(InstructionList::GenTmp("tmp"),lChannels),lExpr,out);
    Expr_Data *rExpr=right; unsigned rChannels=target.channels; Register r=Assemble(Register(InstructionList::GenTmp("tmp"),rChannels),rExpr,out);
    Expr_Data *copy=new BinOp_Data(acc->op,acc->left,acc->right);
    AssembleExprReg(Register(MLGameString("acc",false),mask),copy,out,15);
    out.Add(format,Suffix(mask),target.name.c_str(),l.name.c_str(),r.name.c_str());
}
IR::Register AssembleBinOpFloat4(const IR::Register &target,IR::Expr_Data *expr,InstructionList &out)
{
    BinOp_Data *b=static_cast<BinOp_Data *>(expr);
    if(IsOp(expr,13,3) && b->left->kind==5 && IsOp(b->right,11,3)
        && IsAccumulatorable(static_cast<BinOp_Data *>(b->left)->op)) {
        EmitAccumulator(target,static_cast<BinOp_Data *>(b->left),static_cast<BinOp_Data *>(b->right)->left,static_cast<BinOp_Data *>(b->right)->right,static_cast<Float4_Data *>(static_cast<Sub_Data *>(b->op)->type)->channels,out,"madd%s %s, %s, %s");
        return target;
    }
    if(IsOp(expr,12,3) && b->left->kind==5 && IsOp(b->right,11,3)
        && IsAccumulatorable(static_cast<BinOp_Data *>(b->left)->op)) {
        EmitAccumulator(target,static_cast<BinOp_Data *>(b->left),static_cast<BinOp_Data *>(b->right)->left,static_cast<BinOp_Data *>(b->right)->right,static_cast<Float4_Data *>(static_cast<Sub_Data *>(b->op)->type)->channels,out,"msub%s %s, %s, %s");
        return target;
    }
    if(IsOp(expr,11,3)) {
        EmitOrdinary(target,b->left,b->right,out,"mul%s",static_cast<Float4_Data *>(static_cast<Sub_Data *>(b->op)->type)->channels);
        return target;
    }
    if(IsOp(expr,13,3)) {
        EmitOrdinary(target,b->left,b->right,out,"add%s",static_cast<Float4_Data *>(static_cast<Sub_Data *>(b->op)->type)->channels);
        return target;
    }
    if(IsOp(expr,12,3)) {
        EmitOrdinary(target,b->left,b->right,out,"sub%s",static_cast<Float4_Data *>(static_cast<Sub_Data *>(b->op)->type)->channels);
        return target;
    }
    if(IsOp(expr,11,4)) {
        EmitOrdinary(target,b->left,b->right,out,"mul%s",target.channels);
        return target;
    }
    if(IsOp(expr,13,4)) {
        EmitOrdinary(target,b->left,b->right,out,"add%s",target.channels);
        return target;
    }
    if(IsOp(expr,12,4)) {
        EmitOrdinary(target,b->left,b->right,out,"sub%s",target.channels);
        return target;
    }
    if(IsOp(expr,10,4) && IsOne(b->left,"1.000000e+000")) {
        Expr_Data *rightExpr=b->right; unsigned rightChannels=0; Register right=Assemble(Register(InstructionList::GenTmp("tmp"),rightChannels),rightExpr,out);
        out.Add("div q, vf00[w], %s",right.name.c_str());
        return BroadcastMove(target,Register(MLGameString("q",false),0),out);
    }
    if(IsOp(expr,10,4) && IsOne(b->left,"1.000000e+00")) {
        Expr_Data *rightExpr=b->right; unsigned rightChannels=0; Register right=Assemble(Register(InstructionList::GenTmp("tmp"),rightChannels),rightExpr,out);
        out.Add("div q, vf00[w], %s",right.name.c_str());
        return BroadcastMove(target,Register(MLGameString("q",false),0),out);
    }
    if(IsOp(expr,10,4)) {
        Expr_Data *leftExpr=b->left; unsigned leftChannels=1; Register left=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),leftChannels),leftExpr,out,15);
        Expr_Data *rightExpr=b->right; unsigned rightChannels=1; Register right=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),rightChannels),rightExpr,out,15);
        out.Add("div q, %s[x], %s[x]",left.name.c_str(),right.name.c_str());
        BroadcastMove(target,Register(MLGameString("q",false),0),out);
        return target;
    }
    if(expr->kind==5) {
        if(b->op->kind==7) { EmitCompare(target,b->left,b->right,out,"_float_BEQZ"); return target; }
        if(b->op->kind==6) { EmitCompare(target,b->right,b->left,out,"_float_BNEZ"); return target; }
        if(b->op->kind==5) { EmitCompare(target,b->left,b->right,out,"_float_BGTZ"); return target; }
        if(b->op->kind==4) { EmitCompare(target,b->right,b->left,out,"_float_BLTZ"); return target; }
        if(b->op->kind==3) { EmitCompare(target,b->right,b->left,out,"_float_BGEZ"); return target; }
        if(b->op->kind==2) { EmitCompare(target,b->left,b->right,out,"_float_BLEZ"); return target; }
    }
    error=1;
    std::cout << "Float4 bin expr (eq | ne | gt | lt | ge | le | and | or) not implemented yet\n";
    return target;
}
