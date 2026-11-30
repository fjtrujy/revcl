// Historical match-only nested fold dispatch; not byte-exact.
#include "../src/MLGameString.h"
#include <iostream>
namespace IR {
template<class T> struct Ref { T *p; Ref(T *v):p(v){} operator T*() const{return p;} T *operator->() const{return p;} Ref &operator=(T *v){p=v;return *this;} T *const &Get() const{return p;} };

struct Type_Data { virtual void zzzzMakeRTTIWork(); int kind; };
struct Operator_Data { virtual void zzzzMakeRTTIWork(); int operation; };
struct Expr_Data {
    virtual void typeInfo();
    unsigned kind;
    Expr_Data():kind(0) {}
    explicit Expr_Data(unsigned k):kind(k) {}
};
struct ConstLit_Data : Expr_Data {
    MLGameString name;
    explicit ConstLit_Data(const MLGameString &v):Expr_Data(7),name(v) {}
};
struct ConstExpr_Data : Expr_Data {
    Ref<Type_Data> type;
    Ref<Expr_Data> expr;
    ConstExpr_Data(Type_Data *o,Expr_Data *e):Expr_Data(6),type(o),expr(e) {}
};
struct BinOp_Data : Expr_Data {
    Ref<Operator_Data> op;
    Ref<Expr_Data> left;
    Ref<Expr_Data> right;
};
}
extern bool error;
bool IsFoldable(IR::Operator_Data *);
MLGameString ConcatenateBinOp(IR::Operator_Data*,const MLGameString&,const MLGameString&);

IR::Expr_Data *Canonize_FoldExpr(IR::Expr_Data *expr)
{
    if (expr->kind == 6) {
        IR::ConstExpr_Data *wrapper = (IR::ConstExpr_Data *)expr;
        IR::Expr_Data *child = wrapper->expr;
        switch (child->kind) {
        case 5: {
            IR::BinOp_Data *binary = (IR::BinOp_Data *)child;
            binary->left = Canonize_FoldExpr(binary->left);
            IR::Expr_Data *right = Canonize_FoldExpr(binary->right);
            binary->right = right;
            if (IsFoldable(binary->op)) {
                IR::Expr_Data *left = binary->left;
                if (left->kind == 6) {
                    IR::Expr_Data *leftChild = ((IR::ConstExpr_Data *)left)->expr;
                    if (leftChild->kind == 7 && right->kind == 6) {
                        IR::Expr_Data *rightChild = ((IR::ConstExpr_Data *)right)->expr;
                        if (rightChild->kind == 7) {
                            const MLGameString &leftName = ((IR::ConstLit_Data *)leftChild)->name;
                            const MLGameString &rightName = ((IR::ConstLit_Data *)rightChild)->name;
                            MLGameString text = ConcatenateBinOp(binary->op, leftName, rightName);
                            IR::Expr_Data *copy = new IR::ConstLit_Data(text);
                            return new IR::ConstExpr_Data(((IR::ConstExpr_Data *)right)->type, copy);
                        }
                    }
                }
            }
            return expr;
        }
        case 7: {
            const MLGameString &name = ((IR::ConstLit_Data *)child)->name;
            IR::Expr_Data *copy = new IR::ConstLit_Data(name);
            return new IR::ConstExpr_Data(wrapper->type, copy);
        }
        case 0:
        default:
            break;
        }
    }
    error = true;
    std::cout << "illegal operand in const expr!";
    return expr;
}
