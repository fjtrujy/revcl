// Protected provisional partial of AssembleAssign at 0x08054da0.
// Capture the original destination types and format names before reading width.
#include "../src/MLGameString.h"
namespace IR {
struct Type_Data { virtual void zzzzMakeRTTIWork(); int kind; Type_Data(int k=0):kind(k) {} };
struct Array_Data : Type_Data { unsigned channel,width; };
struct Float_Data : Type_Data { unsigned width; };
struct Float4_Data : Type_Data { unsigned channel,width; };
struct Expr_Data { virtual void zzzzMakeRTTIWork(); int kind; Expr_Data(int k=0):kind(k) {} };
struct ConstExpr_Data : Expr_Data { Type_Data *type; Expr_Data *expr; };
struct Reg_Data : Expr_Data {
    MLGameString name; Type_Data *type;
    Reg_Data(const MLGameString &n,Type_Data *t):Expr_Data(3),name(n),type(t) {}
};
struct Mem_Data : Expr_Data { Type_Data *type; Expr_Data *address; };
struct Literal_Data : Expr_Data { MLGameString value; };
struct UnOperator_Data { virtual void zzzzMakeRTTIWork(); int kind; };
struct BinOperator_Data { virtual void zzzzMakeRTTIWork(); int kind; };
struct UnOp_Data : Expr_Data { UnOperator_Data *op; Expr_Data *expr; };
struct BinOp_Data : Expr_Data { BinOperator_Data *op; Expr_Data *left,*right; };
struct Stmt_Data { virtual void zzzzMakeRTTIWork(); int kind; };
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
void AssembleAssign(IR::Stmt_Data *stmt,InstructionList &out) {
    if(stmt->kind==4 && static_cast<Assign_Data *>(stmt)->left->kind==3) {
        Assign_Data *s=static_cast<Assign_Data *>(stmt);
        Reg_Data *l=static_cast<Reg_Data *>(s->left);
        Type_Data *type=l->type;
        if(type->kind==0 && s->right->kind==3
                && static_cast<Reg_Data *>(s->right)->type->kind==0) {
            Reg_Data *r=static_cast<Reg_Data *>(s->right);
            const char *source=r->name.c_str(); const char *dest=l->name.c_str();
            out.Add("_GenericArrayCopy %s, %s, %d",dest,source,static_cast<Array_Data *>(type)->width);
            return;
        }
    }
    if(stmt->kind==4 && static_cast<Assign_Data *>(stmt)->left->kind==3) {
        Assign_Data *s=static_cast<Assign_Data *>(stmt);
        Reg_Data *l=static_cast<Reg_Data *>(s->left);
        Type_Data *type=l->type;
        if(type->kind==0 && ConstantAdd(s->right)) {
            BinOp_Data *r=static_cast<BinOp_Data *>(s->right);
            Expr_Data *offset=new ConstExpr_Data(*static_cast<ConstExpr_Data *>(r->right));
            Register offs=Assemble(Register(InstructionList::GenTmp("tmp"),0),offset,out);
            Register base=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),r->left,out,15);
            const char *offsetText=offs.name.c_str(); const char *baseText=base.name.c_str(); const char *dest=l->name.c_str();
            out.Add("_GenericArrayLoad %s, %s, %s, %d",dest,baseText,offsetText,static_cast<Array_Data *>(type)->width);
            return;
        }
    }
    if(stmt->kind==4 && static_cast<Assign_Data *>(stmt)->left->kind==3) {
        Assign_Data *s=static_cast<Assign_Data *>(stmt);
        Reg_Data *l=static_cast<Reg_Data *>(s->left);
        Type_Data *type=l->type;
        if(type->kind==0) {
            Register base=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),s->right,out,15);
            const char *baseText=base.name.c_str(); const char *dest=l->name.c_str();
            out.Add("_GenericArrayLoad %s, %s, 0, %d",dest,baseText,static_cast<Array_Data *>(type)->width);
            return;
        }
    }
    if(stmt->kind==4 && static_cast<Assign_Data *>(stmt)->left->kind==1) {
        Assign_Data *s=static_cast<Assign_Data *>(stmt);
        Mem_Data *l=static_cast<Mem_Data *>(s->left);
        if(ConstantAdd(l->address) && IsFloatCast(s->right)) {
            BinOp_Data *a=static_cast<BinOp_Data *>(l->address);
            Expr_Data *offset=new ConstExpr_Data(*static_cast<ConstExpr_Data *>(a->right));
            Register offs=Assemble(Register(InstructionList::GenTmp("tmp"),0),offset,out);
            Register value=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),static_cast<UnOp_Data *>(s->right)->expr,out,Channels(l->type));
            Register base=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),a->left,out,15);
            out.Add("isw%s %s, %s(%s)",Suffix(Channels(l->type)),value.name.c_str(),offs.name.c_str(),base.name.c_str());
            return;
        }
    }
    if(stmt->kind==4 && static_cast<Assign_Data *>(stmt)->left->kind==1) {
        Assign_Data *s=static_cast<Assign_Data *>(stmt);
        Mem_Data *l=static_cast<Mem_Data *>(s->left);
        if(IsFloatCast(s->right)) {
            Register value=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),static_cast<UnOp_Data *>(s->right)->expr,out,Channels(l->type));
            Register base=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),l->address,out,15);
            out.Add("isw%s %s, 0(%s)",Suffix(Channels(l->type)),value.name.c_str(),base.name.c_str());
            return;
        }
    }
    if(stmt->kind==4 && static_cast<Assign_Data *>(stmt)->left->kind==1) {
        Assign_Data *s=static_cast<Assign_Data *>(stmt);
        Mem_Data *l=static_cast<Mem_Data *>(s->left);
        if(ConstantAdd(l->address)) {
            BinOp_Data *a=static_cast<BinOp_Data *>(l->address);
            Expr_Data *offset=new ConstExpr_Data(*static_cast<ConstExpr_Data *>(a->right));
            Register offs=Assemble(Register(InstructionList::GenTmp("tmp"),0),offset,out);
            Register value=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),Channels(l->type)),s->right,out,Channels(l->type));
            Register base=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),a->left,out,15);
            out.Add("sq%s %s, %s(%s)",Suffix(Channels(l->type)),value.name.c_str(),offs.name.c_str(),base.name.c_str());
            return;
        }
    }
    if(stmt->kind==4) {
        Assign_Data *s=static_cast<Assign_Data *>(stmt);
        if(s->left->kind==1) {
            Mem_Data *l=static_cast<Mem_Data *>(s->left);
            Register value=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),Channels(l->type)),s->right,out,Channels(l->type));
            Register base=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),l->address,out,15);
            out.Add("sq%s %s, 0(%s)",Suffix(Channels(l->type)),value.name.c_str(),base.name.c_str());
            return;
        }
        if(s->left->kind==3 && static_cast<Reg_Data *>(s->left)->type->kind==3
                && s->right->kind==3 && static_cast<Reg_Data *>(s->right)->type->kind==3) {
            Reg_Data *l=static_cast<Reg_Data *>(s->left),*r=static_cast<Reg_Data *>(s->right);
            Float4_Data *rt=static_cast<Float4_Data *>(r->type);
            Float4_Data *lt=static_cast<Float4_Data *>(l->type);
            if(rt->width) {
                Expr_Data *copy=new Reg_Data(r->name,new Float4_Data(*rt));
                AssembleExprReg(Register(l->name,0),copy,out,lt->channel);
            } else
                out.Add("move%s %s, %s",Suffix(lt->channel),l->name.c_str(),r->name.c_str());
            return;
        }
    }
    if(stmt->kind==4 && static_cast<Assign_Data *>(stmt)->left->kind==3) {
        Assign_Data *s=static_cast<Assign_Data *>(stmt);
        Reg_Data *l=static_cast<Reg_Data *>(s->left);
        if(l->type->kind==4 && s->right->kind==3 && static_cast<Reg_Data *>(s->right)->type->kind==4) {
            Reg_Data *r=static_cast<Reg_Data *>(s->right);
            const MLGameString &ln=l->name, &rn=r->name;
            Float_Data *rt=static_cast<Float_Data *>(r->type);
            Float_Data *lt=new Float_Data(*static_cast<Float_Data *>(l->type));
            Register dst(ln,lt->width);
            Expr_Data *copy=new Reg_Data(rn,new Float_Data(*rt));
            Register value=Assemble(Register(rn,0),copy,out);
            BroadcastMove(dst,value,out);
            return;
        }
    }
    if(stmt->kind==4 && static_cast<Assign_Data *>(stmt)->left->kind==3) {
        Assign_Data *s=static_cast<Assign_Data *>(stmt);
        Reg_Data *l=static_cast<Reg_Data *>(s->left);
        if(s->right->kind==3) {
            out.Add("iadd %s, vi00, %s",l->name.c_str(),static_cast<Reg_Data *>(s->right)->name.c_str());
            return;
        }
    }
    if(stmt->kind==4) {
        Assign_Data *s=static_cast<Assign_Data *>(stmt);
        if(s->left->kind==3) {
            Reg_Data *l=static_cast<Reg_Data *>(s->left);
            AssembleExprReg(Register(l->name,Channels(l->type)),s->right,out,15);
        } else if(s->left->kind==6 && static_cast<ConstExpr_Data *>(s->left)->expr->kind==7) {
            Literal_Data *l=static_cast<Literal_Data *>(static_cast<ConstExpr_Data *>(s->left)->expr);
            Register value=Assemble(Register(InstructionList::GenTmp("tmp"),0),s->right,out);
            out.Add("%s .equ %s",l->value.c_str(),value.name.c_str());
        }
    }
}
