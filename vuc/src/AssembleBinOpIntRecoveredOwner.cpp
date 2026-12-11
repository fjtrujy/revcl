#include "../src/MLGameString.h"
#include <iostream>
#include <cctype>
#include <cstdlib>
namespace IR {
struct Type_Data { virtual void zzzzMakeRTTIWork(); int kind; explicit Type_Data(int k):kind(k) {} };
struct UInt_Data : Type_Data { UInt_Data():Type_Data(1) {} };
struct Operator_Data { virtual void zzzzMakeRTTIWork(); int kind; explicit Operator_Data(int k):kind(k) {} };
struct Sub_Data : Operator_Data { Type_Data *type; explicit Sub_Data(Type_Data *const &t):Operator_Data(12),type(t) {} };
struct Expr_Data { virtual void zzzzMakeRTTIWork(); int kind; explicit Expr_Data(int k=0):kind(k) {} };
struct ConstExpr_Data : Expr_Data {
    Type_Data *type;
    Expr_Data *expr;
    ConstExpr_Data(Type_Data *const &t,Expr_Data *const &e):Expr_Data(6),type(t),expr(e) {}
};
struct ConstLit_Data : Expr_Data { MLGameString value; };
struct BinOp_Data : Expr_Data {
    Operator_Data *op;
    Expr_Data *left,*right;
    BinOp_Data(Operator_Data *const &o,Expr_Data *const &l,Expr_Data *const &r):Expr_Data(5),op(o),left(l),right(r) {}
};
struct Register {
    MLGameString name;
    unsigned channels;
    Register(const MLGameString &n,unsigned c):name(n),channels(c) {}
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
extern bool error;
extern "C" long __strtol_internal(const char *,char **,int,int);
using namespace IR;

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

extern int __p2_g[16];
void __peep2_shift_fn(int *p) {
  __p2_g[0] = 10;
  __p2_g[1] = 11;
  __p2_g[2] = 12;
  __p2_g[3] = 13;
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
