// General expression assembler: SharedFloatEmission checkpoint (reconstruction hypothesis).
// Reconstruction hypothesis, not a byte-exact implementation.
#include "../src/MLGameString.h"
struct AsmVariable;
template<class T> struct ASTNodeList {
    int length,capacity; T *entries;
    T &operator[](int i){return entries[i];}
    const T &operator[](int i)const{return entries[i];}
    int Size() const {return length;}
    void Resize(int expanded){Resize(expanded,entries,length);}
    void Resize(int expanded,T *old,int n){entries=reinterpret_cast<T*>(new char[expanded*sizeof(T)]);if(old)__builtin_memcpy(entries,old,n*sizeof(T));capacity=expanded;length=n;}
    void Add(const T &item){if(length>=capacity)Resize(capacity?2*capacity:16);entries[length++]=item;}
    ASTNodeList &operator+=(const ASTNodeList &o){for(int i=0;i<o.length;++i) Add(o.entries[i]);return *this;}
    ASTNodeList &operator=(const ASTNodeList &o){if(o.capacity){int n=o.length;T *old=o.entries;entries=reinterpret_cast<T*>(new char[o.capacity*sizeof(T)]);if(old)__builtin_memcpy(entries,old,n*sizeof(T));capacity=o.capacity;length=n;}return *this;}
    ASTNodeList():length(0),capacity(0),entries(0){}
    ASTNodeList(const ASTNodeList &other) __attribute__((always_inline));
};
template<class T> inline ASTNodeList<T>::ASTNodeList(const ASTNodeList<T> &other):length(0),capacity(0),entries(0) {
        int cap=other.capacity;
        if (cap) {
            int n=other.length;
            T *old=other.entries;
            entries=reinterpret_cast<T*>(new char[cap*sizeof(T)]);
            if (old) __builtin_memcpy(entries,old,n*sizeof(T));
            capacity=cap;
            length=n;
        }
    }
namespace IR {
struct Type_Data { virtual void zzzzMakeRTTIWork(); int kind; explicit Type_Data(int k=0):kind(k) {} };
struct Array_Data:Type_Data { Type_Data *inner; unsigned count; };
struct Int_Data:Type_Data { Int_Data():Type_Data(2) {} };
struct Float_Data:Type_Data { unsigned width; explicit Float_Data(const unsigned &w):Type_Data(4),width(w) {} };
struct Float4_Data:Type_Data {
    unsigned channel,width;
    Float4_Data(const Float4_Data &o):Type_Data(3) {
        const unsigned &c=o.channel;
        const unsigned &w=o.width;
        channel=c;
        width=w;
    }
};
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
    Reg_Data(const MLGameString &n,Type_Data *const &t):Expr_Data(3),name(n),type(t) {}
};
struct ConstExpr_Data:Expr_Data {
    Type_Data *type; Expr_Data *expr;
    ConstExpr_Data(Type_Data *const &t,Expr_Data *const &e):Expr_Data(6) {expr=e;type=t;}
    ConstExpr_Data(const ConstExpr_Data &o):Expr_Data(6),type(o.type),expr(o.expr) {}
};
struct ConstLit_Data:Expr_Data { MLGameString value; }; typedef ConstLit_Data Literal_Data;
struct FunCallInfo { bool registerReturn; ASTNodeList<bool> format; ASTNodeList<unsigned> parameterFlags; };
struct FunCall_Data:Expr_Data { MLGameString name; ASTNodeList<Expr_Data *> args; FunCallInfo info; };
struct Register {
    MLGameString name; unsigned channels;
    Register(const MLGameString &n,const unsigned &c):name(n),channels(c) {}
    Register(const MLTempString &n,unsigned c):name(n),channels(c) {}
    Register(const char *n,unsigned c):name(n,false),channels(c) {}
};
}
class InstructionList {
public:
    static MLGameString GenTmp(const char *);
    static MLGameString GenLabel(const char *);
    void Add(const char *,...);
    void AddB(const char *,...);
    void AddL(const MLGameString &);
    void AddLineComment(int);
};
IR::Register Assemble(const IR::Register &,IR::Expr_Data *,InstructionList &);
IR::Register AssembleExprReg(const IR::Register &,IR::Expr_Data *,InstructionList &,int);
IR::Register AssembleFunCall(const IR::FunCallInfo &,const IR::Register &,const MLGameString &,ASTNodeList<IR::Expr_Data *> &,InstructionList &);

IR::Register BroadcastMove(const IR::Register &,const IR::Register &,InstructionList &);
IR::Register AssembleBinOp(const IR::Register &,IR::Expr_Data *,InstructionList &);
using namespace IR;
static inline __attribute__((always_inline)) const char *Suffix(unsigned channels) {
    const char *r;
    if(channels==15 || channels==0) r="";
    else {
        MLTempString suffix(".");
        suffix+=MLTempString((channels&1)?"x":"");
        suffix+=MLTempString((channels&2)?"y":"");
        suffix+=MLTempString((channels&4)?"z":"");
        suffix+=MLTempString((channels&8)?"w":"");
        r=suffix.text;
    }
    return r;
}
static inline __attribute__((always_inline)) unsigned ExprChannels(Type_Data *t) {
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
static inline __attribute__((always_inline)) unsigned MemoryChannels(Type_Data &t) { if(t.kind==3) return static_cast<Float4_Data &>(t).channel; if(t.kind==4) return static_cast<Float_Data &>(t).width; return 15; }
static inline __attribute__((always_inline)) Register MakeTmp() {return Register(InstructionList::GenTmp("tmp"),0);}
static inline __attribute__((always_inline)) Type_Data *Int() { return new Int_Data; }
static inline __attribute__((always_inline)) Operator_Data *Sub(Type_Data *const &t) { return new Sub_Data(t); }
static inline __attribute__((always_inline)) Expr_Data *Reg(const MLGameString &n,Type_Data *const &t) { return new Reg_Data(n,t); }
static inline __attribute__((always_inline)) Expr_Data *Binary(Operator_Data *o,Expr_Data *const &l,Expr_Data *const &r) { return new BinOp_Data(o,l,r); }
static inline __attribute__((always_inline)) bool MatchScalarMemory(Expr_Data *e,Float_Data *&type,Expr_Data *const *&address) {
    if(e->kind!=1) return false;
    Mem_Data *m=static_cast<Mem_Data*>(e);
    if(m->type->kind!=4) return false;
    type=static_cast<Float_Data*>(m->type); address=&m->address; return true;
}
static inline __attribute__((always_inline)) void EmitNeg(InstructionList &o,unsigned c,const MLGameString &d,const MLGameString &z,const MLGameString &v) {o.Add("sub%s %s, %s, %s",Suffix(c),d.c_str(),z.c_str(),v.c_str());}
static inline __attribute__((always_inline)) void EmitNeg(InstructionList &o,unsigned c,const MLGameString &d,const char *z,const MLGameString &v) {o.Add("sub%s %s, %s, %s",Suffix(c),d.c_str(),z,v.c_str());}
IR::Register Assemble(const IR::Register &target,IR::Expr_Data *expr,InstructionList &out)
{
    if(expr->kind==5)
        return AssembleBinOp(target,expr,out);
    if(IsUnary(expr,3) && static_cast<Neg_Data *>(static_cast<UnOp_Data *>(expr)->op)->type->kind==3) {
        UnOp_Data *u=static_cast<UnOp_Data *>(expr);
        Float4_Data *type=static_cast<Float4_Data *>(static_cast<Neg_Data *>(u->op)->type);
        Register value=Assemble(target,u->expr,out);
        Register zero(InstructionList::GenTmp("zero"),0);
        if(type->channel&8) {
            out.Add("mul %s, vf00, vf00[x]",zero.name.c_str());
            out.Add("sub%s %s, %s, %s",Suffix(type->channel),target.name.c_str(),zero.name.c_str(),value.name.c_str());
        } else {
            { EmitNeg(out,type->channel,target.name,"vf00",value.name); }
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
            { EmitNeg(out,target.channels,target.name,"vf00",value.name); }
        }
        return target;
    }
    if(__builtin_expect((expr->kind==4),0)) { int opKind=static_cast<UnOp_Data *>(expr)->op->kind;
    if(opKind==3) {
        UnOp_Data *u=static_cast<UnOp_Data *>(expr); Operator_Data *op=Sub(Int()); const MLGameString &zero=MLGameString("vi00",false); Expr_Data *z=Reg(zero,Int()); Expr_Data *neg=Binary(op,z,u->expr);
        return Assemble(target,neg,out);
    }
    if(opKind==4) {
        out.Add("iaddiu %s, vi00, 0",target.name.c_str());
        MLGameString end=InstructionList::GenLabel("END");
        Register value=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),static_cast<UnOp_Data *>(expr)->expr,out,15);
        out.Add("ibne %s, vi00, %s",value.name.c_str(),end.c_str());
        out.Add("iaddiu %s, vi00, 1",target.name.c_str());
        out.AddL(end); goto return_target;
    }
    if(opKind==2 && static_cast<UnOp_Data *>(expr)->expr->kind==1) {
        Mem_Data *m=static_cast<Mem_Data *>(static_cast<UnOp_Data *>(expr)->expr);
        if(m->type->kind==4 && ConstAdd(m->address)) {
            Float_Data *t=static_cast<Float_Data *>(m->type);
            BinOp_Data *a=static_cast<BinOp_Data *>(m->address);
            Expr_Data *copy=new ConstExpr_Data(*static_cast<ConstExpr_Data *>(a->right));
            Register offset=Assemble(Register(InstructionList::GenTmp("tmp"),0),copy,out);
            Register base=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),a->left,out,15);
            { out.Add("ilw%s %s, %s(%s)",Suffix(t->width),target.name.c_str(),offset.name.c_str(),base.name.c_str()); goto return_target; }
        }
    }
    }
    if(IsUnary(expr,2)) {
        Float_Data *t; Expr_Data *const *address;
        if(MatchScalarMemory(static_cast<UnOp_Data *>(expr)->expr,t,address)) {
            Register base=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),*address,out,15);
            { out.Add("ilw%s %s, 0(%s)",Suffix(t->width),target.name.c_str(),base.name.c_str()); goto return_target; }
        }
    }
    if(IsUnary(expr,2) && static_cast<IntCast_Data *>(static_cast<UnOp_Data *>(expr)->op)->type->kind==4) {
        UnOp_Data *u=static_cast<UnOp_Data *>(expr);
        unsigned mask=static_cast<Float_Data *>(static_cast<IntCast_Data *>(u->op)->type)->width;
        const MLGameString &n=InstructionList::GenTmp("tmp"); Register value=AssembleExprReg(Register(n,mask),u->expr,out,15);
        MLTempString suffix=ComponentSuffix(value.channels);
        { const char *component=suffix.text; const char *valueText=value.name.c_str(); const char *targetText=target.name.c_str(); out.Add("mtir %s, %s%s",targetText,valueText,component); goto return_target; }
    }
    if(expr->kind==4) {
    if(static_cast<UnOp_Data *>(expr)->op->kind==2)
        return AssembleExprReg(target,static_cast<UnOp_Data *>(expr)->expr,out,15);
    if(static_cast<UnOp_Data *>(expr)->op->kind==1) { return Assemble(target,static_cast<UnOp_Data *>(expr)->expr,out); }
    if(static_cast<UnOp_Data *>(expr)->op->kind==0) {
        Register value=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),static_cast<UnOp_Data *>(expr)->expr,out,15);
        out.Add("mfir%s %s, %s",Suffix(target.channels),target.name.c_str(),value.name.c_str());
        return target;
    }

    }
    if(expr->kind==6 && static_cast<ConstExpr_Data *>(expr)->type->kind==3 && static_cast<ConstExpr_Data *>(expr)->expr->kind==7) {
            ConstExpr_Data *c=static_cast<ConstExpr_Data *>(expr);
            out.Add("loi %s",static_cast<ConstLit_Data *>(c->expr)->value.c_str());
            return Register("i",0);
        }
    if(expr->kind==6 && static_cast<ConstExpr_Data *>(expr)->type->kind==4 && static_cast<ConstExpr_Data *>(expr)->expr->kind==7) {
            ConstExpr_Data *c=static_cast<ConstExpr_Data *>(expr);
            out.Add("loi %s",static_cast<ConstLit_Data *>(c->expr)->value.c_str());
            return Register("i",0);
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
            out.Add("%s %s, %s, %s",op,target.name.c_str(),left.name.c_str(),right.name.c_str()); goto return_target;
        }
    if(expr->kind==3) {
        Reg_Data *r=static_cast<Reg_Data *>(expr);
        if(r->type->kind==4) {
            MLTempString suffix=ComponentSuffix(static_cast<Float_Data *>(r->type)->width);
            return Register(MLTempString("%s%s",r->name.c_str(),suffix.text),0);
        }
        return Register(r->name,0);
    }
    if(expr->kind==1) { if(ConstAdd(static_cast<Mem_Data *>(expr)->address)) {
        Mem_Data *m=static_cast<Mem_Data *>(expr);
        Type_Data *const & type=m->type;
        BinOp_Data *a=static_cast<BinOp_Data *>(m->address);
        Expr_Data *const & lhs=a->left;
        ConstExpr_Data *rhs=static_cast<ConstExpr_Data *>(a->right);
        Type_Data *const &ct=rhs->type;
        Expr_Data *const &ce=rhs->expr;
        Register base=AssembleExprReg(Register(InstructionList::GenTmp("tmp"),0),lhs,out,MemoryChannels(*type));
        Expr_Data *copy=new ConstExpr_Data(ct,ce);
        Register offset=Assemble(Register(InstructionList::GenTmp("tmp"),0),copy,out);
        out.Add("lq%s %s, %s(%s)",Suffix(MemoryChannels(*type)),target.name.c_str(),offset.name.c_str(),base.name.c_str());
        MLTempString suffix=ComponentSuffix(Component(type));
        return Register(MLTempString("%s%s",target.name.c_str(),suffix.text),0);
    }
    {
        Mem_Data *m=static_cast<Mem_Data *>(expr);
        Type_Data *matchedType=m->type; Type_Data *const & type=m->type;
        Expr_Data *const & address=m->address;
        const Register tmp=MakeTmp(); Register base=AssembleExprReg(tmp,address,out,MemoryChannels(*matchedType));
        const char *baseText=base.name.c_str(); const char *targetText=target.name.c_str(); out.Add("lq%s %s, 0(%s)",Suffix(MemoryChannels(*type)),targetText,baseText);
        MLTempString suffix=ComponentSuffix(Component(type));
        const char *component=suffix.text; return Register(MLTempString("%s%s",target.name.c_str(),component),0);
    }
    }
    if(__builtin_expect((expr->kind!=0),1)) { return_target: return target; }
    { FunCall_Data *f=static_cast<FunCall_Data *>(expr);
    const MLGameString &n=f->name;
    ASTNodeList<Expr_Data *> &args=f->args;
    const FunCallInfo &info=f->info;
    return AssembleFunCall(info,target,n,args,out); }
}
