// Byte-exact VUC IR addition-tree rotation at 0x0804fa50.
// Type names and historical source boundaries remain provisional.
#include "ASTNodeList.h"

namespace IR {
struct Type_Data {
    virtual void zzzzMakeRTTIWork();
    int kind;
    explicit Type_Data(int k):kind(k) {}
};
struct UInt_Data : Type_Data { UInt_Data():Type_Data(1) {} };
struct Int_Data : Type_Data { Int_Data():Type_Data(2) {} };
struct Operator_Data {
    virtual void zzzzMakeRTTIWork();
    int kind;
    explicit Operator_Data(int k):kind(k) {}
};
struct Add_Data : Operator_Data {
    Type_Data *type;
    explicit Add_Data(Type_Data *t):Operator_Data(13),type(t) {}
};
struct UnOperator_Data;
struct Expr_Data {
    virtual void zzzzMakeRTTIWork();
    int kind;
    explicit Expr_Data(int k=0):kind(k) {}
};
struct FunCall_Data : Expr_Data {
    void *call;
    ASTNodeList<Expr_Data *> arguments;
};
struct Mem_Data : Expr_Data { void *memory; Expr_Data *address; };
struct UnOp_Data : Expr_Data {
    UnOperator_Data *op;
    Expr_Data *expr;
    UnOp_Data(UnOperator_Data *const &o, Expr_Data *e):Expr_Data(4),op(o),expr(e) {}
};
struct BinOp_Data : Expr_Data {
    Operator_Data *op;
    Expr_Data *left,*right;
    BinOp_Data(Operator_Data *o, Expr_Data *const &l,Expr_Data *const &r):Expr_Data(5),op(o),left(l),right(r) {}
};
struct ConstExpr_Data : Expr_Data {
    Type_Data *type;
    Expr_Data *expr;
    ConstExpr_Data(const ConstExpr_Data &c):Expr_Data(6),type(c.type),expr(c.expr) {}
};
}

IR::Expr_Data *Canonize_Rotate(IR::Expr_Data *expr)
{
    using namespace IR;
    if (__builtin_expect(expr->kind==5,0)) {
        BinOp_Data *b=static_cast<BinOp_Data *>(expr);
        Expr_Data *&left=b->left;
        Expr_Data *&right=b->right;
        left=Canonize_Rotate(left);
        right=Canonize_Rotate(right);
        if (left->kind==5) {
            BinOp_Data *child=static_cast<BinOp_Data *>(left);
            if (child->op->kind==13 && static_cast<Add_Data *>(child->op)->type->kind==2 && child->right->kind==6)
                {
                    ConstExpr_Data *constant=static_cast<ConstExpr_Data *>(child->right);
                    Type_Data *outerType=new Int_Data;
                    Add_Data *outer=new Add_Data(outerType);
                    Type_Data *innerType=new Int_Data;
                    Add_Data *inner=new Add_Data(innerType);
                    Expr_Data *combined=new BinOp_Data(inner,child->left,right);
                    Expr_Data *copy=new ConstExpr_Data(*constant);
                    return new BinOp_Data(outer,combined,copy);
                }
        }
        if (left->kind==5) {
            BinOp_Data *child=static_cast<BinOp_Data *>(left);
            if (child->op->kind==13 && static_cast<Add_Data *>(child->op)->type->kind==1 && child->right->kind==6)
                {
                    ConstExpr_Data *constant=static_cast<ConstExpr_Data *>(child->right);
                    Type_Data *outerType=new UInt_Data;
                    Add_Data *outer=new Add_Data(outerType);
                    Type_Data *innerType=new UInt_Data;
                    Add_Data *inner=new Add_Data(innerType);
                    Expr_Data *combined=new BinOp_Data(inner,child->left,right);
                    Expr_Data *copy=new ConstExpr_Data(*constant);
                    return new BinOp_Data(outer,combined,copy);
                }
        }
        if (right->kind==5) {
            BinOp_Data *child=static_cast<BinOp_Data *>(right);
            if (child->op->kind==13 && static_cast<Add_Data *>(child->op)->type->kind==2 && child->right->kind==6)
                {
                    ConstExpr_Data *constant=static_cast<ConstExpr_Data *>(child->right);
                    Type_Data *outerType=new Int_Data;
                    Add_Data *outer=new Add_Data(outerType);
                    Type_Data *innerType=new Int_Data;
                    Add_Data *inner=new Add_Data(innerType);
                    Expr_Data *combined=new BinOp_Data(inner,child->left,left);
                    Expr_Data *copy=new ConstExpr_Data(*constant);
                    return new BinOp_Data(outer,combined,copy);
                }
        }
        if (right->kind==5) {
            BinOp_Data *child=static_cast<BinOp_Data *>(right);
            if (child->op->kind==13 && static_cast<Add_Data *>(child->op)->type->kind==1 && child->right->kind==6)
                {
                    ConstExpr_Data *constant=static_cast<ConstExpr_Data *>(child->right);
                    Type_Data *outerType=new UInt_Data;
                    Add_Data *outer=new Add_Data(outerType);
                    Type_Data *innerType=new UInt_Data;
                    Add_Data *inner=new Add_Data(innerType);
                    Expr_Data *combined=new BinOp_Data(inner,child->left,left);
                    Expr_Data *copy=new ConstExpr_Data(*constant);
                    return new BinOp_Data(outer,combined,copy);
                }
        }
    } else if (expr->kind==4) {
        UnOp_Data *u=static_cast<UnOp_Data *>(expr);
        Expr_Data *child=Canonize_Rotate(u->expr);
        return new UnOp_Data(u->op,child);
    } else if (expr->kind==1) {
        Mem_Data *m=static_cast<Mem_Data *>(expr);
        m->address=Canonize_Rotate(m->address);
    } else if (expr->kind==0) {
        FunCall_Data *f=static_cast<FunCall_Data *>(expr);
        ASTNodeList<Expr_Data *> &args=f->arguments;
        for(int i=0;i<args.Size();++i) args[i]=Canonize_Rotate(args[i]);
    }
    return expr;
}
