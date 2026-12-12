#include "IRKinds.h"
// Lower intermediate representation to vector-unit assembly.
// Shared AST/IR declarations still need structural consolidation.
#include <iostream>
#include <vector>
#include <cstring>
#include "MLGameString.h"
struct AsmVariable;
template <class T> struct ASTNodeList
{
    int length, capacity;
    T *entries;
    T &operator[](int i)
    {
        return entries[i];
    }
    const T &operator[](int i) const
    {
        return entries[i];
    }
    int Size() const
    {
        return length;
    }
    void Resize(int expanded)
    {
        Resize(expanded, entries, length);
    }
    void Resize(int expanded, T *old, int n)
    {
        entries = reinterpret_cast<T *>(new char[expanded * sizeof(T)]);
        if (old)
            __builtin_memcpy(entries, old, n * sizeof(T));
        capacity = expanded;
        length = n;
    }
    void Add(const T &item)
    {
        if (length >= capacity)
            Resize(capacity ? 2 * capacity : 16);
        entries[length++] = item;
    }
    ASTNodeList &operator+=(const ASTNodeList &o)
    {
        for (int i = 0; i < o.length; ++i)
            Add(o.entries[i]);
        return *this;
    }
    ASTNodeList &operator=(const ASTNodeList &o)
    {
        if (o.capacity)
        {
            int n = o.length;
            T *old = o.entries;
            entries = reinterpret_cast<T *>(new char[o.capacity * sizeof(T)]);
            if (old)
                __builtin_memcpy(entries, old, n * sizeof(T));
            capacity = o.capacity;
            length = n;
        }
        return *this;
    }
    ASTNodeList() : length(0), capacity(0), entries(0)
    {
    }
    ASTNodeList(const ASTNodeList &other) __attribute__((always_inline));
};
template <class T>
inline ASTNodeList<T>::ASTNodeList(const ASTNodeList<T> &other) : length(0), capacity(0), entries(0)
{
    int cap = other.capacity;
    if (cap)
    {
        int n = other.length;
        T *old = other.entries;
        entries = reinterpret_cast<T *>(new char[cap * sizeof(T)]);
        if (old)
            __builtin_memcpy(entries, old, n * sizeof(T));
        capacity = cap;
        length = n;
    }
}
namespace IR
{
struct Type_Data
{
    virtual void zzzzMakeRTTIWork();
    int kind;
    explicit Type_Data(int k = 0) : kind(k)
    {
    }
};
struct Array_Data : Type_Data
{
    Type_Data *inner;
    unsigned count;
};
struct Int_Data : Type_Data
{
    Int_Data() : Type_Data(IR::TypeInt)
    {
    }
};
struct Float4_Data : Type_Data
{
    unsigned channel, width;
    Float4_Data(const Float4_Data &o) : Type_Data(IR::TypeFloat4)
    {
        const unsigned &c = o.channel;
        const unsigned &w = o.width;
        channel = c;
        width = w;
    }
};
struct Float_Data : Type_Data
{
    unsigned width;
    explicit Float_Data(const unsigned &w) : Type_Data(IR::TypeFloat), width(w)
    {
    }
};
struct Operator_Data
{
    virtual void zzzzMakeRTTIWork();
    int kind;
    explicit Operator_Data(int k) : kind(k)
    {
    }
};
struct Sub_Data : Operator_Data
{
    Type_Data *type;
    Sub_Data(Type_Data *t) : Operator_Data(IR::OpSubtract), type(t)
    {
    }
};
struct Expr_Data
{
    virtual void zzzzMakeRTTIWork();
    int kind;
    explicit Expr_Data(int k = 0) : kind(k)
    {
    }
};
struct UnOperator_Data
{
    virtual void zzzzMakeRTTIWork();
    int kind;
};
struct Neg_Data : UnOperator_Data
{
    Type_Data *type;
};
struct IntCast_Data : UnOperator_Data
{
    Type_Data *type;
};
struct UnOp_Data : Expr_Data
{
    UnOperator_Data *operation;
    Expr_Data *expr;
};
struct BinOp_Data : Expr_Data
{
    Operator_Data *operation;
    Expr_Data *left, *right;
    BinOp_Data(Operator_Data *o, Expr_Data *const &l, Expr_Data *const &r)
        : Expr_Data(IR::ExprBinary), operation(o), left(l), right(r)
    {
    }
};
struct Mem_Data : Expr_Data
{
    Type_Data *type;
    Expr_Data *address;
};
struct Reg_Data : Expr_Data
{
    MLGameString name;
    Type_Data *type;
    Reg_Data(const MLGameString &n, Type_Data *const &t)
        : Expr_Data(IR::ExprRegister), name(n), type(t)
    {
    }
};
struct ConstExpr_Data : Expr_Data
{
    Type_Data *type;
    Expr_Data *expr;
    ConstExpr_Data(Type_Data *const &t, Expr_Data *const &e)
        : Expr_Data(IR::ExprConstant), type(t), expr(e)
    {
    }
    ConstExpr_Data(const ConstExpr_Data &o)
        : Expr_Data(IR::ExprConstant), type(o.type), expr(o.expr)
    {
    }
};
struct ConstLit_Data : Expr_Data
{
    MLGameString value;
};
typedef ConstLit_Data Literal_Data;
struct FunCallInfo
{
    bool registerReturn;
    ASTNodeList<bool> format;
    ASTNodeList<unsigned> parameterFlags;
};
struct FunCall_Data : Expr_Data
{
    MLGameString name;
    ASTNodeList<Expr_Data *> args;
    FunCallInfo info;
};
struct Register
{
    MLGameString name;
    unsigned channels;
    Register(const MLGameString &n, unsigned c) : name(n), channels(c)
    {
    }
    Register(const MLTempString &n, unsigned c) : name(n), channels(c)
    {
    }
    Register(const char *n, unsigned c) : name(n, false), channels(c)
    {
    }
};
template <class T> struct Ref
{
    T *pointer;
    Ref(T *p = 0) : pointer(p)
    {
    }
    operator T *() const
    {
        return pointer;
    }
    T *const &Get() const
    {
        return pointer;
    }
    T *operator->() const
    {
        return pointer;
    }
    Ref &operator=(T *p)
    {
        pointer = p;
        return *this;
    }
};

struct Stmt_Data
{
    virtual void zzzzMakeRTTIWork();
    int kind;
};
struct Asm_Data : Stmt_Data
{
    MLGameString text;
    std::vector<AsmVariable> variables;
    int line;
};
struct Seq_Data : Stmt_Data
{
    Stmt_Data *first, *second;
};
struct Jump_Data : Stmt_Data
{
    MLGameString label;
    int line;
};
struct FunCallStmt_Data : Stmt_Data
{
    MLGameString name;
    ASTNodeList<Expr_Data *> args;
    FunCallInfo info;
    int line;
};
struct Assign_Data : Stmt_Data
{
    Expr_Data *left, *right;
    int line;
};
struct For_Data : Stmt_Data
{
    Stmt_Data *initial;
    Expr_Data *condition;
    Stmt_Data *step, *body;
    MLGameString exit;
    int line;
};
struct Do_Data : Stmt_Data
{
    Ref<Expr_Data> condition;
    Stmt_Data *body;
    MLGameString exit;
    int line;
};
struct If_Data : Stmt_Data
{
    Expr_Data *condition;
    Stmt_Data *body, *otherwise;
    int line;
};
} // namespace IR
#include "Instruction.h"
void GenInlineAsm(MLGameString &, std::vector<AsmVariable> &, InstructionList &);
static void AssembleAssign(IR::Stmt_Data *, InstructionList &);
IR::Register Assemble(const IR::Register &, IR::Expr_Data *, InstructionList &);
IR::Register AssembleExprReg(const IR::Register &, IR::Expr_Data *, InstructionList &, int);
static IR::Register AssembleFunCall(const IR::FunCallInfo &, const IR::Register &,
                                    const MLGameString &, ASTNodeList<IR::Expr_Data *> &,
                                    InstructionList &);

IR::Register BroadcastMove(const IR::Register &, const IR::Register &, InstructionList &);
IR::Register AssembleBinOp(const IR::Register &, IR::Expr_Data *, InstructionList &);
using namespace IR;
namespace IR
{
struct Stmt_Data;
struct Fragment_Data
{
    virtual ~Fragment_Data();
    int kind;
    MLGameString name;
};
struct AssignmentFragment_Data : Fragment_Data
{
    MLGameString value;
};
struct MacroFragment_Data : Fragment_Data
{
    ASTNodeList<MLGameString> parameters;
    Stmt_Data *body;
    MLGameString endingLabel;
};
} // namespace IR

static void Assemble(IR::Stmt_Data *, InstructionList &);
static inline __attribute__((always_inline)) const char *Suffix(unsigned channels)
{
    const char *r;
    if (channels == 15 || channels == 0)
        r = "";
    else
    {
        MLTempString suffix(".");
        suffix += MLTempString((channels & 1) ? "x" : "");
        suffix += MLTempString((channels & 2) ? "y" : "");
        suffix += MLTempString((channels & 4) ? "z" : "");
        suffix += MLTempString((channels & 8) ? "w" : "");
        r = suffix.text;
    }
    return r;
}
static inline __attribute__((always_inline)) unsigned ExprChannels(Type_Data *t)
{
    if (t->kind == IR::TypeFloat4 || t->kind == IR::TypeFloat)
        return static_cast<Float_Data *>(t)->width;
    return 15;
}
static inline __attribute__((always_inline)) unsigned Component(Type_Data *t)
{
    if (t->kind == IR::TypeFloat4)
        return static_cast<Float4_Data *>(t)->width;
    if (t->kind == IR::TypeFloat)
        return static_cast<Float_Data *>(t)->width;
    return 0;
}
static inline __attribute__((always_inline)) const char *ComponentSuffix(int mask)
{
    MLTempString s("");
    if (mask)
    {
        s += MLTempString("[");
        s += MLTempString(mask & 1 ? "x" : "");
        s += MLTempString(mask & 2 ? "y" : "");
        s += MLTempString(mask & 4 ? "z" : "");
        s += MLTempString(mask & 8 ? "w" : "");
        s += MLTempString("]");
    }
    return s.text;
}
static inline bool IsUnary(Expr_Data *e, int op)
{
    return e->kind == IR::ExprUnary && static_cast<UnOp_Data *>(e)->operation->kind == op;
}
static inline bool ConstAdd(Expr_Data *e)
{
    return e->kind == IR::ExprBinary &&
           static_cast<BinOp_Data *>(e)->operation->kind == IR::OpAdd &&
           static_cast<BinOp_Data *>(e)->right->kind == IR::ExprConstant;
}
IR::Register BroadcastMove(const IR::Register &result, const IR::Register &input,
                           InstructionList &output)
{
    if (result.channels & 7)
    {
        const char *inputName = input.name.c_str();
        const char *resultName = result.name.c_str();
        unsigned mask = result.channels & 7;
        const char *suffix = Suffix(mask);
        output.Add("add%s %s, vf00, %s", suffix, resultName, inputName);
    }
    if (result.channels & 8)
    {
        output.Add("mul.w %s, vf00, %s", result.name.c_str(), input.name.c_str());
    }
    return result;
}
IR::Register AssembleExprReg(const IR::Register &target, IR::Expr_Data *expr, InstructionList &out,
                             int channels)
{
    using namespace IR;
    if (expr->kind == IR::ExprConstant)
    {
        ConstExpr_Data *c = static_cast<ConstExpr_Data *>(expr);
        Register value = Assemble(target, expr, out);
        Type_Data *type = c->type;
        if (type->kind == IR::TypeFloat4)
            return BroadcastMove(target, value, out);
        if (type->kind == IR::TypeFloat)
            return BroadcastMove(target, value, out);
        if (type->kind == IR::TypeInt)
        {
            out.Add("iaddi %s, vi00, %s", target.name.c_str(), value.name.c_str());
            return target;
        }
        if (type->kind != IR::TypeUInt)
            goto fallback;
        out.Add("iaddiu %s, vi00, %s", target.name.c_str(), value.name.c_str());
        goto integer_return;
    integer_return:
        return target;
    }
    if (expr->kind == IR::ExprUnary &&
        static_cast<UnOp_Data *>(expr)->operation->kind == IR::UnaryFloat4Cast)
    {
        Expr_Data *arg = static_cast<UnOp_Data *>(expr)->expr;
        if (arg->kind == IR::ExprConstant)
        {
            Expr_Data *literal = static_cast<ConstExpr_Data *>(arg)->expr;
            if (__builtin_expect((literal->kind == IR::ExprLiteral), 0))
            {
                const MLGameString &name = MLGameString("0.000000e+00", false);
                if (static_cast<Literal_Data *>(literal)->value == name)
                {
                    out.Add("mul%s %s, vf00, vf00[x]", Suffix(target.channels),
                            target.name.c_str());
                    return target;
                }
            }
        }
    }
    if (expr->kind == IR::ExprUnary &&
        static_cast<UnOp_Data *>(expr)->operation->kind == IR::UnaryFloat4Cast)
    {
        Expr_Data *arg = static_cast<UnOp_Data *>(expr)->expr;
        if (arg->kind == IR::ExprConstant)
        {
            Expr_Data *literal = static_cast<ConstExpr_Data *>(arg)->expr;
            if (literal->kind == IR::ExprLiteral)
            {
                const MLGameString &name = MLGameString("0.000000e+000", false);
                if (static_cast<Literal_Data *>(literal)->value == name)
                {
                    out.Add("mul%s %s, vf00, vf00[x]", Suffix(target.channels),
                            target.name.c_str());
                    return target;
                }
            }
        }
    }
    if (expr->kind == IR::ExprUnary &&
        static_cast<UnOp_Data *>(expr)->operation->kind == IR::UnaryFloat4Cast)
        return AssembleExprReg(target, static_cast<UnOp_Data *>(expr)->expr, out, 15);

    if (expr->kind == IR::ExprRegister)
    {
        Reg_Data *reg = static_cast<Reg_Data *>(expr);
        Type_Data *type = reg->type;
        if (type->kind == IR::TypeFloat4)
        {
            if (!static_cast<Float4_Data *>(type)->width)
                goto fallback;
            const Register &v = Assemble(target, expr, out);
            return BroadcastMove(target, v, out);
        }
        else if (type->kind == IR::TypeFloat)
        {
            const unsigned mask = static_cast<Float_Data *>(type)->width;
            const MLGameString &regName = reg->name;
            if (__builtin_expect((mask != target.channels), 1))
                return BroadcastMove(target, Assemble(target, expr, out), out);
            return Register(regName, mask);
        }
    }

    if (expr->kind == IR::ExprMemory)
    {
        Mem_Data *mem = static_cast<Mem_Data *>(expr);
        Type_Data *type = mem->type;
        if (type->kind == IR::TypeFloat4)
        {
            if (!static_cast<Float4_Data *>(type)->width)
                goto fallback;
            const Register &v = Assemble(target, expr, out);
            return BroadcastMove(target, v, out);
        }
        else if (type->kind == IR::TypeFloat)
            return BroadcastMove(target, Assemble(target, expr, out), out);
    }

fallback:
    return Assemble(target, expr, out);
return_target:
    return target;
}
static inline __attribute__((always_inline)) unsigned MemoryChannels(Type_Data *t)
{
    if (t->kind == IR::TypeFloat4)
        return static_cast<Float4_Data *>(t)->channel;
    if (t->kind == IR::TypeFloat)
        return static_cast<Float_Data *>(t)->width;
    return 15;
}
static inline __attribute__((always_inline)) Register MakeTmp(unsigned c = 0)
{
    return Register(InstructionList::GenTmp("tmp"), c);
}
static inline __attribute__((always_inline)) Type_Data *Int()
{
    return new Int_Data;
}
static inline __attribute__((always_inline)) Operator_Data *Sub(Type_Data *const &t)
{
    return new Sub_Data(t);
}
static inline __attribute__((always_inline)) Expr_Data *Reg(const MLGameString &n,
                                                            Type_Data *const &t)
{
    return new Reg_Data(n, t);
}
static inline __attribute__((always_inline)) Expr_Data *
Binary(Operator_Data *o, Expr_Data *const &l, Expr_Data *const &r)
{
    return new BinOp_Data(o, l, r);
}
static inline __attribute__((always_inline)) bool MatchScalarMemory(Expr_Data *e, Float_Data *&type,
                                                                    Expr_Data *const *&address)
{
    if (e->kind != IR::ExprMemory)
        return false;
    Mem_Data *m = static_cast<Mem_Data *>(e);
    if (m->type->kind != IR::TypeFloat)
        return false;
    type = static_cast<Float_Data *>(m->type);
    address = &m->address;
    return true;
}
static inline __attribute__((always_inline)) void EmitNeg(InstructionList &o, unsigned c,
                                                          const MLGameString &d,
                                                          const MLGameString &z,
                                                          const MLGameString &v)
{
    o.Add("sub%s %s, %s, %s", Suffix(c), d.c_str(), z.c_str(), v.c_str());
}
static inline __attribute__((always_inline)) void
EmitNeg(InstructionList &o, unsigned c, const MLGameString &d, const char *z, const MLGameString &v)
{
    o.Add("sub%s %s, %s, %s", Suffix(c), d.c_str(), z, v.c_str());
}
static inline __attribute__((always_inline)) const char *NegSuffix1(unsigned c)
{
    if (c == 15 || c == 0)
        return "";
    MLTempString s(".");
    unsigned bx = (c & 1);
    s += MLTempString(bx ? "x" : "");
    unsigned by = (c & 2);
    s += MLTempString(by ? "y" : "");
    unsigned bz = (c & 4);
    s += MLTempString(bz ? "z" : "");
    unsigned bw = (c & 8);
    s += MLTempString(bw ? "w" : "");
    return s.text;
}
static inline __attribute__((always_inline)) void EmitSide1(InstructionList &o, unsigned c,
                                                            const MLGameString &d, const char *z,
                                                            const MLGameString &v)
{
    o.Add("sub%s %s, %s, %s", NegSuffix1(c), d.c_str(), z, v.c_str());
}
static inline __attribute__((always_inline)) void LateScalar(InstructionList &o, const unsigned &m,
                                                             const MLGameString &d, const char *z,
                                                             const MLGameString &v)
{
    o.Add("sub%s %s, %s, %s", Suffix(m), d.c_str(), z, v.c_str());
}
static inline __attribute__((always_inline)) bool
MatchRegFields(Expr_Data *e, const MLGameString *&n, Type_Data *const *&t)
{
    if (e->kind != IR::ExprRegister)
        return false;
    Reg_Data *r = static_cast<Reg_Data *>(e);
    n = &r->name;
    t = &r->type;
    return true;
}
static inline __attribute__((always_inline)) bool
MatchScalarReg(Expr_Data *e, const MLGameString *&n, const unsigned *&c)
{
    if (e->kind != IR::ExprRegister)
        return false;
    Reg_Data *r = static_cast<Reg_Data *>(e);
    if (r->type->kind != IR::TypeFloat)
        return false;
    n = &r->name;
    c = &static_cast<Float_Data *>(r->type)->width;
    return true;
}
static inline __attribute__((always_inline)) const char *ScalarSuffix0(unsigned input)
{
    const unsigned c = input;
    if (c == 15 || c == 0)
        return "";
    const unsigned firstBit = c & 1;
    MLTempString suffix(".");
    const char *itemx = firstBit ? "x" : "";
    suffix += MLTempString(itemx);
    const char *itemy = (c & 2) ? "y" : "";
    suffix += MLTempString(itemy);
    const char *itemz = (c & 4) ? "z" : "";
    suffix += MLTempString(itemz);
    const char *itemw = (c & 8) ? "w" : "";
    suffix += MLTempString(itemw);
    return suffix.text;
}
static IR::Register AssembleFunCall(const IR::FunCallInfo &info, const IR::Register &target,
                                    const MLGameString &function,
                                    ASTNodeList<IR::Expr_Data *> &arguments,
                                    InstructionList &instructions)
{
    ASTNodeList<IR::Register> registers;
    for (int i = 0; i < arguments.length; ++i)
    {
        if (info.format[i])
        {
            IR::Expr_Data *&argument = arguments[i];
            IR::Register assembled =
                Assemble(IR::Register(InstructionList::GenTmp("tmp"), 0), argument, instructions);
            registers.Add(assembled);
        }
        else
        {
            IR::Expr_Data *&argument = arguments[i];
            unsigned mask = info.parameterFlags[i];
            IR::Register assembled = AssembleExprReg(
                IR::Register(InstructionList::GenTmp("tmp"), mask), argument, instructions, 15);
            registers.Add(assembled);
        }
    }
    MLTempString call("%s%s", function.c_str(), " ");
    if (info.registerReturn)
    {
        call += MLTempString(target.name.c_str());
        call += MLTempString(" ");
    }
    for (int i = 0; i < registers.length; ++i)
        call += MLTempString(registers[i].name.c_str()) + MLTempString(" ");
    instructions.Add(call.text);
    return target;
}

IR::Register Assemble(const IR::Register &target, IR::Expr_Data *expr, InstructionList &out)
{
    if (expr->kind == IR::ExprBinary)
        return AssembleBinOp(target, expr, out);
    if (expr->kind == IR::ExprUnary &&
        static_cast<UnOp_Data *>(expr)->operation->kind == IR::UnaryNegate &&
        static_cast<Neg_Data *>(static_cast<UnOp_Data *>(expr)->operation)->type->kind ==
            IR::TypeFloat4)
    {
        UnOp_Data *u = static_cast<UnOp_Data *>(expr);
        Float4_Data *type = static_cast<Float4_Data *>(static_cast<Neg_Data *>(u->operation)->type);
        Register value = Assemble(target, u->expr, out);
        Register zero(InstructionList::GenTmp("zero"), 0);
        if (type->channel & 8)
        {
            out.Add("mul %s, vf00, vf00[x]", zero.name.c_str());
            out.Add("sub%s %s, %s, %s", Suffix(type->channel), target.name.c_str(),
                    zero.name.c_str(), value.name.c_str());
        }
        else
        {
            out.Add("sub%s %s, %s, %s", Suffix(type->channel), target.name.c_str(), "vf00",
                    value.name.c_str());
        }
        return target;
    }
    if (expr->kind == IR::ExprUnary &&
        static_cast<UnOp_Data *>(expr)->operation->kind == IR::UnaryNegate &&
        static_cast<Neg_Data *>(static_cast<UnOp_Data *>(expr)->operation)->type->kind ==
            IR::TypeFloat)
    {
        UnOp_Data *u = static_cast<UnOp_Data *>(expr);
        Float_Data *type = static_cast<Float_Data *>(static_cast<Neg_Data *>(u->operation)->type);
        Register value = Assemble(target, u->expr, out);
        Register zero(InstructionList::GenTmp("zero"), 0);
        if (type->width & 8)
        {
            out.Add("mul %s, vf00, vf00[x]", zero.name.c_str());
            out.Add("sub%s %s, %s, %s", Suffix(target.channels), target.name.c_str(),
                    zero.name.c_str(), value.name.c_str());
        }
        else
        {
            out.Add("sub%s %s, %s, %s", Suffix(target.channels), target.name.c_str(), "vf00",
                    value.name.c_str());
        }
        return target;
    }
    if (expr->kind == IR::ExprUnary &&
        static_cast<UnOp_Data *>(expr)->operation->kind == IR::UnaryNegate)
    {
        UnOp_Data *u = static_cast<UnOp_Data *>(expr);
        Operator_Data *op = Sub(Int());
        const MLGameString &zero = MLGameString("vi00", false);
        Expr_Data *z = Reg(zero, Int());
        Expr_Data *neg = Binary(op, z, u->expr);
        return Assemble(target, neg, out);
    }
    if (expr->kind == IR::ExprUnary &&
        static_cast<UnOp_Data *>(expr)->operation->kind == IR::UnaryLogicalNot)
    {
        out.Add("iaddiu %s, vi00, 0", target.name.c_str());
        MLGameString end = InstructionList::GenLabel("END");
        Register value = AssembleExprReg(Register(InstructionList::GenTmp("tmp"), 0),
                                         static_cast<UnOp_Data *>(expr)->expr, out, 15);
        out.Add("ibne %s, vi00, %s", value.name.c_str(), end.c_str());
        out.Add("iaddiu %s, vi00, 1", target.name.c_str());
        out.AddL(end);
        return target;
    }
    if (expr->kind == IR::ExprUnary &&
        static_cast<UnOp_Data *>(expr)->operation->kind == IR::UnaryIntCast &&
        static_cast<UnOp_Data *>(expr)->expr->kind == IR::ExprMemory &&
        static_cast<Mem_Data *>(static_cast<UnOp_Data *>(expr)->expr)->type->kind ==
            IR::TypeFloat &&
        static_cast<Mem_Data *>(static_cast<UnOp_Data *>(expr)->expr)->address->kind ==
            IR::ExprBinary &&
        static_cast<BinOp_Data *>(
            static_cast<Mem_Data *>(static_cast<UnOp_Data *>(expr)->expr)->address)
                ->operation->kind == IR::OpAdd &&
        static_cast<BinOp_Data *>(
            static_cast<Mem_Data *>(static_cast<UnOp_Data *>(expr)->expr)->address)
                ->right->kind == IR::ExprConstant)
    {
        Mem_Data *m = static_cast<Mem_Data *>(static_cast<UnOp_Data *>(expr)->expr);
        Float_Data *t = static_cast<Float_Data *>(m->type);
        BinOp_Data *a = static_cast<BinOp_Data *>(m->address);
        ConstExpr_Data *c = static_cast<ConstExpr_Data *>(a->right);
        Expr_Data *copy = new ConstExpr_Data(c->type, c->expr);
        Register offset = Assemble(Register(InstructionList::GenTmp("tmp"), 0), copy, out);
        Register base =
            AssembleExprReg(Register(InstructionList::GenTmp("tmp"), 0), a->left, out, 15);
        out.Add("ilw%s %s, %s(%s)", Suffix(t->width), target.name.c_str(), offset.name.c_str(),
                base.name.c_str());
        goto return_target;
    }
    if (expr->kind == IR::ExprUnary &&
        static_cast<UnOp_Data *>(expr)->operation->kind == IR::UnaryIntCast &&
        static_cast<UnOp_Data *>(expr)->expr->kind == IR::ExprMemory &&
        static_cast<Mem_Data *>(static_cast<UnOp_Data *>(expr)->expr)->type->kind == IR::TypeFloat)
    {
        Mem_Data *m = static_cast<Mem_Data *>(static_cast<UnOp_Data *>(expr)->expr);
        Float_Data *t = static_cast<Float_Data *>(m->type);
        Register base =
            AssembleExprReg(Register(InstructionList::GenTmp("tmp"), 0), m->address, out, 15);
        out.Add("ilw%s %s, 0(%s)", Suffix(t->width), target.name.c_str(), base.name.c_str());
        goto return_target;
    }
    if (expr->kind == IR::ExprUnary &&
        static_cast<UnOp_Data *>(expr)->operation->kind == IR::UnaryIntCast &&
        static_cast<IntCast_Data *>(static_cast<UnOp_Data *>(expr)->operation)->type->kind ==
            IR::TypeFloat)
    {
        UnOp_Data *u = static_cast<UnOp_Data *>(expr);
        Float_Data *f = static_cast<Float_Data *>(static_cast<IntCast_Data *>(u->operation)->type);
        Register value = AssembleExprReg(MakeTmp(f->width), u->expr, out, 15);
        const char *component = ComponentSuffix(value.channels);
        out.Add("mtir %s, %s%s", target.name.c_str(), value.name.c_str(), component);
        goto return_target;
    }
    if (expr->kind == IR::ExprUnary &&
        static_cast<UnOp_Data *>(expr)->operation->kind == IR::UnaryIntCast)
        return AssembleExprReg(target, static_cast<UnOp_Data *>(expr)->expr, out, 15);
    if (expr->kind == IR::ExprUnary &&
        static_cast<UnOp_Data *>(expr)->operation->kind == IR::UnaryFloat4Cast)
        return Assemble(target, static_cast<UnOp_Data *>(expr)->expr, out);
    if (expr->kind == IR::ExprUnary &&
        static_cast<UnOp_Data *>(expr)->operation->kind == IR::UnaryFloatCast)
    {
        Register value = AssembleExprReg(Register(InstructionList::GenTmp("tmp"), 0),
                                         static_cast<UnOp_Data *>(expr)->expr, out, 15);
        out.Add("mfir%s %s, %s", Suffix(target.channels), target.name.c_str(), value.name.c_str());
        return target;
    }
    if (expr->kind == IR::ExprConstant &&
        static_cast<ConstExpr_Data *>(expr)->type->kind == IR::TypeFloat4 &&
        static_cast<ConstExpr_Data *>(expr)->expr->kind == IR::ExprLiteral)
    {
        ConstExpr_Data *c = static_cast<ConstExpr_Data *>(expr);
        out.Add("loi %s", static_cast<ConstLit_Data *>(c->expr)->value.c_str());
        return Register("i", 0);
    }
    if (expr->kind == IR::ExprConstant &&
        static_cast<ConstExpr_Data *>(expr)->type->kind == IR::TypeFloat &&
        static_cast<ConstExpr_Data *>(expr)->expr->kind == IR::ExprLiteral)
    {
        ConstExpr_Data *c = static_cast<ConstExpr_Data *>(expr);
        out.Add("loi %s", static_cast<ConstLit_Data *>(c->expr)->value.c_str());
        return Register("i", 0);
    }
    if (expr->kind == IR::ExprConstant &&
        static_cast<ConstExpr_Data *>(expr)->expr->kind == IR::ExprLiteral)
        return Register(
            static_cast<ConstLit_Data *>(static_cast<ConstExpr_Data *>(expr)->expr)->value, 0);
    if (expr->kind == IR::ExprConstant &&
        static_cast<ConstExpr_Data *>(expr)->expr->kind == IR::ExprBinary)
    {
        ConstExpr_Data *c = static_cast<ConstExpr_Data *>(expr);
        BinOp_Data *b = static_cast<BinOp_Data *>(c->expr);
        Register left = Assemble(Register(InstructionList::GenTmp("tmp"), 0), b->left, out);
        Register right = Assemble(Register(InstructionList::GenTmp("tmp"), 0), b->right, out);
        const char *op = "";
        if (b->operation->kind == IR::OpEqual)
            op = "_const_bool_rel EQ, ";
        else if (b->operation->kind == IR::OpNotEqual)
            op = "_const_bool_rel NE, ";
        else if (b->operation->kind == IR::OpGreater)
            op = "_const_bool_rel GT, ";
        else if (b->operation->kind == IR::OpLess)
            op = "_const_bool_rel LT, ";
        else if (b->operation->kind == IR::OpGreaterEqual)
            op = "_const_bool_rel GE, ";
        else if (b->operation->kind == IR::OpLessEqual)
            op = "_const_bool_rel LE, ";
        else if (b->operation->kind == IR::OpLogicalAnd)
            op = "_const_bool_and";
        else if (b->operation->kind == IR::OpLogicalOr)
            op = "_const_bool_or";
        out.Add("%s %s, %s, %s", op, target.name.c_str(), left.name.c_str(), right.name.c_str());
        goto return_target;
    }
    if (expr->kind == IR::ExprRegister &&
        static_cast<Reg_Data *>(expr)->type->kind == IR::TypeFloat)
    {
        Reg_Data *r = static_cast<Reg_Data *>(expr);
        const MLGameString &regName = r->name;
        const char *component = ComponentSuffix(static_cast<Float_Data *>(r->type)->width);
        return Register(MLTempString("%s%s", regName.c_str(), component), 0);
    }
    if (expr->kind == IR::ExprRegister)
    {
        Reg_Data *r = static_cast<Reg_Data *>(expr);
        const MLGameString &regName = r->name;
        return Register(regName, 0);
    }
    if (expr->kind == IR::ExprMemory && ConstAdd(static_cast<Mem_Data *>(expr)->address))
    {
        Mem_Data *m = static_cast<Mem_Data *>(expr);
        Type_Data *const &type = m->type;
        BinOp_Data *a = static_cast<BinOp_Data *>(m->address);
        Expr_Data *const &lhs = a->left;
        ConstExpr_Data *rhs = static_cast<ConstExpr_Data *>(a->right);
        Type_Data *const &ct = rhs->type;
        Expr_Data *const &ce = rhs->expr;
        Register base = AssembleExprReg(Register(InstructionList::GenTmp("tmp"), 0), lhs, out,
                                        MemoryChannels(type));
        Expr_Data *copy = new ConstExpr_Data(ct, ce);
        Register offset = Assemble(Register(InstructionList::GenTmp("tmp"), 0), copy, out);
        out.Add("lq%s %s, %s(%s)", Suffix(MemoryChannels(type)), target.name.c_str(),
                offset.name.c_str(), base.name.c_str());
        const char *component = ComponentSuffix(Component(type));
        return Register(MLTempString("%s%s", target.name.c_str(), component), 0);
    }
    if (expr->kind == IR::ExprMemory)
    {
        Mem_Data *m = static_cast<Mem_Data *>(expr);
        Type_Data *const &type = m->type;
        Expr_Data *const &address = m->address;
        Register base = AssembleExprReg(Register(InstructionList::GenTmp("tmp"), 0), address, out,
                                        MemoryChannels(type));
        out.Add("lq%s %s, 0(%s)", Suffix(MemoryChannels(type)), target.name.c_str(),
                base.name.c_str());
        const char *component = ComponentSuffix(Component(type));
        return Register(MLTempString("%s%s", target.name.c_str(), component), 0);
    }
    if (expr->kind == IR::ExprCall)
    {
        FunCall_Data *f = static_cast<FunCall_Data *>(expr);
        const MLGameString &n = f->name;
        ASTNodeList<Expr_Data *> &args = f->args;
        const FunCallInfo &info = f->info;
        return AssembleFunCall(info, target, n, args, out);
    }
return_target:
    return target;
}

namespace IR
{
struct Fragment_Data;
struct Module_Data
{
#ifdef REVCL_VUC_NATIVE_ABI
    void *tag;
#else
    int tag;
#endif
    int error;
    ASTNodeList<Fragment_Data *> fragments;
};
} // namespace IR
static void Assemble(IR::Fragment_Data *frag, InstructionList &instructions);

static void Assemble(IR::Fragment_Data *fragment, InstructionList &instructions)
{
    if (fragment->kind == IR::FragmentFunction)
    {
        {
            IR::MacroFragment_Data *macro = static_cast<IR::MacroFragment_Data *>(fragment);
            const ASTNodeList<MLGameString> &parameters = macro->parameters;
            IR::Stmt_Data *const &statement = macro->body;
            const MLGameString &endingLabel = macro->endingLabel;
            const MLGameString &macroName = macro->name;
            if (!statement)
                return;
            MLTempString space(" ");
            MLTempString prefix(".macro ");
            MLTempString line = MLTempString("%s%s", prefix.text, macroName.c_str()) + space;
            for (int i = 0; i < parameters.length; ++i)
            {
                MLTempString parameter("%s%s", parameters.entries[i].c_str(), " ");
                line += parameter;
            }
            instructions.Add(line.text);
            Assemble(statement, instructions);
            instructions.AddL(endingLabel);
            instructions.Add(".endm");
            return;
        }
    }
    if (fragment->kind == IR::FragmentConstant)
    {
        {
            IR::AssignmentFragment_Data *assignment =
                static_cast<IR::AssignmentFragment_Data *>(fragment);
            const MLGameString &name = assignment->name;
            const MLGameString &value = assignment->value;
            instructions.Add("%s .assign %s", name.c_str(), value.c_str());
            return;
        }
    }
    if (fragment->kind == IR::FragmentImport)
    {

        instructions.Add(".include \"%s.i\"", fragment->name.c_str());
        return;
    }
}

static inline unsigned Channels(Type_Data *type)
{
    if (type->kind == IR::TypeFloat4)
        return static_cast<Float4_Data *>(type)->channel;
    if (type->kind == IR::TypeFloat)
        return static_cast<Float_Data *>(type)->width;
    return 15;
}
static inline const char *AssignSuffix(unsigned mask)
{
    if (mask == 15 || mask == 0)
        return "";
    MLTempString channels(".");
    channels += MLTempString(mask & 1 ? "x" : "");
    channels += MLTempString(mask & 2 ? "y" : "");
    channels += MLTempString(mask & 4 ? "z" : "");
    channels += MLTempString(mask & 8 ? "w" : "");
    return channels.text;
}
static inline bool ConstantAdd(Expr_Data *e)
{
    return e->kind == IR::ExprBinary &&
           static_cast<BinOp_Data *>(e)->operation->kind == IR::OpAdd &&
           static_cast<BinOp_Data *>(e)->right->kind == IR::ExprConstant;
}
static inline bool IsFloatCast(Expr_Data *e)
{
    return e->kind == IR::ExprUnary &&
           static_cast<UnOp_Data *>(e)->operation->kind == IR::UnaryFloatCast;
}
static inline __attribute__((always_inline)) Register
ScalarValue(const MLGameString &n, Expr_Data *const &e, InstructionList &out)
{
    const Register &target = Register(n, 0);
    Register result = Assemble(target, e, out);
    return result;
}
static inline __attribute__((always_inline)) void AssembleRegisterTarget(const MLGameString &n,
                                                                         Type_Data *const &type,
                                                                         Expr_Data *const &e,
                                                                         InstructionList &out)
{
    const Register &target = Register(n, Channels(type));
    AssembleExprReg(target, e, out, 15);
}
static inline __attribute__((always_inline)) Expr_Data *CopyReg(const MLGameString &n, Type_Data *t)
{
    return new Reg_Data(n, t);
}
static inline __attribute__((always_inline)) Expr_Data *CopyVectorReg(const MLGameString &n,
                                                                      const Float4_Data &t)
{
    const Float4_Data &type = t;
    Float4_Data *t2 = new Float4_Data(type);
    return CopyReg(n, t2);
}
static inline __attribute__((always_inline)) unsigned TypeChannels(Type_Data &o)
{
    if (o.kind == IR::TypeFloat4)
        return static_cast<Float4_Data *>(&o)->channel;
    if (o.kind == IR::TypeFloat)
        return static_cast<Float_Data *>(&o)->width;
    return 15;
}
static inline __attribute__((always_inline)) bool MatchInteger(Mem_Data *l, Assign_Data *s,
                                                               Type_Data *const *&t,
                                                               Expr_Data *const *&b,
                                                               Expr_Data *const *&o)
{
    Expr_Data *r = s->right;
    if (r->kind != IR::ExprUnary)
        return false;
    UnOp_Data *u = static_cast<UnOp_Data *>(r);
    if (u->operation->kind != IR::UnaryFloatCast)
        return false;
    t = &l->type;
    b = &l->address;
    o = &u->expr;
    return true;
}
static void AssembleAssign(IR::Stmt_Data *stmt, InstructionList &out)
{
    if (stmt->kind == IR::StmtAssign &&
        static_cast<Assign_Data *>(stmt)->left->kind == IR::ExprRegister)
    {
        Assign_Data *s = static_cast<Assign_Data *>(stmt);
        Reg_Data *l = static_cast<Reg_Data *>(s->left);
        Type_Data *type = l->type;
        if (type->kind == IR::TypeArray && s->right->kind == IR::ExprRegister &&
            static_cast<Reg_Data *>(s->right)->type->kind == IR::TypeArray)
        {
            Reg_Data *r = static_cast<Reg_Data *>(s->right);
            const MLGameString &destName = l->name;
            const MLGameString &sourceName = r->name;
            const char *source = sourceName.c_str();
            const char *dest = destName.c_str();
            out.Add("_GenericArrayCopy %s, %s, %d", dest, source,
                    static_cast<Array_Data *>(type)->count);
            return;
        }
    }
    if (stmt->kind == IR::StmtAssign &&
        static_cast<Assign_Data *>(stmt)->left->kind == IR::ExprRegister)
    {
        Assign_Data *s = static_cast<Assign_Data *>(stmt);
        Reg_Data *l = static_cast<Reg_Data *>(s->left);
        Type_Data *type = l->type;
        if (type->kind == IR::TypeArray && ConstantAdd(s->right))
        {
            const MLGameString &destName = l->name;
            BinOp_Data *r = static_cast<BinOp_Data *>(s->right);
            ConstExpr_Data *constant = static_cast<ConstExpr_Data *>(r->right);
            Expr_Data *offset = new ConstExpr_Data(*constant);
            Register offs = Assemble(Register(InstructionList::GenTmp("tmp"), 0), offset, out);
            Register base =
                AssembleExprReg(Register(InstructionList::GenTmp("tmp"), 0), r->left, out, 15);
            const char *offsetText = offs.name.c_str();
            const char *baseText = base.name.c_str();
            const char *dest = destName.c_str();
            out.Add("_GenericArrayLoad %s, %s, %s, %d", dest, baseText, offsetText,
                    static_cast<Array_Data *>(type)->count);
            return;
        }
    }
    if (stmt->kind == IR::StmtAssign &&
        static_cast<Assign_Data *>(stmt)->left->kind == IR::ExprRegister)
    {
        Assign_Data *s = static_cast<Assign_Data *>(stmt);
        Reg_Data *l = static_cast<Reg_Data *>(s->left);
        Type_Data *type = l->type;
        if (type->kind == IR::TypeArray)
        {
            const MLGameString &destName = l->name;
            Register base =
                AssembleExprReg(Register(InstructionList::GenTmp("tmp"), 0), s->right, out, 15);
            const char *baseText = base.name.c_str();
            const char *dest = destName.c_str();
            out.Add("_GenericArrayLoad %s, %s, 0, %d", dest, baseText,
                    static_cast<Array_Data *>(type)->count);
            return;
        }
    }
    if (stmt->kind == IR::StmtAssign &&
        static_cast<Assign_Data *>(stmt)->left->kind == IR::ExprMemory)
    {
        Assign_Data *s = static_cast<Assign_Data *>(stmt);
        Mem_Data *l = static_cast<Mem_Data *>(s->left);
        if (ConstantAdd(l->address) && IsFloatCast(s->right))
        {
            BinOp_Data *a = static_cast<BinOp_Data *>(l->address);
            Type_Data *const &type = l->type;
            Expr_Data *const &baseExpr = a->left;
            Expr_Data *const &operand = static_cast<UnOp_Data *>(s->right)->expr;
            ConstExpr_Data *c = static_cast<ConstExpr_Data *>(a->right);
            Expr_Data *offset = new ConstExpr_Data(*c);
            const Register &offs =
                Assemble(Register(InstructionList::GenTmp("tmp"), 0), offset, out);

            const Register &value = AssembleExprReg(Register(InstructionList::GenTmp("tmp"), 0),
                                                    operand, out, Channels(l->type));
            Register base =
                AssembleExprReg(Register(InstructionList::GenTmp("tmp"), 0), baseExpr, out, 15);
            const char *baseText = base.name.c_str();
            const char *offsetText = offs.name.c_str();
            const char *valueText = value.name.c_str();
            out.Add("isw%s %s, %s(%s)", AssignSuffix(Channels(type)), valueText, offsetText,
                    baseText);
            return;
        }
    }
    if (stmt->kind == IR::StmtAssign &&
        static_cast<Assign_Data *>(stmt)->left->kind == IR::ExprMemory)
    {
        Assign_Data *s = static_cast<Assign_Data *>(stmt);
        Mem_Data *l = static_cast<Mem_Data *>(s->left);
        Type_Data *const *bt;
        Expr_Data *const *bb;
        Expr_Data *const *bo;
        if (MatchInteger(l, s, bt, bb, bo))
        {
            Type_Data *const &type = *bt;
            Expr_Data *const &baseExpr = *bb;
            Expr_Data *const &operand = *bo;
            const Register &value = AssembleExprReg(Register(InstructionList::GenTmp("tmp"), 0),
                                                    operand, out, Channels(l->type));
            Register base =
                AssembleExprReg(Register(InstructionList::GenTmp("tmp"), 0), baseExpr, out, 15);
            const char *baseText = base.name.c_str();
            const char *valueText = value.name.c_str();
            out.Add("isw%s %s, 0(%s)", AssignSuffix(Channels(type)), valueText, baseText);
            return;
        }
    }
    if (stmt->kind == IR::StmtAssign &&
        static_cast<Assign_Data *>(stmt)->left->kind == IR::ExprMemory)
    {
        Assign_Data *s = static_cast<Assign_Data *>(stmt);
        Mem_Data *l = static_cast<Mem_Data *>(s->left);

        if (ConstantAdd(l->address))
        {
            BinOp_Data *a = static_cast<BinOp_Data *>(l->address);
            ConstExpr_Data *constant = static_cast<ConstExpr_Data *>(a->right);
            Type_Data *const &type = l->type;
            Expr_Data *const &baseExpr = a->left;
            Expr_Data *const &right = s->right;
            Expr_Data *offset = new ConstExpr_Data(*constant);
            const Register &offs =
                Assemble(Register(InstructionList::GenTmp("tmp"), 0), offset, out);
            unsigned mask = Channels(l->type);
            unsigned channel = Channels(type);
            const Register &value = AssembleExprReg(
                Register(InstructionList::GenTmp("tmp"), channel), right, out, mask);
            Register base =
                AssembleExprReg(Register(InstructionList::GenTmp("tmp"), 0), baseExpr, out, 15);
            out.Add("sq%s %s, %s(%s)", AssignSuffix(Channels(type)), value.name.c_str(),
                    offs.name.c_str(), base.name.c_str());
            return;
        }
    }
    if (stmt->kind == IR::StmtAssign)
    {
        Assign_Data *s = static_cast<Assign_Data *>(stmt);
        if (s->left->kind == IR::ExprMemory)
        {
            Mem_Data *l = static_cast<Mem_Data *>(s->left);
            Type_Data *const &type = l->type;
            Expr_Data *const &baseExpr = l->address;
            Expr_Data *const &right = s->right;
            const unsigned mask = TypeChannels(*l->type);
            const unsigned channel = TypeChannels(*type);
            const Register &value = AssembleExprReg(
                Register(InstructionList::GenTmp("tmp"), channel), right, out, mask);
            Register base =
                AssembleExprReg(Register(InstructionList::GenTmp("tmp"), 0), baseExpr, out, 15);
            const char *baseText = base.name.c_str();
            const char *valueText = value.name.c_str();
            out.Add("sq%s %s, 0(%s)", AssignSuffix(Channels(type)), valueText, baseText);
            return;
        }
        if (s->left->kind == IR::ExprRegister &&
            static_cast<Reg_Data *>(s->left)->type->kind == IR::TypeFloat4 &&
            s->right->kind == IR::ExprRegister &&
            static_cast<Reg_Data *>(s->right)->type->kind == IR::TypeFloat4)
        {
            Reg_Data *l = static_cast<Reg_Data *>(s->left), *r = static_cast<Reg_Data *>(s->right);
            Float4_Data *lt = static_cast<Float4_Data *>(l->type);
            Type_Data *const &rightType = r->type;
            const MLGameString &ln = l->name;
            const MLGameString &rn = r->name;
            if (static_cast<Float4_Data *>(rightType)->width)
            {
                AssembleExprReg(Register(ln, 0),
                                CopyVectorReg(rn, *static_cast<Float4_Data *>(rightType)), out,
                                lt->channel);
            }
            else
                out.Add("move%s %s, %s", AssignSuffix(lt->channel), ln.c_str(), rn.c_str());
            return;
        }
    }
    if (stmt->kind == IR::StmtAssign &&
        static_cast<Assign_Data *>(stmt)->left->kind == IR::ExprRegister)
    {
        Assign_Data *s = static_cast<Assign_Data *>(stmt);
        Reg_Data *l = static_cast<Reg_Data *>(s->left);
        Float_Data *leftType = static_cast<Float_Data *>(l->type);
        if (leftType->kind == IR::TypeFloat && s->right->kind == IR::ExprRegister &&
            static_cast<Reg_Data *>(s->right)->type->kind == IR::TypeFloat)
        {
            Reg_Data *r = static_cast<Reg_Data *>(s->right);
            Float_Data *rt = static_cast<Float_Data *>(r->type);
            const MLGameString &ln = l->name;
            const MLGameString &rn = r->name;
            Float_Data *lt = new Float_Data(leftType->width);
            const Register &dst = Register(ln, lt->width);
            Float_Data *copyType = new Float_Data(rt->width);
            const Register &value = Assemble(Register(rn, 0), CopyReg(rn, copyType), out);
            BroadcastMove(dst, value, out);
            return;
        }
    }
    if (stmt->kind == IR::StmtAssign &&
        static_cast<Assign_Data *>(stmt)->left->kind == IR::ExprRegister)
    {
        Assign_Data *s = static_cast<Assign_Data *>(stmt);
        Reg_Data *l = static_cast<Reg_Data *>(s->left);
        if (s->right->kind == IR::ExprRegister)
        {
            const MLGameString &ln = l->name, &rn = static_cast<Reg_Data *>(s->right)->name;
            const char *source = rn.c_str();
            const char *dest = ln.c_str();
            out.Add("iadd %s, vi00, %s", dest, source);
            return;
        }
    }
    if (stmt->kind == IR::StmtAssign)
    {
        Assign_Data *s = static_cast<Assign_Data *>(stmt);
        if (s->left->kind == IR::ExprRegister)
        {
            Reg_Data *l = static_cast<Reg_Data *>(s->left);
            const MLGameString &ln = l->name;
            Expr_Data *const &right = s->right;
            AssembleRegisterTarget(ln, l->type, right, out);
        }
        else if (s->left->kind == IR::ExprConstant &&
                 static_cast<ConstExpr_Data *>(s->left)->expr->kind == IR::ExprLiteral)
        {
            Literal_Data *l =
                static_cast<Literal_Data *>(static_cast<ConstExpr_Data *>(s->left)->expr);
            const MLGameString &literal = l->value;
            const char *valueText =
                Assemble(Register(InstructionList::GenTmp("tmp"), 0), s->right, out).name.c_str();
            out.Add("%s .equ %s", literal.c_str(), valueText);
        }
    }
}

static inline __attribute__((always_inline)) IR::ConstExpr_Data *CloneConstant(IR::Expr_Data *expr)
{
    using namespace IR;
    return new ConstExpr_Data(*static_cast<ConstExpr_Data *>(expr));
}
static inline __attribute__((always_inline)) IR::Register
AssembleDoCondition(IR::Expr_Data *const &expr, InstructionList &out)
{
    using namespace IR;
    const Register &target = Register(InstructionList::GenTmp("tmp"), 0);
    Register result = Assemble(target, expr, out);
    return result;
}
static void Assemble(IR::Stmt_Data *stmt, InstructionList &out)
{
    using namespace IR;
    if (stmt->kind == IR::StmtIf)
    {
        If_Data *s = static_cast<If_Data *>(stmt);
        Expr_Data *conditionExpr = s->condition;
        if (__builtin_expect(conditionExpr->kind == IR::ExprConstant, 0))
        {
            out.AddLineComment(s->line);
            {
                Register target(InstructionList::GenTmp("tmp"), 0);
                Register condition = Assemble(target, CloneConstant(conditionExpr), out);
                out.Add(".aif %s NE 0", condition.name.c_str());
            }
            Assemble(s->body, out);
            if (s->otherwise)
            {
                out.Add(".aelse");
                Assemble(s->otherwise, out);
            }
            out.Add(".aendi");
            return;
        }
        out.AddLineComment(s->line);
        MLGameString otherwise = InstructionList::GenLabel("ELSE_BRANCH");
        MLGameString finish = InstructionList::GenLabel("END_IF");
        {
            const Register &condition =
                AssembleExprReg(Register(InstructionList::GenTmp("tmp"), 0), s->condition, out, 15);
            out.AddB("ibeq %s, vi00, %s", condition.name.c_str(), otherwise.c_str());
        }
        Assemble(s->body, out);
        if (s->otherwise)
            out.AddB("b %s", finish.c_str());
        out.AddL(otherwise);
        if (s->otherwise)
        {
            Assemble(s->otherwise, out);
            out.AddL(finish);
        }
    }
    else if (stmt->kind == IR::StmtDo)
    {
        Do_Data *s = static_cast<Do_Data *>(stmt);
        const MLGameString &exit = s->exit;
        out.AddLineComment(s->line);
        MLGameString start = InstructionList::GenLabel("DO_START");
        out.AddL(start);
        Assemble(s->body, out);
        out.AddLineComment(s->line);
        const Register &condition = AssembleDoCondition(s->condition.Get(), out);
        out.AddB("ibne %s, vi00, %s", condition.name.c_str(), start.c_str());
        out.AddL(exit);
    }
    else if (stmt->kind == IR::StmtFor)
    {
        For_Data *s = static_cast<For_Data *>(stmt);
        const MLGameString &exit = s->exit;
        out.AddLineComment(s->line);
        Stmt_Data *initialStmt = s->initial;
        if (__builtin_expect(initialStmt != 0, 0))
            Assemble(initialStmt, out);
        MLGameString start = InstructionList::GenLabel("FOR_START");
        out.AddL(start);
        if (__builtin_expect(s->condition != 0, 0))
        {
            {
                const Register &condition =
                    Assemble(Register(InstructionList::GenTmp("tmp"), 0), s->condition, out);
                const MLGameString &conditionName = condition.name;
                out.AddB("ibeq %s, vi00, %s", conditionName.c_str(), exit.c_str());
            }
        }
        Assemble(s->body, out);
        if (__builtin_expect(s->step != 0, 0))
            Assemble(s->step, out);
        out.AddB("b %s", start.c_str());
        out.AddL(exit);
    }
    else if (stmt->kind == IR::StmtAssign)
    {
        Assign_Data *s = static_cast<Assign_Data *>(stmt);
        out.AddLineComment(s->line);
        AssembleAssign(stmt, out);
    }
    else if (stmt->kind == IR::StmtCall)
    {
        FunCallStmt_Data *s = static_cast<FunCallStmt_Data *>(stmt);
        const MLGameString &name = s->name;
        ASTNodeList<Expr_Data *> &args = s->args;
        const FunCallInfo &info = s->info;
        out.AddLineComment(s->line);
        AssembleFunCall(info, Register(InstructionList::GenTmp("dud_ret_val"), 0), name, args, out);
    }
    else if (stmt->kind == IR::StmtJump)
    {
        Jump_Data *s = static_cast<Jump_Data *>(stmt);
        const MLGameString &label = s->label;
        out.AddLineComment(s->line);
        out.Add("b %s", label.c_str());
    }
    else if (stmt->kind == IR::StmtSequence)
    {
        Seq_Data *s = static_cast<Seq_Data *>(stmt);
        Assemble(s->first, out);
        Assemble(s->second, out);
    }
    else if (stmt->kind == IR::StmtInlineAsm)
    {
        Asm_Data *s = static_cast<Asm_Data *>(stmt);
        MLGameString &text = s->text;
        std::vector<AsmVariable> &variables = s->variables;
        out.AddLineComment(s->line);
        GenInlineAsm(text, variables, out);
    }
}

void AssembleModule(IR::Module_Data *module, InstructionList &instructions)
{
    if (module->error)
        return;
    ASTNodeList<IR::Fragment_Data *> &fragments = module->fragments;
    for (int i = 0; i < fragments.length; ++i)
    {
        IR::Fragment_Data **entries = fragments.entries;
        Assemble(entries[i], instructions);
    }
}
