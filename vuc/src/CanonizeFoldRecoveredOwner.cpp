// Historical exact owner: Canonize_FoldExpr with genuine numeric conversion context.
#include "../src/MLGameString.h"
#include <iostream>
namespace IR {
struct Type_Data { virtual void zzzzMakeRTTIWork(); int kind; };
struct Operator_Data { virtual void zzzzMakeRTTIWork(); int operation; };
struct Expr_Data {
    virtual void typeInfo();
    int kind;
    Expr_Data():kind(0) {}
    explicit Expr_Data(int k):kind(k) {}
};
struct ConstLit_Data : Expr_Data {
    MLGameString name;
    explicit ConstLit_Data(const MLGameString &v):Expr_Data(7),name(v) {}
};
struct ConstExpr_Data : Expr_Data {
    Type_Data *type;
    Expr_Data *expr;
    ConstExpr_Data(Type_Data *o,Expr_Data *e):Expr_Data(6),type(o),expr(e) {}
};
struct BinOp_Data : Expr_Data {
    Operator_Data *op;
    Expr_Data *left;
    Expr_Data *right;
};
}
extern bool error;
bool IsFoldable(IR::Operator_Data *);
MLGameString ConcatenateBinOp(IR::Operator_Data*,const MLGameString&,const MLGameString&);
IR::Expr_Data *Canonize_FoldExpr(IR::Expr_Data *);

struct LiteralCopy {
    IR::Expr_Data *copy;
    LiteralCopy(const MLGameString &n):copy(new IR::ConstLit_Data(n)){}
    operator IR::Expr_Data*() const{return copy;}
};

extern "C" double __strtod_internal(const char *, char **, int);
extern "C" long __strtol_internal(const char *, char **, int, int);

bool ConvVal(const MLGameString &string, float &value)
{
    value = __strtod_internal(string.c_str(), 0, 0);
    return true;
}
bool ConvVal(const MLGameString &string, int &value)
{
    value = __strtol_internal(string.c_str(), 0, 10, 0);
    return true;
}
bool ConvVal(const MLGameString &string, unsigned &value)
{
    value = __strtol_internal(string.c_str(), 0, 10, 0);
    return true;
}

IR::Expr_Data *Canonize_FoldExpr(IR::Expr_Data *expr)
{
    if (expr->kind == 6) {
        IR::ConstExpr_Data *wrapper = (IR::ConstExpr_Data*)expr;
        IR::Expr_Data *child = wrapper->expr;
        if (!__builtin_expect(child->kind == 5 || child->kind == 7, 0))
            goto illegal;
        switch (child->kind) {
        default:
            break;
        case 5: {
            IR::BinOp_Data *binary = (IR::BinOp_Data*)child;
            binary->left = Canonize_FoldExpr(binary->left);
            IR::Expr_Data *right = Canonize_FoldExpr(binary->right);
            binary->right = right;
            if (IsFoldable(binary->op)) {
                IR::Expr_Data *left = binary->left;
                if (left->kind == 6) {
                    IR::Expr_Data *lc = ((IR::ConstExpr_Data*)left)->expr;
                    if (lc->kind == 7) {
                        const MLGameString &ln = ((IR::ConstLit_Data*)lc)->name;
                        if (right->kind == 6) {
                            IR::Expr_Data *rc = ((IR::ConstExpr_Data*)right)->expr;
                            if (rc->kind == 7) {
                                const MLGameString &rn = ((IR::ConstLit_Data*)rc)->name;
                                MLGameString text = ConcatenateBinOp(binary->op,ln,rn);
                                IR::ConstLit_Data *copy = new IR::ConstLit_Data(text);
                                return new IR::ConstExpr_Data(((IR::ConstExpr_Data*)right)->type,copy);
                            }
                        }
                    }
                }
            }
            return expr;
        }
        case 7: {
            const MLGameString &name = ((IR::ConstLit_Data*)child)->name;
            LiteralCopy lit(name);
            child = lit;
            return new IR::ConstExpr_Data(wrapper->type,child);
        }
        }
    }
illegal:
    error = true;
    std::cout << "illegal operand in const expr!";
    return expr;
}
