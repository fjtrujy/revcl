// Experimental statement canonicalization, reconstructed from 0x08050920.
#include "../src/MLGameString.h"
#include "../src/MLHashFunGameString.h"
#include "../src/MLHashTable.h"

namespace IR {
struct Expr_Data { virtual void zzzzMakeRTTIWork(); int kind; };
struct ConstLit_Data : Expr_Data { MLGameString name; };
struct ConstExpr_Data : Expr_Data { void *op; Expr_Data *expr; };
struct Stmt_Data { virtual void zzzzMakeRTTIWork(); int kind; };
struct Seq_Data : Stmt_Data { Stmt_Data *first, *second; };
struct FunCallStmt_Data : Stmt_Data {
    void *call;
    struct Arguments { int length, capacity; Expr_Data **entries; } args;
};
struct Assign_Data : Stmt_Data { Expr_Data *lhs, *rhs; };
struct For_Data : Stmt_Data {
    Stmt_Data *initial; Expr_Data *condition; Stmt_Data *step, *body;
};
struct Do_Data : Stmt_Data { Expr_Data *condition; Stmt_Data *body; };
struct If_Data : Stmt_Data { Expr_Data *condition; Stmt_Data *body; };
}
typedef MLHashTable<MLGameString, MLGameString, MLHashFun<MLGameString>, 513> Env;
extern Env localEnv;
IR::Expr_Data *Canonize_Reduce(IR::Expr_Data *);
IR::Expr_Data *Canonize_Rotate(IR::Expr_Data *);
template<class T> bool Canonize_TryReduceExpr(IR::Expr_Data *, T &);
struct ConstantBinding {
    MLGameString key;
    unsigned hash;
    MLGameString value;
    ConstantBinding *next;
    ConstantBinding(const MLGameString &k, const MLGameString &v, unsigned h)
        : key(k), hash(h), value(v) {}
};
void Canonize_Reduce(IR::Stmt_Data *stmt)
{
    using namespace IR;
    if (stmt->kind == 7) {
        If_Data *s = static_cast<If_Data *>(stmt);
        s->condition = Canonize_Rotate(Canonize_Reduce(s->condition));
        Canonize_Reduce(s->body);
    } else if (stmt->kind == 6) {
        Do_Data *s = static_cast<Do_Data *>(stmt);
        Canonize_Reduce(s->body);
        s->condition = Canonize_Rotate(Canonize_Reduce(s->condition));
    } else if (stmt->kind == 5) {
        For_Data *s = static_cast<For_Data *>(stmt);
        if (s->initial) Canonize_Reduce(s->initial);
        if (s->condition) s->condition = Canonize_Rotate(Canonize_Reduce(s->condition));
        Canonize_Reduce(s->body);
        if (s->step) Canonize_Reduce(s->step);
    } else if (stmt->kind == 4) {
        Assign_Data *s = static_cast<Assign_Data *>(stmt);
        Expr_Data *&lhs=s->lhs;
        Expr_Data *&rhs=s->rhs;
        if (lhs->kind == 6) {
            Expr_Data *child = static_cast<ConstExpr_Data *>(lhs)->expr;
            if (child->kind == 7) {
                const MLGameString &name = static_cast<ConstLit_Data *>(child)->name;
                int value;
                if (Canonize_TryReduceExpr(rhs, value)) {
                    MLGameString text(MLTempString("%d", value));
                    ConstantBinding *node = new ConstantBinding(name, text, MLHashFun<MLGameString>().Hash(name));
                    unsigned index = node->hash % 513;
                    node->next = reinterpret_cast<ConstantBinding *>(localEnv.heads[index]);
                    localEnv.heads[index] = reinterpret_cast<Env::Node *>(node);
                }
            }
        }
        rhs = Canonize_Rotate(Canonize_Reduce(rhs));
        lhs = Canonize_Rotate(Canonize_Reduce(lhs));
    } else if (stmt->kind == 3) {
        FunCallStmt_Data *s = static_cast<FunCallStmt_Data *>(stmt);
        FunCallStmt_Data::Arguments &args=s->args;
        for (int i=0; i<args.length; ++i) {
            Expr_Data *&entry=args.entries[i];
            entry=Canonize_Rotate(Canonize_Reduce(entry));
        }
    } else if (stmt->kind == 2) {
        return;
    } else if (stmt->kind == 1) {
        Seq_Data *s = static_cast<Seq_Data *>(stmt);
        Canonize_Reduce(s->first);
        Canonize_Reduce(s->second);
    }
}
