// Provisional reconstruction of Canonize_Reduce(IR::Expr_Data*).
#include "../src/MLGameString.h"
#include "../src/ASTNodeList.h"
#include <iostream>

namespace IR {
struct Type_Data { virtual void zzzzMakeRTTIWork(); int kind; };
struct Operator_Data { virtual void zzzzMakeRTTIWork(); int kind; };
struct UnOperator_Data { virtual void zzzzMakeRTTIWork(); int kind; };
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
struct IndReg_Data : Expr_Data { MLGameString name; unsigned channels; Expr_Data *index; };
struct Reg_Data : Expr_Data {
    MLGameString name;
    unsigned channels;
    Reg_Data(const MLGameString &n, const unsigned &c):Expr_Data(3),name(n),channels(c) {}
};
struct UnOp_Data : Expr_Data {
    UnOperator_Data *op;
    Expr_Data *expr;
    UnOp_Data(UnOperator_Data *o, Expr_Data *e):Expr_Data(4),op(o),expr(e) {}
};
struct BinOp_Data : Expr_Data { Operator_Data *op; Expr_Data *left,*right; };
struct ConstExpr_Data : Expr_Data {
    Type_Data *type;
    Expr_Data *expr;
    ConstExpr_Data(Type_Data *t, Expr_Data *e):Expr_Data(6),type(t),expr(e) {}
};
}
extern bool error;
template<class T> bool Canonize_TryReduceExpr(IR::Expr_Data *,T &);
IR::Expr_Data *Canonize_FoldExpr(IR::Expr_Data *);
bool IsCommutative(IR::Operator_Data *);

IR::Expr_Data *Canonize_Reduce(IR::Expr_Data *expr)
{
    using namespace IR;
    if (__builtin_expect(expr->kind == 6,0)) {
        ConstExpr_Data *c=static_cast<ConstExpr_Data *>(expr);
        if (c->expr->kind == 4) {
            UnOp_Data *u=static_cast<UnOp_Data *>(c->expr);
            Expr_Data *child=Canonize_FoldExpr(u->expr);
            return new UnOp_Data(u->op,child);
        }
        return Canonize_FoldExpr(expr);
    } else if (expr->kind == 5) {
        BinOp_Data *b=static_cast<BinOp_Data *>(expr);
        b->left=Canonize_Reduce(b->left);
        b->right=Canonize_Reduce(b->right);
        if (b->left->kind==6 && IsCommutative(b->op)) {
            Expr_Data *left=b->left;
            b->left=b->right;
            b->right=left;
        }
        return expr;
    } else if (expr->kind == 4) {
        UnOp_Data *u=static_cast<UnOp_Data *>(expr);
        Expr_Data *child=Canonize_Reduce(u->expr);
        return new UnOp_Data(u->op,child);
    } else if (expr->kind == 1) {
        Mem_Data *m=static_cast<Mem_Data *>(expr);
        m->address=Canonize_Reduce(m->address);
        return expr;
    } else if (expr->kind == 0) {
        FunCall_Data *f=static_cast<FunCall_Data *>(expr);
        ASTNodeList<Expr_Data *> &args=f->arguments;
        for (int i=0; i<args.length;) {
            int index=i++;
            args.entries[index]=Canonize_Reduce(args.entries[index]);
        }
        return expr;
    } else if (expr->kind == 2) {
        IndReg_Data *r=static_cast<IndReg_Data *>(expr);
        if (r->index->kind != 6) return expr;
        ConstExpr_Data *c=static_cast<ConstExpr_Data *>(r->index);
        const MLGameString &name=r->name;
        const unsigned &channels=r->channels;
        if (c->type->kind == 1) {
            unsigned index;
            if (Canonize_TryReduceExpr(new ConstExpr_Data(c->type,c->expr),index)) {
                MLGameString text(MLTempString("%s[%d]", name.c_str(),index));
                return new Reg_Data(text,r->channels);
            }
        } else if (c->type->kind == 2) {
            int index;
            if (Canonize_TryReduceExpr(new ConstExpr_Data(c->type,c->expr),index)) {
                MLGameString text(MLTempString("%s[%d]", name.c_str(),index));
                return new Reg_Data(text,r->channels);
            }
        }
        const char *n=name.c_str();
        error=true;
        std::cout << "Unable to determine register index for var '";
        std::cout << n << "' are you using a param or imported global as index?\n";
        MLGameString text(MLTempString("%s[???]",name.c_str()));
        return new Reg_Data(text,channels);
    }
    return expr;
}
