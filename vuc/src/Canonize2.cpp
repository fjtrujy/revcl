#include "IRKinds.h"
#include <iostream>
#include <cctype>
#include <cstdlib>
#include "MLGameString.h"
#include "MLHashFunGameString.h"
#include "ASTNodeList.h"

template <class Key, class Value, class Hasher, int Buckets>
struct MLHashTable {
    struct Node {
        Key key;
        unsigned hash;
        Value value;
        Node *next;
        Node(const Key &k, unsigned h, const Value &v) : key(k), hash(h), value(v) {}
    };
    Node *heads[Buckets];
    MLHashTable() {
        for (int i = 0; i < Buckets; ++i) heads[i] = 0;
    }
    ~MLHashTable() { clear(); }
    Value *FindPtr(const Key &key);
    void clear() {
        for (int index = 0; index < Buckets; ++index) {
            while (heads[index]) {
                Node *node = heads[index];
                heads[index] = node->next;
                ::operator delete(node);
            }
        }
    }
};

namespace IR {
struct Type_Data {
    virtual void zzzzMakeRTTIWork() {}
    int kind;
    explicit Type_Data(int k) : kind(k) {}
};
struct UInt_Data : Type_Data { UInt_Data() : Type_Data(IR::TypeUInt) {} };
struct Int_Data : Type_Data { Int_Data() : Type_Data(IR::TypeInt) {} };

struct Operator_Data {
    virtual void zzzzMakeRTTIWork() {}
    int kind;
    explicit Operator_Data(int k) : kind(k) {}
};
struct Add_Data : Operator_Data {
    Type_Data *type;
    explicit Add_Data(Type_Data *t) : Operator_Data(IR::OpAdd), type(t) {}
};

struct UnOperator_Data {
    virtual void zzzzMakeRTTIWork();
    int kind;
};

struct Expr_Data {
    virtual void zzzzMakeRTTIWork() {}
    int kind;
    explicit Expr_Data(int k = 0) : kind(k) {}
};
struct FunCall_Data : Expr_Data {
    void *call;
    ASTNodeList<Expr_Data *> arguments;
};
struct Mem_Data : Expr_Data {
    void *memory;
    Expr_Data *address;
};
// These fields carry type pointers. The historical 32-bit view uses an
// unsigned word to reproduce the original compiler's instruction selection.
#ifdef REVCL_VUC_NATIVE_ABI
typedef Type_Data *RegisterTypeWord;
#else
typedef unsigned RegisterTypeWord;
#endif
struct IndReg_Data : Expr_Data {
    MLGameString name;
    RegisterTypeWord channels;
    Expr_Data *index;
};
struct Reg_Data : Expr_Data {
    MLGameString name;
    RegisterTypeWord channels;
    Reg_Data(const MLGameString &n, const RegisterTypeWord &c) : Expr_Data(IR::ExprRegister), name(n), channels(c) {}
};
struct UnOp_Data : Expr_Data {
    UnOperator_Data *operation;
    Expr_Data *expr;
    UnOp_Data(UnOperator_Data *const &o, Expr_Data *e) : Expr_Data(IR::ExprUnary), operation(o), expr(e) {}
};
struct BinOp_Data : Expr_Data {
    Operator_Data *operation;
    Expr_Data *left, *right;
    BinOp_Data(Operator_Data *o, Expr_Data *const &l, Expr_Data *const &r)
        : Expr_Data(IR::ExprBinary), operation(o), left(l), right(r) {}
};
struct ConstLit_Data : Expr_Data {
    MLGameString name;
    explicit ConstLit_Data(const MLGameString &n) : Expr_Data(IR::ExprLiteral), name(n) {}
};
struct ConstExpr_Data : Expr_Data {
    Type_Data *type;
    Expr_Data *expr;
    ConstExpr_Data(Type_Data *t, Expr_Data *e) : Expr_Data(IR::ExprConstant), type(t), expr(e) {}
    ConstExpr_Data(const ConstExpr_Data &c) : Expr_Data(IR::ExprConstant), type(c.type), expr(c.expr) {}
};

struct Stmt_Data { virtual void zzzzMakeRTTIWork(); int kind; };
struct Fragment_Data { virtual void zzzzMakeRTTIWork(); int kind; };
struct FragConstant_Data : Fragment_Data { MLGameString name, output; };
struct FragFunction_Data : Fragment_Data { MLGameString name;
#ifdef REVCL_VUC_NATIVE_ABI
    ASTNodeList<MLGameString> parameters;
#else
    int unknown[3];
#endif
    Stmt_Data *stmt; };
struct Module_Data {
#ifdef REVCL_VUC_NATIVE_ABI
    void *tag;
#else
    int tag;
#endif
    int flag;
    ASTNodeList<Fragment_Data *> fragments;
};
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
struct If_Data : Stmt_Data { Expr_Data *condition; Stmt_Data *body, *otherwise; };
}

typedef MLHashTable<MLGameString, MLGameString, MLHashFun<MLGameString>, 513> Env;

extern bool error;
extern "C" double __strtod_internal(const char *, char **, int);
extern "C" long __strtol_internal(const char *, char **, int, int);

static Env globalEnv;
static Env localEnv;

bool IsFoldable(IR::Operator_Data *);
IR::Expr_Data *Canonize_Reduce(IR::Expr_Data *);
IR::Expr_Data *Canonize_Rotate(IR::Expr_Data *);
template <class T> static bool Canonize_TryReduceExpr(IR::Expr_Data *, T &);
template <class T> static bool ReduceBinOp(IR::Operator_Data *, const T &, const T &, T &);

inline bool IsCommutative(IR::Operator_Data *op)
{
    if (op->kind == IR::OpAdd) return true;
    if (op->kind == IR::OpMultiply) return true;
    if (op->kind == IR::OpEqual) return true;
    if (op->kind == IR::OpNotEqual) return true;
    if (op->kind == IR::OpLogicalAnd) return true;
    if (op->kind == IR::OpLogicalOr) return true;
    if (op->kind == IR::OpBitwiseAnd) return true;
    return op->kind == IR::OpBitwiseOr;
}

static MLGameString ConcatenateBinOp(IR::Operator_Data *op, const MLGameString &lhs,
                                     const MLGameString &rhs)
{
    const char *word = "";
    if (op->kind == IR::OpAdd) word = "+";
    else if (op->kind == IR::OpSubtract) word = "-";
    else if (op->kind == IR::OpMultiply) word = "*";
    else if (op->kind == IR::OpDivide) word = "/";
    else if (op->kind == IR::OpEqual) word = "==";
    else if (op->kind == IR::OpNotEqual) word = "!=";
    else if (op->kind == IR::OpGreater) word = ">";
    else if (op->kind == IR::OpLess) word = "<";
    else if (op->kind == IR::OpGreaterEqual) word = ">=";
    else if (op->kind == IR::OpLessEqual) word = "<=";
    else if (op->kind == IR::OpLogicalAnd) word = "&&";
    else if (op->kind == IR::OpLogicalOr) word = "||";
    else if (op->kind == IR::OpBitwiseAnd) word = "&";
    else if (op->kind == IR::OpBitwiseOr) word = "|";
    MLTempString temporary("(%s%s%s)", lhs.c_str(), word, rhs.c_str());
    return MLGameString(temporary);
}

struct LiteralCopy {
    IR::Expr_Data *copy;
    LiteralCopy(const MLGameString &n) : copy(new IR::ConstLit_Data(n)) {}
    operator IR::Expr_Data *() const { return copy; }
};

static IR::Expr_Data *Canonize_FoldExpr(IR::Expr_Data *expr)
{
    if (expr->kind == IR::ExprConstant) {
        IR::ConstExpr_Data *wrapper = (IR::ConstExpr_Data *)expr;
        IR::Expr_Data *child = wrapper->expr;
        if (!__builtin_expect(child->kind == IR::ExprBinary || child->kind == IR::ExprLiteral, 0))
            goto illegal;
        if (child->kind == IR::ExprBinary) {
            IR::BinOp_Data *binary = (IR::BinOp_Data *)child;
            binary->left = Canonize_FoldExpr(binary->left);
            IR::Expr_Data *right = Canonize_FoldExpr(binary->right);
            binary->right = right;
            if (IsFoldable(binary->operation)) {
                IR::Expr_Data *left = binary->left;
                if (left->kind == IR::ExprConstant) {
                    IR::Expr_Data *lc = ((IR::ConstExpr_Data *)left)->expr;
                    if (lc->kind == IR::ExprLiteral) {
                        const MLGameString &ln = ((IR::ConstLit_Data *)lc)->name;
                        if (right->kind == IR::ExprConstant) {
                            IR::Expr_Data *rc = ((IR::ConstExpr_Data *)right)->expr;
                            if (rc->kind == IR::ExprLiteral) {
                                const MLGameString &rn = ((IR::ConstLit_Data *)rc)->name;
                                MLGameString text = ConcatenateBinOp(binary->operation, ln, rn);
                                IR::ConstLit_Data *copy = new IR::ConstLit_Data(text);
                                return new IR::ConstExpr_Data(((IR::ConstExpr_Data *)right)->type, copy);
                            }
                        }
                    }
                }
            }
            return expr;
        } else {
            const MLGameString &name = ((IR::ConstLit_Data *)child)->name;
            LiteralCopy lit(name);
            child = lit;
            return new IR::ConstExpr_Data(wrapper->type, child);
        }
    }
illegal:
    error = true;
    std::cout << "illegal operand in const expr!";
    return expr;
}

bool IsFoldable(IR::Operator_Data *op)
{
    bool found = false;
    if (op->kind == IR::OpAdd) found = true;
    else if (op->kind == IR::OpSubtract) found = true;
    else if (op->kind == IR::OpMultiply) found = true;
    else if (op->kind == IR::OpDivide) found = true;
    return found;
}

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
    if (expr->kind == IR::ExprConstant) {
        ConstExpr_Data *c = static_cast<ConstExpr_Data *>(expr);
        if (c->expr->kind == IR::ExprUnary) {
            UnOp_Data *u = static_cast<UnOp_Data *>(c->expr);
            Expr_Data *child = Canonize_FoldExpr(u->expr);
            return new UnOp_Data(u->operation, child);
        }
        return Canonize_FoldExpr(expr);
    } else if (expr->kind == IR::ExprBinary) {
        BinOp_Data *b = static_cast<BinOp_Data *>(expr);
        b->left = Canonize_Reduce(b->left);
        b->right = Canonize_Reduce(b->right);
        if (b->left->kind == IR::ExprConstant && IsCommutative(b->operation)) {
            Expr_Data *left = b->left;
            b->left = b->right;
            b->right = left;
        }
        return expr;
    } else if (expr->kind == IR::ExprUnary) {
        UnOp_Data *u = static_cast<UnOp_Data *>(expr);
        Expr_Data *child = Canonize_Reduce(u->expr);
        return new UnOp_Data(u->operation, child);
    } else if (expr->kind == IR::ExprMemory) {
        Mem_Data *m = static_cast<Mem_Data *>(expr);
        m->address = Canonize_Reduce(m->address);
    } else if (expr->kind == IR::ExprCall) {
        FunCall_Data *f = static_cast<FunCall_Data *>(expr);
        ASTNodeList<Expr_Data *> &args = f->arguments;
        for (int i = 0; i < args.Size(); ++i) args[i] = Canonize_Reduce(args[i]);
        return expr;
    } else if (expr->kind == IR::ExprIndexedRegister) {
        IndReg_Data *r = static_cast<IndReg_Data *>(expr);
        if (r->index->kind == IR::ExprConstant) {
            ConstExpr_Data *c = static_cast<ConstExpr_Data *>(r->index);
            const MLGameString &name = r->name;
            const RegisterTypeWord &channels = r->channels;
            if (c->type->kind == IR::TypeUInt) {
                unsigned index;
                ConstExpr_Data *copy = new ConstExpr_Data(*c);
                if (Canonize_TryReduceExpr(copy, index)) {
                    MLGameString text(MLTempString("%s[%d]", name.c_str(), index));
                    return new Reg_Data(text, r->channels);
                }
            } else if (c->type->kind == IR::TypeInt) {
                int index;
                ConstExpr_Data *copy = new ConstExpr_Data(*c);
                if (Canonize_TryReduceExpr(copy, index)) {
                    MLGameString text(MLTempString("%s[%d]", name.c_str(), index));
                    return new Reg_Data(text, r->channels);
                }
            }
            const char *n = name.c_str();
            error = true;
            std::cout << "Unable to determine register index for var \x27";
            std::cout << n << "\x27 are you using a param or imported global as index?\n";
            MLGameString text(MLTempString("%s[???]", name.c_str()));
            return new Reg_Data(text, channels);
        }
    }
    return expr;
}

IR::Expr_Data *Canonize_Rotate(IR::Expr_Data *expr)
{
    using namespace IR;
    if (__builtin_expect(expr->kind == IR::ExprBinary, 0)) {
        BinOp_Data *b = static_cast<BinOp_Data *>(expr);
        Expr_Data *&left = b->left;
        Expr_Data *&right = b->right;
        left = Canonize_Rotate(left);
        right = Canonize_Rotate(right);
        if (left->kind == IR::ExprBinary) {
            BinOp_Data *child = static_cast<BinOp_Data *>(left);
            if (child->operation->kind == IR::OpAdd && static_cast<Add_Data *>(child->operation)->type->kind == IR::TypeInt && child->right->kind == IR::ExprConstant) {
                ConstExpr_Data *constant = static_cast<ConstExpr_Data *>(child->right);
                Type_Data *outerType = new Int_Data;
                Add_Data *outer = new Add_Data(outerType);
                Type_Data *innerType = new Int_Data;
                Add_Data *inner = new Add_Data(innerType);
                Expr_Data *combined = new BinOp_Data(inner, child->left, right);
                Expr_Data *copy = new ConstExpr_Data(*constant);
                return new BinOp_Data(outer, combined, copy);
            }
        }
        if (left->kind == IR::ExprBinary) {
            BinOp_Data *child = static_cast<BinOp_Data *>(left);
            if (child->operation->kind == IR::OpAdd && static_cast<Add_Data *>(child->operation)->type->kind == IR::TypeUInt && child->right->kind == IR::ExprConstant) {
                ConstExpr_Data *constant = static_cast<ConstExpr_Data *>(child->right);
                Type_Data *outerType = new UInt_Data;
                Add_Data *outer = new Add_Data(outerType);
                Type_Data *innerType = new UInt_Data;
                Add_Data *inner = new Add_Data(innerType);
                Expr_Data *combined = new BinOp_Data(inner, child->left, right);
                Expr_Data *copy = new ConstExpr_Data(*constant);
                return new BinOp_Data(outer, combined, copy);
            }
        }
        if (right->kind == IR::ExprBinary) {
            BinOp_Data *child = static_cast<BinOp_Data *>(right);
            if (child->operation->kind == IR::OpAdd && static_cast<Add_Data *>(child->operation)->type->kind == IR::TypeInt && child->right->kind == IR::ExprConstant) {
                ConstExpr_Data *constant = static_cast<ConstExpr_Data *>(child->right);
                Type_Data *outerType = new Int_Data;
                Add_Data *outer = new Add_Data(outerType);
                Type_Data *innerType = new Int_Data;
                Add_Data *inner = new Add_Data(innerType);
                Expr_Data *combined = new BinOp_Data(inner, child->left, left);
                Expr_Data *copy = new ConstExpr_Data(*constant);
                return new BinOp_Data(outer, combined, copy);
            }
        }
        if (right->kind == IR::ExprBinary) {
            BinOp_Data *child = static_cast<BinOp_Data *>(right);
            if (child->operation->kind == IR::OpAdd && static_cast<Add_Data *>(child->operation)->type->kind == IR::TypeUInt && child->right->kind == IR::ExprConstant) {
                ConstExpr_Data *constant = static_cast<ConstExpr_Data *>(child->right);
                Type_Data *outerType = new UInt_Data;
                Add_Data *outer = new Add_Data(outerType);
                Type_Data *innerType = new UInt_Data;
                Add_Data *inner = new Add_Data(innerType);
                Expr_Data *combined = new BinOp_Data(inner, child->left, left);
                Expr_Data *copy = new ConstExpr_Data(*constant);
                return new BinOp_Data(outer, combined, copy);
            }
        }
    } else if (expr->kind == IR::ExprUnary) {
        UnOp_Data *u = static_cast<UnOp_Data *>(expr);
        Expr_Data *child = Canonize_Rotate(u->expr);
        return new UnOp_Data(u->operation, child);
    } else if (expr->kind == IR::ExprMemory) {
        Mem_Data *m = static_cast<Mem_Data *>(expr);
        m->address = Canonize_Rotate(m->address);
    } else if (expr->kind == IR::ExprCall) {
        FunCall_Data *f = static_cast<FunCall_Data *>(expr);
        ASTNodeList<Expr_Data *> &args = f->arguments;
        for (int i = 0; i < args.Size(); ++i) args[i] = Canonize_Rotate(args[i]);
    }
    return expr;
}

static void Canonize_Reduce(IR::Stmt_Data *stmt)
{
    using namespace IR;
    if (stmt->kind == IR::StmtIf) {
        If_Data *s = static_cast<If_Data *>(stmt);
        s->condition = Canonize_Rotate(Canonize_Reduce(s->condition));
        Canonize_Reduce(s->body);
        if (s->otherwise) Canonize_Reduce(s->otherwise);
    } else if (stmt->kind == IR::StmtDo) {
        Do_Data *s = static_cast<Do_Data *>(stmt);
        Canonize_Reduce(s->body);
        s->condition = Canonize_Rotate(Canonize_Reduce(s->condition));
    } else if (stmt->kind == IR::StmtFor) {
        For_Data *s = static_cast<For_Data *>(stmt);
        if (s->initial) Canonize_Reduce(s->initial);
        if (s->condition) s->condition = Canonize_Rotate(Canonize_Reduce(s->condition));
        Canonize_Reduce(s->body);
        if (s->step) Canonize_Reduce(s->step);
    } else if (__builtin_expect(stmt->kind == IR::StmtAssign, 0)) {
        Assign_Data *s = static_cast<Assign_Data *>(stmt);
        Expr_Data *&lhs = s->lhs;
        Expr_Data *&rhs = s->rhs;
        if (lhs->kind == IR::ExprConstant) {
            Expr_Data *child = static_cast<ConstExpr_Data *>(lhs)->expr;
            if (child->kind == IR::ExprLiteral) {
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
    } else if (stmt->kind == IR::StmtCall) {
        FunCallStmt_Data *s = static_cast<FunCallStmt_Data *>(stmt);
        FunCallStmt_Data::Arguments &args = s->args;
        for (int i = 0; i < args.length; ++i) {
            Expr_Data *&entry = args.entries[i];
            entry = Canonize_Rotate(Canonize_Reduce(entry));
        }
    } else if (stmt->kind == IR::StmtJump) {
        return;
    } else if (stmt->kind == IR::StmtSequence) {
        Seq_Data *s = static_cast<Seq_Data *>(stmt);
        Canonize_Reduce(s->first);
        Canonize_Reduce(s->second);
    }
}

static void Canonize_Reduce(IR::Fragment_Data *fragment)
{
    if (fragment->kind == IR::FragmentFunction) {
        IR::FragFunction_Data *f = static_cast<IR::FragFunction_Data *>(fragment);
        if (f->stmt) {
            localEnv.clear();
            Canonize_Reduce(f->stmt);
        }
    } else if (fragment->kind == IR::FragmentConstant) {
        IR::FragConstant_Data *f = static_cast<IR::FragConstant_Data *>(fragment);
        const MLGameString &name = f->name;
        const MLGameString &value = f->output;
        Env::Node *node = new Env::Node(name, MLHashFun<MLGameString>().Hash(name), value);
        unsigned index = node->hash % 513;
        node->next = globalEnv.heads[index];
        globalEnv.heads[index] = node;
    }
}

void Canonize2_Reduce(IR::Module_Data *module)
{
    if (module->flag) return;
    ASTNodeList<IR::Fragment_Data *> &fragments = module->fragments;
    globalEnv.clear();
    for (int i = 0; i < fragments.length; ++i)
        Canonize_Reduce(fragments.entries[i]);
}

template <class T>
static bool Canonize_TryReduceExpr(IR::Expr_Data *expr, T &out)
{
    switch (expr->kind) {
    case IR::ExprBinary: {
        T left = 0, right = 0;
        T accepted = 0;
        if (Canonize_TryReduceExpr(static_cast<IR::BinOp_Data *>(expr)->left, left) &&
            Canonize_TryReduceExpr(static_cast<IR::BinOp_Data *>(expr)->right, right) &&
            ReduceBinOp(static_cast<IR::BinOp_Data *>(expr)->operation, left, right, out))
            accepted = 1;
        return accepted & 1;
    }
    case IR::ExprConstant: {
        IR::Expr_Data *child = static_cast<IR::ConstExpr_Data *>(expr)->expr;
        if (child->kind != IR::ExprLiteral) return Canonize_TryReduceExpr(child, out);
        MLGameString name(static_cast<IR::ConstLit_Data *>(child)->name);
        for (;;) {
            MLGameString *value = localEnv.FindPtr(name);
            if (!value) break;
            name = *value;
        }
        for (;;) {
            MLGameString *value = globalEnv.FindPtr(name);
            if (!value) break;
            name = *value;
        }
        if (std::isdigit(name.c_str()[0])) {
            out = (T)__strtol_internal(name.c_str(), 0, 10, 0);
            return true;
        }
        break;
    }
    }
    return false;
}

template <class T>
static bool ReduceBinOp(IR::Operator_Data *op, const T &lhs, const T &rhs, T &out)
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
