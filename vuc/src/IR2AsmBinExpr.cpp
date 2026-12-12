#include "MLGameString.h"
#include <iostream>
#include <cctype>
#include <cstdlib>
#include <new>

template<class T> struct ASTNodeList { int length, capacity; T *entries; };

namespace IR {
struct Type_Data { virtual void zzzzMakeRTTIWork(); int kind; explicit Type_Data(int k=0):kind(k) {} };
struct UInt_Data : Type_Data { UInt_Data():Type_Data(1) {} };
struct Int_Data : Type_Data { Int_Data():Type_Data(2) {} };
struct Float_Data : Type_Data { unsigned width; Float_Data(unsigned w):Type_Data(4),width(w) {} };
struct Float4_Data : Type_Data { unsigned channels, width; };
struct Operator_Data { virtual void zzzzMakeRTTIWork(); int kind; explicit Operator_Data(int k):kind(k) {} };
struct TypedOperator_Data : Operator_Data { Type_Data *type; explicit TypedOperator_Data(int k, Type_Data *t):Operator_Data(k),type(t) {} };
struct Sub_Data : Operator_Data { Type_Data *type; explicit Sub_Data(Type_Data *const &t):Operator_Data(12),type(t) {} };
struct Expr_Data { virtual void zzzzMakeRTTIWork(); int kind; explicit Expr_Data(int k=0):kind(k) {} };
struct UnOperator_Data { virtual void zzzzMakeRTTIWork(); int kind; };
struct Neg_Data : UnOperator_Data { Type_Data *type; };
struct IntCast_Data : UnOperator_Data { Type_Data *type; };
struct UnOp_Data : Expr_Data { UnOperator_Data *op; Expr_Data *expr; };
struct BinOp_Data : Expr_Data {
    Operator_Data *op; Expr_Data *left, *right;
    BinOp_Data(Operator_Data *const &o, Expr_Data *const &l, Expr_Data *const &r):Expr_Data(5),op(o),left(l),right(r) {}
};
struct Mem_Data : Expr_Data { Type_Data *type; Expr_Data *address; };
struct Reg_Data : Expr_Data {
    MLGameString name; Type_Data *type;
    Reg_Data(const MLGameString &n, Type_Data *t):Expr_Data(3),name(n),type(t) {}
};
struct ConstExpr_Data : Expr_Data {
    Type_Data *type; Expr_Data *expr;
    ConstExpr_Data(Type_Data *const &t, Expr_Data *const &e):Expr_Data(6),type(t),expr(e) {}
    ConstExpr_Data(const ConstExpr_Data &o):Expr_Data(6),type(o.type),expr(o.expr) {}
};
struct ConstLit_Data : Expr_Data { MLGameString value; };
struct FunCallInfo { bool registerReturn; ASTNodeList<unsigned char> format; ASTNodeList<unsigned> parameterFlags; };
struct FunCall_Data : Expr_Data { MLGameString name; ASTNodeList<Expr_Data *> args; FunCallInfo info; };
struct Register {
    MLGameString name; unsigned channels;
    Register(const MLGameString &n, const unsigned &c):name(n),channels(c) {}
    Register(const char *n, unsigned c):name(n, false),channels(c) {}
};
}

class InstructionList {
public:
    void Add(const char *, ...);
    void AddB(const char *, ...);
    void AddL(const MLGameString &);
    static MLGameString GenTmp(const char *);
    static MLGameString GenLabel(const char *);
};

IR::Register Assemble(const IR::Register &, IR::Expr_Data *, InstructionList &);
IR::Register AssembleExprReg(const IR::Register &, IR::Expr_Data *, InstructionList &, int);
IR::Register AssembleBinOp(const IR::Register &, IR::Expr_Data *, InstructionList &);
IR::Register AssembleFunCall(const IR::FunCallInfo &, const IR::Register &, const MLGameString &, ASTNodeList<IR::Expr_Data *> &, InstructionList &);
IR::Register BroadcastMove(const IR::Register &, const IR::Register &, InstructionList &);
extern bool error;
extern "C" long __strtol_internal(const char *, char **, int, int);

inline __attribute__((noinline)) IR::Type_Data *GetOpType(IR::Expr_Data *expr)
{
    if (expr->kind == 5) {
        IR::TypedOperator_Data *op = static_cast<IR::TypedOperator_Data *>(static_cast<IR::BinOp_Data *>(expr)->op);
        if (op->kind == 11) return op->type;
        if (op->kind == 13) return op->type;
        if (op->kind == 12) return op->type;
        if (op->kind == 10) return op->type;
        if (op->kind == 7) return op->type;
        if (op->kind == 6) return op->type;
        if (op->kind == 5) return op->type;
        if (op->kind == 4) return op->type;
        if (op->kind == 3) return op->type;
        if (op->kind == 2) return op->type;
    }
    return new IR::UInt_Data();
}

inline __attribute__((noinline)) bool IsAccumulatorable(IR::Operator_Data *op_base)
{
    IR::TypedOperator_Data *op = static_cast<IR::TypedOperator_Data *>(op_base);
    int k = op->kind;
    if (__builtin_expect(k == 11, 0)) {
        if (op->type->kind != 3) goto next_case11;
        return true;
    }
    next_case11:
    if (__builtin_expect(k == 13, 0)) {
        if (op->type->kind == 3) return true;
    }
    if (k == 12) {
        if (__builtin_expect(op->type->kind == 3, 0)) return true;
    }
    return false;
}

using namespace IR;

static inline __attribute__((always_inline)) const char *Suffix(unsigned mask) {
    if(mask==15 || mask==0) return "";
    MLTempString s(".");
    s+=MLTempString(mask&1?"x":"");
    s+=MLTempString(mask&2?"y":"");
    s+=MLTempString(mask&4?"z":"");
    s+=MLTempString(mask&8?"w":"");
    return s.text;
}
static inline bool EqLit(const MLGameString &v,const char *lit) {
    return v==MLGameString(lit,false);
}
static inline __attribute__((always_inline)) void EmitCompare(const Register &target, Expr_Data *&leftArg,Expr_Data *&rightArg, InstructionList &out,const char *opcode) {
    MLTempString branch(opcode);
    Expr_Data *left=leftArg;
    Expr_Data *right=rightArg;
    Type_Data *t=new Float_Data(1);
    Operator_Data *op=new Sub_Data(t);
    Expr_Data *diff=new BinOp_Data(op,left,right);
    Assemble(Register(InstructionList::GenTmp("cmp"),1),diff,out);
    MLGameString yes=InstructionList::GenLabel("CMP_TRUE");
    MLGameString end=InstructionList::GenLabel("CMP_END");
    out.Add("%s %s",branch.text,yes.c_str());
    out.Add("iaddiu %s, vi00, 0",target.name.c_str());
    out.AddB("b %s",end.c_str());
    out.AddL(yes);
    out.Add("iaddiu %s, vi00, 1",target.name.c_str());
    out.AddL(end);
}
static inline __attribute__((always_inline)) void EmitOrdinary(const Register &target,Expr_Data *&left,Expr_Data *&right,InstructionList &out,const char *format,unsigned mask,bool flag=false) {
    MLTempString opcode(format,Suffix(mask));
    Expr_Data *lExpr=left; Expr_Data *rExpr=right;
    unsigned lChannels=target.channels; Register l=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),lChannels),lExpr,out,15);
    unsigned rChannels=target.channels; Register r = flag ? Assemble(Register("q",rChannels),rExpr,out) : Assemble(Register(InstructionList::GenTmp("tmp"),rChannels),rExpr,out);
    out.Add("%s %s, %s, %s",opcode.text,target.name.c_str(),l.name.c_str(),r.name.c_str());
}
static inline __attribute__((always_inline)) void EmitAccumulator(const Register &target,BinOp_Data *acc,BinOp_Data *mul,Float4_Data *t,InstructionList &out,const char *format) {
    unsigned lChannels=target.channels; Register l=Assemble(Register(InstructionList::GenTmp("tmp"),lChannels),mul->left,out);
    unsigned rChannels=target.channels; Register r=Assemble(Register(InstructionList::GenTmp("tmp"),rChannels),mul->right,out);
    Expr_Data *copy=new BinOp_Data(acc->op,acc->left,acc->right);
    AssembleExprReg(Register("acc",t->channels),copy,out,15);
    out.Add(format,Suffix(t->channels),target.name.c_str(),l.name.c_str(),r.name.c_str());
}
IR::Register AssembleBinOpFloat4(const IR::Register &target,IR::Expr_Data *expr,InstructionList &out)
{
    if(expr->kind==5) {
        BinOp_Data *b=static_cast<BinOp_Data *>(expr);
        if(b->op->kind==13) {
            Type_Data *t=static_cast<Sub_Data *>(b->op)->type;
            if(t->kind==3) {
                Expr_Data *acc=b->left;
                if(acc->kind==5) {
                    Expr_Data *mul=b->right;
                    if(mul->kind==5) {
                        Operator_Data *mop=static_cast<BinOp_Data *>(mul)->op;
                        if(mop->kind==11 && static_cast<Sub_Data *>(mop)->type->kind==3) {
                            if(IsAccumulatorable(static_cast<BinOp_Data *>(acc)->op)) {
                                EmitAccumulator(target,static_cast<BinOp_Data *>(acc),static_cast<BinOp_Data *>(mul),static_cast<Float4_Data *>(t),out,"madd%s %s, %s, %s");
                                return target;
                            }
                            goto after_acc;
                        }
                    }
                }
            }
        }
    }
    if(expr->kind==5) {
        BinOp_Data *b=static_cast<BinOp_Data *>(expr);
        if(b->op->kind==12) {
            Type_Data *t=static_cast<Sub_Data *>(b->op)->type;
            if(t->kind==3) {
                Expr_Data *acc=b->left;
                if(acc->kind==5) {
                    Expr_Data *mul=b->right;
                    if(mul->kind==5) {
                        Operator_Data *mop=static_cast<BinOp_Data *>(mul)->op;
                        if(mop->kind==11 && static_cast<Sub_Data *>(mop)->type->kind==3) {
                            if(IsAccumulatorable(static_cast<BinOp_Data *>(acc)->op)) {
                                EmitAccumulator(target,static_cast<BinOp_Data *>(acc),static_cast<BinOp_Data *>(mul),static_cast<Float4_Data *>(t),out,"msub%s %s, %s, %s");
                                return target;
                            }
                        }
                    }
                }
            }
        }
    }
after_acc:
    if(expr->kind==5) {
        BinOp_Data *b=static_cast<BinOp_Data *>(expr);
        if(b->op->kind==11 && static_cast<Sub_Data *>(b->op)->type->kind==3) {
            EmitOrdinary(target,b->left,b->right,out,"mul%s",static_cast<Float4_Data *>(static_cast<Sub_Data *>(b->op)->type)->channels);
            return target;
        }
    }
    if(expr->kind==5) {
        BinOp_Data *b=static_cast<BinOp_Data *>(expr);
        if(b->op->kind==13 && static_cast<Sub_Data *>(b->op)->type->kind==3) {
            EmitOrdinary(target,b->left,b->right,out,"add%s",static_cast<Float4_Data *>(static_cast<Sub_Data *>(b->op)->type)->channels);
            return target;
        }
    }
    if(expr->kind==5) {
        BinOp_Data *b=static_cast<BinOp_Data *>(expr);
        if(b->op->kind==12 && static_cast<Sub_Data *>(b->op)->type->kind==3) {
            EmitOrdinary(target,b->left,b->right,out,"sub%s",static_cast<Float4_Data *>(static_cast<Sub_Data *>(b->op)->type)->channels);
            return target;
        }
    }
    if(expr->kind==5) {
        BinOp_Data *b=static_cast<BinOp_Data *>(expr);
        if(b->op->kind==11 && static_cast<Sub_Data *>(b->op)->type->kind==4) {
            EmitOrdinary(target,b->left,b->right,out,"mul%s",target.channels);
            return target;
        }
    }
    if(expr->kind==5) {
        BinOp_Data *b=static_cast<BinOp_Data *>(expr);
        if(b->op->kind==13 && static_cast<Sub_Data *>(b->op)->type->kind==4) {
            EmitOrdinary(target,b->left,b->right,out,"add%s",target.channels);
            return target;
        }
    }
    if(expr->kind==5) {
        BinOp_Data *b=static_cast<BinOp_Data *>(expr);
        if(b->op->kind==12 && static_cast<Sub_Data *>(b->op)->type->kind==4) {
            EmitOrdinary(target,b->left,b->right,out,"sub%s",target.channels);
            return target;
        }
    }
    if(expr->kind==5) {
        BinOp_Data *b=static_cast<BinOp_Data *>(expr);
        if(b->op->kind==10 && static_cast<Sub_Data *>(b->op)->type->kind==4
           && b->left->kind==6 && static_cast<ConstExpr_Data *>(b->left)->type->kind==4
           && static_cast<ConstExpr_Data *>(b->left)->expr->kind==7
           && EqLit(static_cast<ConstLit_Data *>(static_cast<ConstExpr_Data *>(b->left)->expr)->value,"1.000000e+000")) {
            Register right=Assemble(Register(InstructionList::GenTmp("tmp"),0),b->right,out);
            out.Add("div q, vf00[w], %s",right.name.c_str());
            return BroadcastMove(target,Register("q",0),out);
        }
    }
    if(expr->kind==5) {
        BinOp_Data *b=static_cast<BinOp_Data *>(expr);
        if(b->op->kind==10 && static_cast<Sub_Data *>(b->op)->type->kind==4
           && b->left->kind==6 && static_cast<ConstExpr_Data *>(b->left)->type->kind==4
           && static_cast<ConstExpr_Data *>(b->left)->expr->kind==7
           && EqLit(static_cast<ConstLit_Data *>(static_cast<ConstExpr_Data *>(b->left)->expr)->value,"1.000000e+00")) {
            Register right=Assemble(Register(InstructionList::GenTmp("tmp"),0),b->right,out);
            out.Add("div q, vf00[w], %s",right.name.c_str());
            return BroadcastMove(target,Register("q",0),out);
        }
    }
    if(expr->kind==5) {
        BinOp_Data *b=static_cast<BinOp_Data *>(expr);
        if(b->op->kind==10 && static_cast<Sub_Data *>(b->op)->type->kind==4) {
            Register left=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),1),b->left,out,15);
            Register right=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),1),b->right,out,15);
            out.Add("div q, %s[x], %s[x]",left.name.c_str(),right.name.c_str());
            BroadcastMove(target,Register("q",0),out);
            return target;
        }
    }
    if(expr->kind==5) {
        BinOp_Data *b=static_cast<BinOp_Data *>(expr);
        if(b->op->kind==7) { EmitCompare(target,b->left,b->right,out,"_float_BEQZ"); return target; }
        if(b->op->kind==6) { EmitCompare(target,b->left,b->right,out,"_float_BNEZ"); return target; }
        if(b->op->kind==5) { EmitCompare(target,b->left,b->right,out,"_float_BGTZ"); return target; }
        if(b->op->kind==4) { EmitCompare(target,b->left,b->right,out,"_float_BLTZ"); return target; }
        if(b->op->kind==3) { EmitCompare(target,b->left,b->right,out,"_float_BGEZ"); return target; }
        if(b->op->kind==2) { EmitCompare(target,b->left,b->right,out,"_float_BLEZ"); return target; }
    }
    error=true;
    std::cout << "Float4 bin expr (eq | ne | gt | lt | ge | le | and | or) not implemented yet\n";
    return target;
}

static inline __attribute__((always_inline)) void Arithmetic(const Register &target,Expr_Data *l,Expr_Data *r,InstructionList &out,const MLTempString &op,bool registerRight) {
    unsigned lChannels = target.channels;
    Register left = AssembleExprReg(Register(InstructionList::GenTmp("tmp"),lChannels),l,out,15);
    unsigned rChannels = target.channels;
    MLGameString rTmp = InstructionList::GenTmp("tmp");
    Register right = registerRight
        ? AssembleExprReg(Register(rTmp,rChannels),r,out,15)
        : Assemble(Register(rTmp,rChannels),r,out);
    out.Add("%s %s, %s, %s",op.text,target.name.c_str(),left.name.c_str(),right.name.c_str());
}
static inline __attribute__((always_inline)) void ArithmeticImm(const Register &target,Expr_Data *l,Expr_Data *r,InstructionList &out,const MLTempString &op,bool registerRight=false) {
    unsigned lChannels = target.channels;
    Register left = AssembleExprReg(Register(InstructionList::GenTmp("tmp"),lChannels),l,out,15);
    unsigned rChannels = target.channels;
    Register right = registerRight
        ? AssembleExprReg(Register(target.name,rChannels),r,out,15)
        : Assemble(Register(InstructionList::GenTmp("tmp"),rChannels),r,out);
    out.Add("%s %s, %s, %s",op.text,target.name.c_str(),left.name.c_str(),right.name.c_str());
}
static inline __attribute__((always_inline)) void Compare(const Register &target,Expr_Data *l,Expr_Data *r,InstructionList &out,const MLTempString &op) {
    Type_Data *type=new UInt_Data;
    Operator_Data *sub=new Sub_Data(type);
    Expr_Data *difference=new BinOp_Data(sub,l,r);
    Register cmp=Assemble(Register(InstructionList::GenTmp("cmp"),0),difference,out);
    MLGameString yes=InstructionList::GenLabel("CMP_TRUE");
    MLGameString end=InstructionList::GenLabel("CMP_END");
    out.Add("%s %s, %s",op.text,cmp.name.c_str(),yes.c_str());
    out.Add("iaddiu %s, vi00, 0",target.name.c_str());
    out.AddB("b %s",end.c_str());
    out.AddL(yes);
    out.Add("iaddiu %s, vi00, 1",target.name.c_str());
    out.AddL(end);
}
static inline __attribute__((always_inline)) void Equality(const Register &target,Expr_Data *l,Expr_Data *r,InstructionList &out,const MLTempString &op) {
    Register left=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),l,out,15);
    Register right=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),r,out,15);
    MLGameString end=InstructionList::GenLabel("END");
    out.Add("iaddiu %s, vi00, 0",target.name.c_str());
    out.Add("%s %s, %s, %s",op.text,left.name.c_str(),right.name.c_str(),end.c_str());
    out.Add("iaddiu %s, vi00, 1",target.name.c_str());
    out.AddL(end);
}

IR::Register AssembleBinOpInt(const IR::Register &target,IR::Expr_Data *expr,InstructionList &out)
{
    if(expr->kind==5 && static_cast<BinOp_Data *>(expr)->op->kind==11) {
        BinOp_Data *b=static_cast<BinOp_Data *>(expr);
        if(b->right->kind==6) {
            ConstExpr_Data *c=static_cast<ConstExpr_Data *>(b->right);
            if(c->type->kind==1 && c->expr->kind==7) {
                const MLGameString &literal=static_cast<ConstLit_Data *>(c->expr)->value;
                if(isdigit(literal.c_str()[0]) && __strtol_internal(literal.c_str(),0,10,0)<=8) {
                    Register left=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),b->left,out,15);
                    out.Add("_imul %s, %s, %s",target.name.c_str(),left.name.c_str(),literal.c_str());
                    return target;
                }
            }
        }
    }
    if(expr->kind==5 && static_cast<BinOp_Data *>(expr)->op->kind==13) {
        BinOp_Data *b=static_cast<BinOp_Data *>(expr);
        Expr_Data *r=b->right;
        if(r->kind==6 && static_cast<ConstExpr_Data *>(r)->type->kind==1) {
            MLTempString op("iaddiu");
            Expr_Data *left=b->left;
            Type_Data *type=new UInt_Data;
            Expr_Data *imm=new ConstExpr_Data(type,static_cast<ConstExpr_Data *>(r)->expr);
            ArithmeticImm(target,left,imm,out,op);
            return target;
        }
    }
    if(expr->kind==5 && static_cast<BinOp_Data *>(expr)->op->kind==13) {
        BinOp_Data *b=static_cast<BinOp_Data *>(expr);
        Expr_Data *r=b->right;
        if(r->kind==6) {
            MLTempString op("iaddi");
            Expr_Data *left=b->left;
            ConstExpr_Data *c=static_cast<ConstExpr_Data *>(r);
            Expr_Data *imm=new ConstExpr_Data(c->type,c->expr);
            Arithmetic(target,left,imm,out,op,false);
            return target;
        }
    }
    if(expr->kind==5 && static_cast<BinOp_Data *>(expr)->op->kind==13) {
        BinOp_Data *b=static_cast<BinOp_Data *>(expr);
        MLTempString op("iadd");
        Arithmetic(target,b->left,b->right,out,op,false);
        return target;
    }
    if(expr->kind==5 && static_cast<BinOp_Data *>(expr)->op->kind==12) {
        BinOp_Data *b=static_cast<BinOp_Data *>(expr);
        Expr_Data *r=b->right;
        if(r->kind==6) {
            MLTempString op("isubiu");
            Expr_Data *left=b->left;
            ConstExpr_Data *c=static_cast<ConstExpr_Data *>(r);
            Expr_Data *imm=new ConstExpr_Data(c->type,c->expr);
            Arithmetic(target,left,imm,out,op,false);
            return target;
        }
    }
    if(expr->kind==5 && static_cast<BinOp_Data *>(expr)->op->kind==12) {
        BinOp_Data *b=static_cast<BinOp_Data *>(expr);
        MLTempString op("isub");
        Arithmetic(target,b->left,b->right,out,op,false);
        return target;
    }
    if(expr->kind==5 && static_cast<BinOp_Data *>(expr)->op->kind==11) {
        BinOp_Data *b=static_cast<BinOp_Data *>(expr);
            Register left=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),b->left,out,15);
            Register right=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),b->right,out,15);
            MLGameString fleft=InstructionList::GenTmp("tmp");
            MLGameString fright=InstructionList::GenTmp("tmp");
            out.Add("mfir.x %s, %s",fleft.c_str(),left.name.c_str());
            out.Add("mfir.x %s, %s",fright.c_str(),right.name.c_str());
            MLGameString result=InstructionList::GenTmp("tmp");
            out.Add("mul.x %s, %s, %s",result.c_str(),fleft.c_str(),fright.c_str());
            out.Add("ftoi0.x %s, %s",result.c_str(),result.c_str());
            out.Add("mtir %s, %s[x]",target.name.c_str(),result.c_str());
            return target;
    }
    if(expr->kind==5 && static_cast<BinOp_Data *>(expr)->op->kind==10) {
        BinOp_Data *b=static_cast<BinOp_Data *>(expr);
            Register left=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),b->left,out,15);
            Register right=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),b->right,out,15);
            MLGameString fleft=InstructionList::GenTmp("tmp");
            MLGameString fright=InstructionList::GenTmp("tmp");
            out.Add("mfir.x %s, %s",fleft.c_str(),left.name.c_str());
            out.Add("mfir.x %s, %s",fright.c_str(),right.name.c_str());
            MLGameString result=InstructionList::GenTmp("tmp");
            out.Add("div q, %s[x], %s[x]",fleft.c_str(),fright.c_str());
            out.Add("add.x %s, vf00, q",result.c_str());
            out.Add("ftoi0.x %s, %s",result.c_str(),result.c_str());
            out.Add("mtir %s, %s[x]",target.name.c_str(),result.c_str());
            return target;
    }
    if(expr->kind==5 && static_cast<BinOp_Data *>(expr)->op->kind==7) {
        BinOp_Data *b=static_cast<BinOp_Data *>(expr);
            MLTempString op("ibne"); Equality(target,b->left,b->right,out,op); return target;
    }
    if(expr->kind==5 && static_cast<BinOp_Data *>(expr)->op->kind==6) {
        BinOp_Data *b=static_cast<BinOp_Data *>(expr);
            MLTempString op("ibeq"); Equality(target,b->left,b->right,out,op); return target;
    }
    if(expr->kind==5 && static_cast<BinOp_Data *>(expr)->op->kind==5) {
        BinOp_Data *b=static_cast<BinOp_Data *>(expr);
            MLTempString op("ibgtz"); Compare(target,b->left,b->right,out,op); return target;
    }
    if(expr->kind==5 && static_cast<BinOp_Data *>(expr)->op->kind==4) {
        BinOp_Data *b=static_cast<BinOp_Data *>(expr);
            MLTempString op("ibltz"); Compare(target,b->left,b->right,out,op); return target;
    }
    if(expr->kind==5 && static_cast<BinOp_Data *>(expr)->op->kind==3) {
        BinOp_Data *b=static_cast<BinOp_Data *>(expr);
            MLTempString op("ibgez"); Compare(target,b->left,b->right,out,op); return target;
    }
    if(expr->kind==5 && static_cast<BinOp_Data *>(expr)->op->kind==2) {
        BinOp_Data *b=static_cast<BinOp_Data *>(expr);
            MLTempString op("iblez"); Compare(target,b->left,b->right,out,op); return target;
    }
    if(expr->kind==5 && static_cast<BinOp_Data *>(expr)->op->kind==0) {
        BinOp_Data *b=static_cast<BinOp_Data *>(expr);
            Register left=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),b->left,out,15);
            Register right=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),b->right,out,15);
            MLGameString yes=InstructionList::GenLabel("OR_TRUE");
            MLGameString end=InstructionList::GenLabel("OR_END");
            out.Add("ibne %s, vi00, %s",left.name.c_str(),yes.c_str());
            out.Add("ibne %s, vi00, %s",right.name.c_str(),yes.c_str());
            out.Add("iaddiu %s, vi00, 0",target.name.c_str());
            out.AddB("b %s",end.c_str());
            out.AddL(yes);
            out.Add("iaddiu %s, vi00, 1",target.name.c_str());
            out.AddL(end);
            return target;
    }
    if(expr->kind==5) {
        BinOp_Data *b=static_cast<BinOp_Data *>(expr);
        int op=b->op->kind;
        if(op==1) {
            Register left=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),b->left,out,15);
            Register right=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),b->right,out,15);
            MLGameString no=InstructionList::GenLabel("AND_FALSE");
            MLGameString end=InstructionList::GenLabel("AND_END");
            out.AddB("ibeq %s, vi00, %s",left.name.c_str(),no.c_str());
            out.AddB("ibeq %s, vi00, %s",right.name.c_str(),no.c_str());
            out.Add("iaddi %s, vi00, 1",target.name.c_str());
            out.AddB("b %s",end.c_str());
            out.AddL(no);
            out.Add("iaddi %s, vi00, 0",target.name.c_str());
            out.AddL(end);
            return target;
        } else if(op==9) {
            MLTempString op("iand"); Arithmetic(target,b->left,b->right,out,op,true); return target;
        } else if(op==8) {
            MLTempString op("ior"); Arithmetic(target,b->left,b->right,out,op,true); return target;
        }
    }
    error=true;
    std::cout << "int bin expr (eq | ne | gt | lt | ge | le | and | or) not implemented yet";
    return target;
}


IR::Register AssembleBinOp(const IR::Register &target,
                            IR::Expr_Data *expr,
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
