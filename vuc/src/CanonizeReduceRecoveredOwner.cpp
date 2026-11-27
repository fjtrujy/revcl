#include "../src/MLHashTable.h"
#include "../src/MLHashFunGameString.h"
#include <cctype>
#include <cstdlib>
// Historical match-only owner for the exact expression reducer.
// Other definitions provide recovered translation-unit context, not an accepted link unit.
#include "../src/MLGameString.h"
#include "../src/ASTNodeList.h"
#include <iostream>

namespace IR {
struct Type_Data { virtual void zzzzMakeRTTIWork(); int kind; explicit Type_Data(int k):kind(k){} };
struct UInt_Data:Type_Data {UInt_Data():Type_Data(1){}}; struct Int_Data:Type_Data {Int_Data():Type_Data(2){}};
struct Operator_Data { virtual void zzzzMakeRTTIWork(); int kind; explicit Operator_Data(int k):kind(k){} };
struct Add_Data:Operator_Data {Type_Data *type; Add_Data(Type_Data *t):Operator_Data(13),type(t){}};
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
    UnOp_Data(UnOperator_Data *const &o, Expr_Data *e):Expr_Data(4),op(o),expr(e) {}
};
struct BinOp_Data : Expr_Data { Operator_Data *op; Expr_Data *left,*right; BinOp_Data(Operator_Data *o,Expr_Data *const &l,Expr_Data *const &r):Expr_Data(5),op(o),left(l),right(r){} };
struct ConstLit_Data : Expr_Data {MLGameString name; ConstLit_Data(const MLGameString &n):Expr_Data(7),name(n){} };
struct ConstExpr_Data : Expr_Data {
    Type_Data *type;
    Expr_Data *expr;
    ConstExpr_Data(Type_Data *t,Expr_Data *e):Expr_Data(6),type(t),expr(e){}
    ConstExpr_Data(const ConstExpr_Data &c):Expr_Data(6),type(c.type),expr(c.expr) {}
};
}
extern bool error;
template<class T> bool Canonize_TryReduceExpr(IR::Expr_Data *,T &);
IR::Expr_Data *Canonize_FoldExpr(IR::Expr_Data *);
bool IsCommutative(IR::Operator_Data *);
bool IsFoldable(IR::Operator_Data *);
MLGameString ConcatenateBinOp(IR::Operator_Data*,const MLGameString&,const MLGameString&);


namespace IR {
struct Stmt_Data { virtual void zzzzMakeRTTIWork(); int kind; };
struct Fragment_Data { virtual void zzzzMakeRTTIWork(); int kind; };
struct FragConstant_Data : Fragment_Data { MLGameString name,output; };
struct FragFunction_Data : Fragment_Data { MLGameString name; int unknown[3]; Stmt_Data *stmt; };
struct Seq_Data : Stmt_Data { Stmt_Data *first, *second; };
struct FunCallStmt_Data : Stmt_Data {
    MLGameString name;
    struct Arguments { int length, capacity; Expr_Data **entries; } args;
};
struct Assign_Data : Stmt_Data { Expr_Data *lhs, *rhs; };
struct For_Data : Stmt_Data {
    Stmt_Data *initial; Expr_Data *condition; Stmt_Data *step, *body;
};
struct Do_Data : Stmt_Data { Expr_Data *condition; Stmt_Data *body; };
struct If_Data : Stmt_Data { Expr_Data *condition; Stmt_Data *body, *otherwise; };
}
typedef MLHashTable<MLGameString, MLGameString, MLHashFun<MLGameString>, 513> Env;
extern Env localEnv,globalEnv;
IR::Expr_Data *Canonize_Reduce(IR::Expr_Data *);
IR::Expr_Data *Canonize_Rotate(IR::Expr_Data *);
template<class T> bool Canonize_TryReduceExpr(IR::Expr_Data *, T &);

void Canonize_Reduce(IR::Stmt_Data *);
MLHashTable<MLGameString, MLGameString, MLHashFun<MLGameString>, 513> globalEnv;
MLHashTable<MLGameString, MLGameString, MLHashFun<MLGameString>, 513> localEnv;
bool IsFoldable(IR::Operator_Data *op)
{
    bool found = false;
    if (op->kind == 13) found = true;
    else if (op->kind == 12) found = true;
    else if (op->kind == 11) found = true;
    else if (op->kind == 10) found = true;
    return found;
}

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

IR::Expr_Data *Canonize_Reduce(IR::Expr_Data *expr)
{
    using namespace IR;
    if (expr->kind == 6) {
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
    } else if (expr->kind == 0) {
        FunCall_Data *f=static_cast<FunCall_Data *>(expr);
        ASTNodeList<Expr_Data *> &args=f->arguments;
        for(int i=0;i<args.Size();++i) args[i]=Canonize_Reduce(args[i]);
        return expr;
    } else if (expr->kind == 2) {
        IndReg_Data *r=static_cast<IndReg_Data *>(expr);
        if (r->index->kind == 6) {
            ConstExpr_Data *c=static_cast<ConstExpr_Data *>(r->index);
            const MLGameString &name=r->name;
            const unsigned &channels=r->channels;
            if (c->type->kind == 1) {
                unsigned index;
                ConstExpr_Data *copy=new ConstExpr_Data(*c);
                if (Canonize_TryReduceExpr(copy,index)) {
                    MLGameString text(MLTempString("%s[%d]", name.c_str(),index));
                    return new Reg_Data(text,r->channels);
                }
            } else if (c->type->kind == 2) {
                int index;
                ConstExpr_Data *copy=new ConstExpr_Data(*c);
                if (Canonize_TryReduceExpr(copy,index)) {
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
    }
    return expr;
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

// The adjacent genuine conversion definitions are needed for the original
// Canonize2 register selection in GCC 3.3.3's compilation-unit context.
namespace IR {
struct Fragment_Data;
struct Module_Data {
    int tag;
    int flag;
    ASTNodeList<Fragment_Data *> fragments;
};
}
extern MLHashTable<MLGameString, MLGameString,
                   MLHashFun<MLGameString>, 513> globalEnv;
void Canonize_Reduce(IR::Fragment_Data *);
void Canonize2_Reduce(IR::Module_Data *module)
{
    if (module->flag) return;
    ASTNodeList<IR::Fragment_Data *> &fragments = module->fragments;
    globalEnv.clear();
    for (int i = 0; i < fragments.length; ++i)
        Canonize_Reduce(fragments.entries[i]);
}
extern MLHashTable<MLGameString, MLGameString, MLHashFun<MLGameString>, 513> localEnv;
extern MLHashTable<MLGameString, MLGameString, MLHashFun<MLGameString>, 513> globalEnv;
extern "C" long __strtol_internal(const char*, char**, int, int);
template<class T> bool ReduceBinOp(IR::Operator_Data*,const T&,const T&,T&);

template<class T>
bool Canonize_TryReduceExpr(IR::Expr_Data *expr,T &out)
{
    switch(expr->kind) {
    case 5: {
        T left=0,right=0;
        T accepted=0;
        if(Canonize_TryReduceExpr(static_cast<IR::BinOp_Data *>(expr)->left,left) &&
           Canonize_TryReduceExpr(static_cast<IR::BinOp_Data *>(expr)->right,right) &&
           ReduceBinOp(static_cast<IR::BinOp_Data *>(expr)->op,left,right,out))
            accepted=1;
        return accepted & 1;
    }
    case 6: {
        IR::Expr_Data *child=static_cast<IR::ConstExpr_Data *>(expr)->expr;
        if(child->kind!=7) return Canonize_TryReduceExpr(child,out);
        MLGameString name(static_cast<IR::ConstLit_Data *>(child)->name);
        for (;;) {
            MLGameString *value=localEnv.FindPtr(name);
            if (!value) break;
            name=*value;
        }
        for (;;) {
            MLGameString *value=globalEnv.FindPtr(name);
            if (!value) break;
            name=*value;
        }
        if (std::isdigit(name.c_str()[0])) {
            out=(T)__strtol_internal(name.c_str(),0,10,0);
            return true;
        }
        break;
    }
    }
    return false;
}

template bool Canonize_TryReduceExpr<unsigned>(IR::Expr_Data*,unsigned&);
template bool Canonize_TryReduceExpr<int>(IR::Expr_Data*,int&);
IR::Expr_Data *Canonize_FoldExpr(IR::Expr_Data *expr)
{
    if (expr->kind==6) {
        IR::ConstExpr_Data *wrapper=(IR::ConstExpr_Data*)expr;
        IR::Expr_Data *child=wrapper->expr;
        if (child->kind==5) {
            IR::BinOp_Data *binary=(IR::BinOp_Data*)child;
            binary->left=Canonize_FoldExpr(binary->left);
            IR::Expr_Data *right=binary->right=Canonize_FoldExpr(binary->right);
            if (IsFoldable(binary->op)) {
                IR::Expr_Data *left=binary->left;
                if (left->kind==6) {
                    IR::Expr_Data *leftChild=((IR::ConstExpr_Data*)left)->expr;
                    if (leftChild->kind==7) {
                        const MLGameString &leftName=((IR::ConstLit_Data*)leftChild)->name;
                        if (right->kind==6) {
                            IR::Expr_Data *rightChild=((IR::ConstExpr_Data*)right)->expr;
                            if (rightChild->kind==7) {
                                const MLGameString &rightName=((IR::ConstLit_Data*)rightChild)->name;
                                MLGameString text=ConcatenateBinOp(binary->op,leftName,rightName);
                                IR::ConstLit_Data *copy=new IR::ConstLit_Data(text);
                                return new IR::ConstExpr_Data(((IR::ConstExpr_Data*)right)->type,copy);
                            }
                        }
                    }
                }
            }
            return expr;
        } else if (child->kind==7) {
            const MLGameString &name=((IR::ConstLit_Data*)child)->name;
            IR::ConstLit_Data *copy=new IR::ConstLit_Data(name);
            return new IR::ConstExpr_Data(wrapper->type,copy);
        }
    }
    error=true;
    std::cout << "illegal operand in const expr!";
    return expr;
}
void Canonize_Reduce(IR::Fragment_Data *fragment)
{
    if (fragment->kind == 2) {
        IR::FragFunction_Data *f=static_cast<IR::FragFunction_Data *>(fragment);
        if (f->stmt) {
            localEnv.clear();
            Canonize_Reduce(f->stmt);
        }
    } else if (fragment->kind == 1) {
        IR::FragConstant_Data *f=static_cast<IR::FragConstant_Data *>(fragment);
        const MLGameString &name=f->name;
        const MLGameString &value=f->output;
        Env::Node *node=new Env::Node(name,MLHashFun<MLGameString>().Hash(name),value);
        unsigned index=node->hash%513;
        node->next=globalEnv.heads[index];
        globalEnv.heads[index]=node;
    }
}
template<class T>
bool ReduceBinOp(IR::Operator_Data *op, const T &lhs, const T &rhs, T &out)
{
    unsigned operation = op->kind;
    if (operation == 13) out = lhs + rhs;
    else if (operation == 12) out = lhs - rhs;
    else if (operation == 11) out = lhs * rhs;
    else if (__builtin_expect(operation == 10, 0)) out = lhs / rhs;
    else if (operation == 7) out = lhs == rhs;
    else if (operation == 6) out = lhs != rhs;
    else if (operation == 5) out = lhs > rhs;
    else if (operation == 4) out = lhs < rhs;
    else if (operation == 3) out = lhs >= rhs;
    else if (operation == 2) out = lhs <= rhs;
    else if (operation == 1) out = lhs && rhs;
    else if (operation == 0) out = lhs || rhs;
    else if (operation == 9) out = lhs & rhs;
    else if (operation == 8) out = lhs | rhs;
    else return true;
    return true;
}

template bool ReduceBinOp<unsigned>(IR::Operator_Data *, const unsigned &,
                                    const unsigned &, unsigned &);
template bool ReduceBinOp<int>(IR::Operator_Data *, const int &,
                               const int &, int &);
MLGameString ConcatenateBinOp(IR::Operator_Data *op, const MLGameString &lhs,
                              const MLGameString &rhs)
{
    const char *word = "";
    if (op->kind == 13) word = "+";
    else if (op->kind == 12) word = "-";
    else if (op->kind == 11) word = "*";
    else if (op->kind == 10) word = "/";
    else if (op->kind == 7) word = "==";
    else if (op->kind == 6) word = "!=";
    else if (op->kind == 5) word = ">";
    else if (op->kind == 4) word = "<";
    else if (op->kind == 3) word = ">=";
    else if (op->kind == 2) word = "<=";
    else if (op->kind == 1) word = "&&";
    else if (op->kind == 0) word = "||";
    else if (op->kind == 9) word = "&";
    else if (op->kind == 8) word = "|";
    MLTempString temporary("(%s%s%s)", lhs.c_str(), word, rhs.c_str());
    return MLGameString(temporary);
}
void Canonize_Reduce(IR::Stmt_Data *stmt)
{
    using namespace IR;
    if (stmt->kind == 7) {
        If_Data *s = static_cast<If_Data *>(stmt);
        s->condition = Canonize_Rotate(Canonize_Reduce(s->condition));
        Canonize_Reduce(s->body);
        if (s->otherwise) Canonize_Reduce(s->otherwise);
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
    } else if (__builtin_expect(stmt->kind == 4, 0)) {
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
                    Env::Node *node = new Env::Node(name, MLHashFun<MLGameString>().Hash(name), text);
                    unsigned index = node->hash % 513;
                    node->next = localEnv.heads[index];
                    localEnv.heads[index] = node;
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

bool IsCommutative(IR::Operator_Data *op)
{
    if (op->kind == 13) return true;
    if (op->kind == 11) return true;
    if (op->kind == 7) return true;
    if (op->kind == 6) return true;
    if (op->kind == 1) return true;
    if (op->kind == 0) return true;
    if (op->kind == 9) return true;
    return op->kind == 8;
}

template <class Key, class Value, class Hasher, int Buckets>
Value *MLHashTable<Key, Value, Hasher, Buckets>::FindPtr(const Key &key)
{
    unsigned hash = Hasher().Hash(key);
    Node *node = heads[hash % Buckets];
    while (node) {
        if (node->hash == hash && Hasher().IsEqual(node->key, key))
            return &node->value;
        node = node->next;
    }
    return 0;
}
template MLGameString *
MLHashTable<MLGameString, MLGameString, MLHashFun<MLGameString>, 513>::
    FindPtr(const MLGameString &key);
template <class Key, class Value, class Hasher, int Buckets>
void MLHashTable<Key, Value, Hasher, Buckets>::clear()
{
    for (int index = 0; index < Buckets; ++index) {
        while (heads[index]) {
            Node *node = heads[index];
            heads[index] = node->next;
            ::operator delete(node);
        }
    }
}


template void MLHashTable<MLGameString, MLGameString, MLHashFun<MLGameString>, 513>::clear();
