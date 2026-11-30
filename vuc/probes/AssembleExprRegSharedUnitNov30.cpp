// AssembleExprReg at 0x08051cd0, November 30.
// Match-only combined IR2Asm owner: AssembleExprReg is partial;
// neighboring Assemble and BroadcastMove retain their separate protected recipes.
#include "../src/MLGameString.h"
template<class T> struct ASTNodeList { int length,capacity; T *entries; };
namespace IR {
struct Type_Data { virtual void zzzzMakeRTTIWork(); int kind; explicit Type_Data(int k=0):kind(k) {} };
struct Int_Data:Type_Data { Int_Data():Type_Data(2) {} };
struct Float_Data:Type_Data { unsigned width; };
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
    ConstExpr_Data(const ConstExpr_Data &o):Expr_Data(o),type(o.type),expr(o.expr) {}
};
struct ConstLit_Data:Expr_Data { MLGameString value; }; typedef ConstLit_Data Literal_Data;
struct FunCallInfo { bool registerReturn; ASTNodeList<unsigned char> format; ASTNodeList<unsigned> parameterFlags; };
struct FunCall_Data:Expr_Data { MLGameString name; ASTNodeList<Expr_Data *> args; FunCallInfo info; };
struct Register {
    MLGameString name; unsigned channels;
    Register(const MLGameString &n,unsigned c):name(n),channels(c) {}
};
}
class InstructionList {
public:
    void Add(const char *,...);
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
static inline __attribute__((always_inline)) const char *Suffix(unsigned channels) {
    const char *r="";
    if(channels!=15 && channels!=0) {
        MLTempString suffix(".");
        suffix+=MLTempString(((bool)(channels&1))?"x":"");
        suffix+=MLTempString((channels&2)?"y":"");
        suffix+=MLTempString((channels&4)?"z":"");
        suffix+=MLTempString((channels&8)?"w":"");
        r=suffix.text;
    }
    return r;
}
static inline __attribute__((always_inline)) unsigned Channels(Type_Data *t) {
    if(t->kind==3 || t->kind==4) return static_cast<Float_Data *>(t)->width;
    return 15;
}
static inline __attribute__((always_inline)) unsigned Component(Type_Data *t) {
    if(t->kind==3) return static_cast<Float4_Data *>(t)->width;
    if(t->kind==4) return static_cast<Float_Data *>(t)->width;
    return 0;
}
static inline __attribute__((always_inline)) MLTempString ComponentSuffix(unsigned mask) {
    MLTempString s("");
    if(mask) {
        s+=MLTempString("[");
        s+=MLTempString(mask&1?"x":"");
        s+=MLTempString(mask&2?"y":"");
        s+=MLTempString(mask&4?"z":"");
        s+=MLTempString(mask&8?"w":"");
        s+=MLTempString("]");
    }
    return s;
}
static inline bool IsUnary(Expr_Data *e,int op) {
    return e->kind==4 && static_cast<UnOp_Data *>(e)->op->kind==op;
}
static inline bool ConstAdd(Expr_Data *e) {
    return e->kind==5 && static_cast<BinOp_Data *>(e)->op->kind==13
        && static_cast<BinOp_Data *>(e)->right->kind==6;
}
IR::Register Assemble(const IR::Register &target,IR::Expr_Data *expr,InstructionList &out)
{
    if(expr->kind==5)
        return AssembleBinOp(target,expr,out);
    if(IsUnary(expr,3) && static_cast<Neg_Data *>(static_cast<UnOp_Data *>(expr)->op)->type->kind==3) {
        UnOp_Data *u=static_cast<UnOp_Data *>(expr);
        Float4_Data *type=static_cast<Float4_Data *>(static_cast<Neg_Data *>(u->op)->type);
        Register value=Assemble(target,u->expr,out);
        Register zero(InstructionList::GenTmp("zero"),0);
        if(type->channels&8) {
            out.Add("mul %s, vf00, vf00[x]",zero.name.c_str());
            out.Add("sub%s %s, %s, %s",Suffix(type->channels),target.name.c_str(),zero.name.c_str(),value.name.c_str());
        } else {
            out.Add("sub%s %s, %s, %s",Suffix(type->channels),target.name.c_str(),"vf00",value.name.c_str());
        }
        return target;
    }
    if(IsUnary(expr,3) && static_cast<Neg_Data *>(static_cast<UnOp_Data *>(expr)->op)->type->kind==4) {
        UnOp_Data *u=static_cast<UnOp_Data *>(expr);
        Float_Data *type=static_cast<Float_Data *>(static_cast<Neg_Data *>(u->op)->type);
        Register value=Assemble(target,u->expr,out);
        Register zero(InstructionList::GenTmp("zero"),0);
        if(type->width&8) {
            out.Add("mul %s, vf00, vf00[x]",zero.name.c_str());
            out.Add("sub%s %s, %s, %s",Suffix(target.channels),target.name.c_str(),zero.name.c_str(),value.name.c_str());
        } else {
            out.Add("sub%s %s, %s, %s",Suffix(target.channels),target.name.c_str(),"vf00",value.name.c_str());
        }
        return target;
    }
    if(IsUnary(expr,3)) {
        Type_Data *t=new Int_Data;
        Operator_Data *op=new Sub_Data(t);
        MLGameString zero("vi00",false);
        Type_Data *zt=new Int_Data;
        Expr_Data *z=new Reg_Data(zero,zt);
        Expr_Data *neg=new BinOp_Data(op,z,static_cast<UnOp_Data *>(expr)->expr);
        return Assemble(target,neg,out);
    }
    if(IsUnary(expr,4)) {
        out.Add("iaddiu %s, vi00, 0",target.name.c_str());
        MLGameString end=InstructionList::GenLabel("END");
        Register value=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),static_cast<UnOp_Data *>(expr)->expr,out,15);
        out.Add("ibne %s, vi00, %s",value.name.c_str(),end.c_str());
        out.Add("iaddiu %s, vi00, 1",target.name.c_str());
        out.AddL(end);
        return target;
    }
    if(IsUnary(expr,2) && static_cast<UnOp_Data *>(expr)->expr->kind==1) {
        Mem_Data *m=static_cast<Mem_Data *>(static_cast<UnOp_Data *>(expr)->expr);
        if(m->type->kind==4 && ConstAdd(m->address)) {
            Float_Data *t=static_cast<Float_Data *>(m->type);
            BinOp_Data *a=static_cast<BinOp_Data *>(m->address);
            Expr_Data *copy=new ConstExpr_Data(*static_cast<ConstExpr_Data *>(a->right));
            Register offset=Assemble(Register(InstructionList::GenTmp("tmp"),0),copy,out);
            Register base=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),a->left,out,15);
            out.Add("ilw%s %s, %s(%s)",Suffix(t->width),target.name.c_str(),offset.name.c_str(),base.name.c_str());
            return target;
        }
    }
    if(IsUnary(expr,2) && static_cast<UnOp_Data *>(expr)->expr->kind==1) {
        Mem_Data *m=static_cast<Mem_Data *>(static_cast<UnOp_Data *>(expr)->expr);
        if(m->type->kind==4) {
            Float_Data *t=static_cast<Float_Data *>(m->type);
            Register base=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),m->address,out,15);
            out.Add("ilw%s %s, 0(%s)",Suffix(t->width),target.name.c_str(),base.name.c_str());
            return target;
        }
    }
    if(IsUnary(expr,2) && static_cast<IntCast_Data *>(static_cast<UnOp_Data *>(expr)->op)->type->kind==4) {
        UnOp_Data *u=static_cast<UnOp_Data *>(expr);
        unsigned mask=static_cast<Float_Data *>(static_cast<IntCast_Data *>(u->op)->type)->width;
        Register value=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),mask),u->expr,out,15);
        MLTempString suffix=ComponentSuffix(value.channels);
        out.Add("mtir %s, %s%s",target.name.c_str(),value.name.c_str(),suffix.text);
        return target;
    }
    if(IsUnary(expr,2))
        return AssembleExprReg(target,static_cast<UnOp_Data *>(expr)->expr,out,15);
    if(IsUnary(expr,1))
        return Assemble(target,static_cast<UnOp_Data *>(expr)->expr,out);
    if(IsUnary(expr,0)) {
        Register value=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),static_cast<UnOp_Data *>(expr)->expr,out,15);
        out.Add("mfir%s %s, %s",Suffix(target.channels),target.name.c_str(),value.name.c_str());
        return target;
    }

    if(expr->kind==6 && static_cast<ConstExpr_Data *>(expr)->type->kind==3 && static_cast<ConstExpr_Data *>(expr)->expr->kind==7) {
            ConstExpr_Data *c=static_cast<ConstExpr_Data *>(expr);
            out.Add("loi %s",static_cast<ConstLit_Data *>(c->expr)->value.c_str());
            return Register(MLGameString("i",false),0);
        }
    if(expr->kind==6 && static_cast<ConstExpr_Data *>(expr)->type->kind==4 && static_cast<ConstExpr_Data *>(expr)->expr->kind==7) {
            ConstExpr_Data *c=static_cast<ConstExpr_Data *>(expr);
            out.Add("loi %s",static_cast<ConstLit_Data *>(c->expr)->value.c_str());
            return Register(MLGameString("i",false),0);
        }
    if(expr->kind==6 && static_cast<ConstExpr_Data *>(expr)->expr->kind==7)
            return Register(static_cast<ConstLit_Data *>(static_cast<ConstExpr_Data *>(expr)->expr)->value,0);
    if(expr->kind==6 && static_cast<ConstExpr_Data *>(expr)->expr->kind==5) {
            ConstExpr_Data *c=static_cast<ConstExpr_Data *>(expr);
            BinOp_Data *b=static_cast<BinOp_Data *>(c->expr);
            Register left=Assemble(Register(InstructionList::GenTmp("tmp"),0),b->left,out);
            Register right=Assemble(Register(InstructionList::GenTmp("tmp"),0),b->right,out);
            const char *op="";
            if(b->op->kind==7) op="_const_bool_rel EQ, ";
            else if(b->op->kind==6) op="_const_bool_rel NE, ";
            else if(b->op->kind==5) op="_const_bool_rel GT, ";
            else if(b->op->kind==4) op="_const_bool_rel LT, ";
            else if(b->op->kind==3) op="_const_bool_rel GE, ";
            else if(b->op->kind==2) op="_const_bool_rel LE, ";
            else if(b->op->kind==1) op="_const_bool_and";
            else if(b->op->kind==0) op="_const_bool_or";
            out.Add("%s %s, %s, %s",op,target.name.c_str(),left.name.c_str(),right.name.c_str());
            return target;
        }
    if(expr->kind==3) {
        Reg_Data *r=static_cast<Reg_Data *>(expr);
        if(r->type->kind==4) {
            MLTempString suffix=ComponentSuffix(static_cast<Float_Data *>(r->type)->width);
            return Register(MLGameString(MLTempString("%s%s",r->name.c_str(),suffix.text)),0);
        }
        return Register(r->name,0);
    }
    if(expr->kind==1) {
        Mem_Data *m=static_cast<Mem_Data *>(expr);
        if(ConstAdd(m->address)) {
            BinOp_Data *a=static_cast<BinOp_Data *>(m->address);
            Register base=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),a->left,out,15);
            Expr_Data *copy=new ConstExpr_Data(*static_cast<ConstExpr_Data *>(a->right));
            Register offset=Assemble(Register(InstructionList::GenTmp("tmp"),0),copy,out);
            out.Add("lq%s %s, %s(%s)",Suffix(Channels(m->type)),target.name.c_str(),offset.name.c_str(),base.name.c_str());
            MLTempString suffix=ComponentSuffix(Component(m->type));
            return Register(MLGameString(MLTempString("%s%s",target.name.c_str(),suffix.text)),0);
        }
        Register base=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),m->address,out,Channels(m->type));
        out.Add("lq%s %s, 0(%s)",Suffix(Channels(m->type)),target.name.c_str(),base.name.c_str());
        MLTempString suffix=ComponentSuffix(Component(m->type));
        return Register(MLGameString(MLTempString("%s%s",target.name.c_str(),suffix.text)),0);
    }
    if(expr->kind==0) {
        FunCall_Data *f=static_cast<FunCall_Data *>(expr);
        return AssembleFunCall(f->info,target,f->name,f->args,out);
    }
    return target;
}

IR::Register AssembleExprReg(const IR::Register &target,IR::Expr_Data *expr,InstructionList &out,int channels) {
    using namespace IR;
    if(expr->kind==6) {
        ConstExpr_Data *c=static_cast<ConstExpr_Data *>(expr);
        Register value=Assemble(target,expr,out);
        Type_Data *type=c->type;
        if (type->kind==3) return BroadcastMove(target,value,out);
        if(type->kind==4) return BroadcastMove(target,value,out);
        if(type->kind==2) {
            out.Add("iaddi %s, vi00, %s",target.name.c_str(),value.name.c_str());
            goto return_target;
        }
        if(type->kind==1) {
            out.Add("iaddiu %s, vi00, %s",target.name.c_str(),value.name.c_str());
            return target;
        }
        return Assemble(target,expr,out);
    }

    if(__builtin_expect(expr->kind==4 && static_cast<UnOp_Data *>(expr)->op->kind==1,0)) {
        Expr_Data *arg=static_cast<UnOp_Data *>(expr)->expr;
        if(arg->kind==6) {
            Expr_Data *literal=static_cast<ConstExpr_Data *>(arg)->expr;
            if(literal->kind==7) {
                const MLGameString &name=MLGameString("0.000000e+00",false);
                if(static_cast<Literal_Data *>(literal)->value==name) {
                    out.Add("mul%s %s, vf00, vf00[x]",Suffix(target.channels),target.name.c_str());
                    goto return_target;
                }
            }
        }
    }
    if(expr->kind==4 && static_cast<UnOp_Data *>(expr)->op->kind==1) {
        Expr_Data *arg=static_cast<UnOp_Data *>(expr)->expr;
        if(arg->kind==6) {
            Expr_Data *literal=static_cast<ConstExpr_Data *>(arg)->expr;
            if(literal->kind==7) {
                const MLGameString &name=MLGameString("0.000000e+000",false);
                if(static_cast<Literal_Data *>(literal)->value==name) {
                    out.Add("mul%s %s, vf00, vf00[x]",Suffix(target.channels),target.name.c_str());
                    goto return_target;
                }
            }
        }
    }
    if(expr->kind==4 && static_cast<UnOp_Data *>(expr)->op->kind==1) return AssembleExprReg(target,static_cast<UnOp_Data *>(expr)->expr,out,15);

    if(expr->kind==3) {
        Reg_Data *reg=static_cast<Reg_Data *>(expr);
        Type_Data *type=reg->type;
        if(type->kind==3) {
            if(!static_cast<Float4_Data *>(type)->width)
                goto fallback;
            const Register &v=Assemble(target,expr,out);
            return BroadcastMove(target,v,out);
        }
        else if(type->kind==4) {
            const unsigned mask=static_cast<Float_Data *>(type)->width;
            const MLGameString &regName=reg->name;
            if(mask!=target.channels)
                return BroadcastMove(target,Assemble(target,expr,out),out);
            return Register(regName,mask);
        }
    }

    if(expr->kind==1) {
        Mem_Data *mem=static_cast<Mem_Data *>(expr);
        Type_Data *type=mem->type;
        if(type->kind==3) {
            if(!static_cast<Float4_Data *>(type)->width)
                goto fallback;
            const Register &v=Assemble(target,expr,out);
            return BroadcastMove(target,v,out);
        }
        else if(type->kind==4) return BroadcastMove(target,Assemble(target,expr,out),out);
    }

fallback:
    return Assemble(target,expr,out);
return_target:
    return target;
}
IR::Register BroadcastMove(const IR::Register &result,
                           const IR::Register &input,
                           InstructionList &output)
{
    if (result.channels & 7) {
        const char *inputName=input.name.c_str();
        const char *resultName=result.name.c_str();
        unsigned mask=result.channels & 7;
        const char *suffix=Suffix(mask);
        output.Add("add%s %s, vf00, %s", suffix, resultName, inputName);
    }
    if (result.channels & 8) {
        output.Add("mul.w %s, vf00, %s", result.name.c_str(), input.name.c_str());
    }
    return result;
}
