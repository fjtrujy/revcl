// Standalone structural partial: indexed vector store retains the RHS field reference.
#include "../src/MLGameString.h"
namespace IR {
struct Type_Data { virtual void zzzzMakeRTTIWork(); unsigned kind; Type_Data(unsigned k=0):kind(k) {} };
struct Array_Data : Type_Data { Type_Data *inner; unsigned count; };
struct Float_Data : Type_Data { unsigned width; explicit Float_Data(const unsigned &w):Type_Data(4),width(w) {} };
struct Float4_Data : Type_Data { unsigned channel,width; Float4_Data(const Float4_Data &o):Type_Data(3),channel(o.channel),width(o.width) {} };
struct Expr_Data { virtual void zzzzMakeRTTIWork(); unsigned kind; Expr_Data(unsigned k=0):kind(k) {} };
struct ConstExpr_Data : Expr_Data { Type_Data *type; Expr_Data *expr; ConstExpr_Data(const ConstExpr_Data &o):Expr_Data(6),type(o.type),expr(o.expr) {} ConstExpr_Data(Type_Data *const &t,Expr_Data *const &e):Expr_Data(6),type(t),expr(e) {} };
struct Reg_Data : Expr_Data {
    MLGameString name; Type_Data *type;
    Reg_Data(const MLGameString &n,Type_Data *t):Expr_Data(3),name(n),type(t) {}
};
struct Mem_Data : Expr_Data { Type_Data *type; Expr_Data *address; };
struct Literal_Data : Expr_Data { MLGameString value; };
struct UnOperator_Data { virtual void zzzzMakeRTTIWork(); unsigned kind; };
struct BinOperator_Data { virtual void zzzzMakeRTTIWork(); unsigned kind; };
struct UnOp_Data : Expr_Data { UnOperator_Data *op; Expr_Data *expr; };
struct BinOp_Data : Expr_Data { BinOperator_Data *op; Expr_Data *left,*right; };
struct Stmt_Data { virtual void zzzzMakeRTTIWork(); unsigned kind; };
struct Assign_Data : Stmt_Data { Expr_Data *left,*right; int line; };
struct Register {
    MLGameString name; unsigned channels;
    Register(const MLGameString &n,unsigned c):name(n),channels(c) {}
};
}
class InstructionList { public: void Add(const char *,...); static MLGameString GenTmp(const char *); };
IR::Register Assemble(const IR::Register &,IR::Expr_Data *,InstructionList &);
IR::Register AssembleExprReg(const IR::Register &,IR::Expr_Data *,InstructionList &,int);
IR::Register BroadcastMove(const IR::Register &,const IR::Register &,InstructionList &);
using namespace IR;
static inline unsigned Channels(Type_Data *type) {
    if (type->kind==3) return static_cast<Float4_Data *>(type)->channel;
    if (type->kind==4) return static_cast<Float_Data *>(type)->width;
    return 15;
}
static inline const char *Suffix(unsigned mask) {
    if (mask==15 || mask==0) return "";
    MLTempString channels(".");
    channels+=MLTempString(mask&1 ? "x":"");
    channels+=MLTempString(mask&2 ? "y":"");
    channels+=MLTempString(mask&4 ? "z":"");
    channels+=MLTempString(mask&8 ? "w":"");
    return channels.text;
}
static inline bool ConstantAdd(Expr_Data *e) {
    return e->kind==5 && static_cast<BinOp_Data *>(e)->op->kind==13
        && static_cast<BinOp_Data *>(e)->right->kind==6;
}
static inline bool IsFloatCast(Expr_Data *e) {
    return e->kind==4 && static_cast<UnOp_Data *>(e)->op->kind==0;
}
static inline __attribute__((always_inline)) Register ScalarValue(const MLGameString &n, Expr_Data *const &e,InstructionList &out) { const Register &target=Register(n,0); Register result=Assemble(target,e,out); return result; }
static inline __attribute__((always_inline)) void AssembleRegisterTarget(const MLGameString &n,Type_Data *const &type,Expr_Data *const &e,InstructionList &out) { const Register &target=Register(n,Channels(type)); AssembleExprReg(target,e,out,15); }
static inline __attribute__((always_inline)) Expr_Data *CopyReg(const MLGameString &n,Type_Data *t) {
    return new Reg_Data(n,t);
}
static inline __attribute__((always_inline)) Expr_Data *CopyVectorReg(const MLGameString &n,const Float4_Data &t) {
    Float4_Data *t2=new Float4_Data(t);
    return CopyReg(n,t2);
}
static inline __attribute__((always_inline)) bool BindMemoryIndexedVector(Mem_Data *l,Assign_Data *s,Type_Data *const *&type, Expr_Data *&baseExpr, Expr_Data *const *&right,ConstExpr_Data *&constant) { type=&l->type; Expr_Data *address=l->address; if(address->kind!=5)return false; BinOp_Data *a=static_cast<BinOp_Data *>(address); if(a->op->kind!=13)return false; ConstExpr_Data *c=static_cast<ConstExpr_Data *>(a->right); if(c->kind!=6)return false; constant=c; baseExpr=a->left; right=&s->right; return true; }
void AssembleAssign(IR::Stmt_Data *stmt,InstructionList &out) {
    if(stmt->kind==4 && static_cast<Assign_Data *>(stmt)->left->kind==3) {
        Assign_Data *s=static_cast<Assign_Data *>(stmt);
        Reg_Data *l=static_cast<Reg_Data *>(s->left);
        Type_Data *type=l->type;
        if(type->kind==0 && s->right->kind==3
                && static_cast<Reg_Data *>(s->right)->type->kind==0) {
            Reg_Data *r=static_cast<Reg_Data *>(s->right);
            const MLGameString &destName=l->name; const MLGameString &sourceName=r->name;
            const char *source=sourceName.c_str(); const char *dest=destName.c_str();
            out.Add("_GenericArrayCopy %s, %s, %d",dest,source,static_cast<Array_Data *>(type)->count);
            return;
        }
    }
    if(stmt->kind==4 && static_cast<Assign_Data *>(stmt)->left->kind==3) {
        Assign_Data *s=static_cast<Assign_Data *>(stmt);
        Reg_Data *l=static_cast<Reg_Data *>(s->left);
        Type_Data *type=l->type;
        if(type->kind==0 && ConstantAdd(s->right)) {
            const MLGameString &destName=l->name;
            BinOp_Data *r=static_cast<BinOp_Data *>(s->right);
            ConstExpr_Data *constant=static_cast<ConstExpr_Data *>(r->right);
            Expr_Data *offset=new ConstExpr_Data(constant->type,constant->expr);
            Register offs=Assemble(Register(InstructionList::GenTmp("tmp"),0),offset,out);
            Register base=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),r->left,out,15);
            const char *offsetText=offs.name.c_str(); const char *baseText=base.name.c_str(); const char *dest=destName.c_str();
            out.Add("_GenericArrayLoad %s, %s, %s, %d",dest,baseText,offsetText,static_cast<Array_Data *>(type)->count);
            return;
        }
    }
    if(stmt->kind==4 && static_cast<Assign_Data *>(stmt)->left->kind==3) {
        Assign_Data *s=static_cast<Assign_Data *>(stmt);
        Reg_Data *l=static_cast<Reg_Data *>(s->left);
        Type_Data *type=l->type;
        if(type->kind==0) {
            const MLGameString &destName=l->name;
            Register base=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),s->right,out,15);
            const char *baseText=base.name.c_str(); const char *dest=destName.c_str();
            out.Add("_GenericArrayLoad %s, %s, 0, %d",dest,baseText,static_cast<Array_Data *>(type)->count);
            return;
        }
    }
    if(stmt->kind==4 && static_cast<Assign_Data *>(stmt)->left->kind==1) {
        Assign_Data *s=static_cast<Assign_Data *>(stmt);
        Mem_Data *l=static_cast<Mem_Data *>(s->left);
        if(ConstantAdd(l->address) && IsFloatCast(s->right)) {
            BinOp_Data *a=static_cast<BinOp_Data *>(l->address);
            Type_Data *const &type=l->type; Expr_Data *const &baseExpr=a->left;
            Expr_Data *offset=new ConstExpr_Data(*static_cast<ConstExpr_Data *>(a->right));
            const Register &offs=Assemble(Register(InstructionList::GenTmp("tmp"),0),offset,out);
            Expr_Data *operand=static_cast<UnOp_Data *>(s->right)->expr;
            const Register &value=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),operand,out,Channels(l->type));
            Register base=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),baseExpr,out,15);
            const char *baseText=base.name.c_str(); const char *offsetText=offs.name.c_str(); const char *valueText=value.name.c_str();
            out.Add("isw%s %s, %s(%s)",Suffix(Channels(type)),valueText,offsetText,baseText);
            return;
        }
    }
    if(stmt->kind==4 && static_cast<Assign_Data *>(stmt)->left->kind==1) {
        Assign_Data *s=static_cast<Assign_Data *>(stmt);
        Mem_Data *l=static_cast<Mem_Data *>(s->left);
        if(IsFloatCast(s->right)) {
            Type_Data *const &type=l->type; Expr_Data *const &baseExpr=l->address;
            Expr_Data *operand=static_cast<UnOp_Data *>(s->right)->expr;
            const Register &value=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),operand,out,Channels(type));
            Register base=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),baseExpr,out,15);
            const char *baseText=base.name.c_str(); const char *valueText=value.name.c_str();
            out.Add("isw%s %s, 0(%s)",Suffix(Channels(type)),valueText,baseText);
            return;
        }
    }
    if(stmt->kind==4 && static_cast<Assign_Data *>(stmt)->left->kind==1) {
        Assign_Data *s=static_cast<Assign_Data *>(stmt);
        Mem_Data *l=static_cast<Mem_Data *>(s->left);

        Type_Data *const *boundtype; Expr_Data *boundbaseExpr; Expr_Data *const *boundright; ConstExpr_Data *constant;
        if(BindMemoryIndexedVector(l,s,boundtype,boundbaseExpr,boundright,constant)) {
            Type_Data *const &type=*boundtype;
            Expr_Data *baseExpr=boundbaseExpr;
            Expr_Data *const &right=*boundright;
            Expr_Data *const &e=constant->expr; Type_Data *t=constant->type;
            Expr_Data *offset=new ConstExpr_Data(t,e);
            const Register &offs=Assemble(Register(InstructionList::GenTmp("tmp"),0),offset,out);
            const Register &value=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),Channels(l->type)),right,out,Channels(type));
            Register base=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),baseExpr,out,15);

            out.Add("sq%s %s, %s(%s)",Suffix(Channels(type)),value.name.c_str(),offs.name.c_str(),base.name.c_str());
            return;
        }
    }
    if(stmt->kind==4) {
        Assign_Data *s=static_cast<Assign_Data *>(stmt);
        if(s->left->kind==1) {
            Mem_Data *l=static_cast<Mem_Data *>(s->left);
            Type_Data *const &type=l->type; Expr_Data *baseExpr=l->address; Expr_Data *const &right=s->right;
            unsigned mask; if(l->type->kind==3 || l->type->kind==4) mask=static_cast<Float_Data *>(l->type)->width; else mask=15; unsigned channel=Channels(type); const Register &value=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),channel),right,out,mask);
            Register base=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),baseExpr,out,15);
            const char *baseText=base.name.c_str(); const char *valueText=value.name.c_str();
            out.Add("sq%s %s, 0(%s)",Suffix(Channels(type)),valueText,baseText);
            return;
        }
        if(s->left->kind==3 && static_cast<Reg_Data *>(s->left)->type->kind==3
                && s->right->kind==3 && static_cast<Reg_Data *>(s->right)->type->kind==3) {
            Reg_Data *l=static_cast<Reg_Data *>(s->left),*r=static_cast<Reg_Data *>(s->right);
            Float4_Data *lt=static_cast<Float4_Data *>(l->type);
            Type_Data *const &rightType=r->type;
            const MLGameString &ln=l->name;
            const MLGameString &rn=r->name;
            if(static_cast<Float4_Data *>(rightType)->width) {
                AssembleExprReg(Register(ln,0),CopyVectorReg(rn,*static_cast<Float4_Data *>(rightType)),out,lt->channel);
            } else
                out.Add("move%s %s, %s",Suffix(lt->channel),ln.c_str(),rn.c_str());
            return;
        }
    }
    if(stmt->kind==4 && static_cast<Assign_Data *>(stmt)->left->kind==3) {
        Assign_Data *s=static_cast<Assign_Data *>(stmt);
        Reg_Data *l=static_cast<Reg_Data *>(s->left);
        Float_Data *leftType=static_cast<Float_Data *>(l->type);
        if(leftType->kind==4 && s->right->kind==3 && static_cast<Reg_Data *>(s->right)->type->kind==4) {
            Reg_Data *r=static_cast<Reg_Data *>(s->right);
            Float_Data *rt=static_cast<Float_Data *>(r->type);
            const MLGameString &ln=l->name;
            const MLGameString &rn=r->name;
            Float_Data *lt=new Float_Data(leftType->width);
            const Register &dst=Register(ln,lt->width);
            Float_Data *copyType=new Float_Data(rt->width);
            const Register &value=Assemble(Register(rn,0),CopyReg(rn,copyType),out);
            BroadcastMove(dst,value,out);
            return;
        }
    }
    if(stmt->kind==4 && static_cast<Assign_Data *>(stmt)->left->kind==3) {
        Assign_Data *s=static_cast<Assign_Data *>(stmt);
        Reg_Data *l=static_cast<Reg_Data *>(s->left);
        if(s->right->kind==3) {
            const MLGameString &ln=l->name, &rn=static_cast<Reg_Data *>(s->right)->name;
            const char *source=rn.c_str(); const char *dest=ln.c_str(); out.Add("iadd %s, vi00, %s",dest,source);
            return;
        }
    }
    if(stmt->kind==4) {
        Assign_Data *s=static_cast<Assign_Data *>(stmt);
        if(s->left->kind==3) {
            Reg_Data *l=static_cast<Reg_Data *>(s->left);
            const MLGameString &ln=l->name; Expr_Data *const &right=s->right;
            AssembleRegisterTarget(ln,l->type,right,out);
        } else if(s->left->kind==6 && static_cast<ConstExpr_Data *>(s->left)->expr->kind==7) {
            Literal_Data *l=static_cast<Literal_Data *>(static_cast<ConstExpr_Data *>(s->left)->expr);
            const MLGameString &literal=l->value;
            const char *valueText=Assemble(Register(InstructionList::GenTmp("tmp"),0),s->right,out).name.c_str(); out.Add("%s .equ %s",literal.c_str(),valueText);
        }
    }
}
