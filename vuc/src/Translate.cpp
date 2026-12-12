#include "TypeFlags.h"
#include "IRKinds.h"
#include <iostream>
// Translate AST fragments, parameters, statements and expressions into IR.
#include <cstdlib>
extern "C" double __strtod_internal(const char *, char **, int);
#include "MLGameString.h"
#include <vector>
#include <cstring>
struct Type
{
    unsigned flags, component, width;
    bool isParameter, isConstant, unsizedArray, isUnsigned;
};
struct ASTNode
{
    virtual void apa();
    int line;
};
struct ASTExpr : ASTNode
{
    int kind;
    Type type;
};
struct SymbolTableEntry
{
    Type type, returnType;
    Type GetType() const
    {
        return type;
    }
    MLGameString name;
    std::vector<Type> params;
    MLGameString registerName;
};
struct ASTLValExpr : ASTExpr
{
    int lvalKind;
};
struct ASTNamedLVal : ASTLValExpr
{
    SymbolTableEntry *entry;
};
struct ASTIndexedLVal : ASTLValExpr
{
#ifdef REVCL_VUC_NATIVE_ABI
    SymbolTableEntry *field;
#else
    unsigned field;
#endif
    ASTLValExpr *base;
    ASTExpr *index;
};
struct ASTMemberLVal : ASTLValExpr
{
#ifdef REVCL_VUC_NATIVE_ABI
    SymbolTableEntry *field;
#else
    unsigned field;
#endif
    ASTLValExpr *base;
};
struct MatchStack
{
    int length, capacity;
    ASTNode **entries;
    void Resize(int expanded)
    {
        int previous = length;
        ASTNode **old = entries;
        entries = new ASTNode *[expanded];
        if (old)
            __builtin_memcpy(entries, old, previous * sizeof(ASTNode *));
        capacity = expanded;
        length = previous;
    }
    void Add(ASTNode *const &node)
    {
        if (length >= capacity)
            Resize(capacity ? 2 * capacity : 16);
        entries[length++] = node;
    }
    void Pop()
    {
        if (length > 0)
            --length;
    }
};
extern MatchStack matchStack;
struct ScopedNode
{
    explicit ScopedNode(ASTNode *node)
    {
        matchStack.Add(node);
    }
    ~ScopedNode()
    {
        matchStack.Pop();
    }
};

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
    ASTNodeList &operator=(const ASTNodeList &other)
    {
        if (other.capacity)
            Resize(other.capacity, other.entries, other.length);
        return *this;
    }
    ASTNodeList() : length(0), capacity(0), entries(0)
    {
    }
    ASTNodeList(const ASTNodeList &other)
    {
        capacity = 0;
        entries = 0;
        length = 0;
        if (other.capacity)
            Resize(other.capacity, other.entries, other.length);
    }
};
struct AsmVariable
{
    unsigned offset;
    SymbolTableEntry *symbol;
    AsmVariable() : offset(0), symbol(0)
    {
    }
};
struct ASTDecl : ASTNode
{
    int kind;
};
struct ASTStmt;
struct ASTVarDecl : ASTDecl
{
    MLGameString name;
    Type type;
    ASTStmt *initializer;
    SymbolTableEntry *entry;
};
struct ASTArrayVarDecl : ASTVarDecl
{
};

struct ASTStmt : ASTNode
{
    int kind;
};
struct ASTIfStmt : ASTStmt
{
    ASTExpr *condition;
    ASTStmt *body, *otherwise;
};
struct ASTDoStmt : ASTStmt
{
    ASTExpr *condition;
    ASTStmt *body;
    SymbolTableEntry *loop;
};
struct ASTForStmt : ASTStmt
{
    ASTDecl *initial;
    ASTExpr *condition;
    ASTStmt *step, *body;
    SymbolTableEntry *loop;
};
struct ASTAssignStmt : ASTStmt
{
    ASTLValExpr *left;
    ASTExpr *right;
    Type type;
};
struct ASTBlockStmt : ASTStmt
{
    ASTNodeList<ASTStmt *> statements;
};
struct ASTBinExpr : ASTExpr
{
    enum Operator
    {
        Add,
        Sub,
        Mul,
        Div,
        Eq,
        NEq,
        Gt,
        Lt,
        Gte,
        Lte,
        And,
        Or,
        BitwiseAnd,
        BitwiseOr
    };
    ASTExpr *left, *right;
    Operator operatorKind;
    Type operandType;
};
struct ASTUnExpr : ASTExpr
{
    ASTExpr *operand;
    int operatorKind;
    Type operandType;
};
struct ASTLiteral : ASTExpr
{
    MLGameString value;
};

struct ASTFunCall
{
#ifdef REVCL_VUC_NATIVE_ABI
    void *vtable;
    int line;
#else
    unsigned header[2];
#endif
    ASTNamedLVal *callee;
    ASTNodeList<ASTExpr *> args;
};
struct ASTCallExpr : ASTExpr
{
    ASTFunCall *call;
    SymbolTableEntry *entry;
};

struct ASTCallStmt : ASTStmt
{
    ASTFunCall *call;
};
struct ASTDeclStmt : ASTStmt
{
    ASTDecl *decl;
};
struct ASTReturnStmt : ASTStmt
{
    ASTStmt *value;
    SymbolTableEntry *function;
};
struct ASTBreakStmt : ASTStmt
{
    SymbolTableEntry *loop;
};
struct ASTAsmStmt : ASTStmt
{
    MLGameString text;
    std::vector<AsmVariable> variables;
};
namespace IR
{
struct Type_Data
{
    virtual void zzzzMakeRTTIWork()
    {
    }
    unsigned kind;
    explicit Type_Data(unsigned k) : kind(k)
    {
    }
};
struct UInt_Data : Type_Data
{
    UInt_Data() : Type_Data(IR::TypeUInt)
    {
    }
};
struct Int_Data : Type_Data
{
    Int_Data() : Type_Data(IR::TypeInt)
    {
    }
};
struct Float_Data : Type_Data
{
    unsigned width;
    explicit Float_Data(unsigned n) : Type_Data(IR::TypeFloat), width(n)
    {
    }
};
struct Float4_Data : Type_Data
{
    unsigned channel, width;
    Float4_Data(unsigned c, unsigned w) : Type_Data(IR::TypeFloat4), channel(c), width(w)
    {
    }
};
struct Array_Data : Type_Data
{
    Type_Data *inner;
    unsigned count;
    Array_Data(Type_Data *i, const unsigned &n) : Type_Data(IR::TypeArray), inner(i), count(n)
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
struct Or_Data : Operator_Data
{
    Or_Data() : Operator_Data(IR::OpLogicalOr)
    {
    }
};
struct And_Data : Operator_Data
{
    And_Data() : Operator_Data(IR::OpLogicalAnd)
    {
    }
};
struct Lte_Data : Operator_Data
{
    Type_Data *type;
    explicit Lte_Data(Type_Data *t) : Operator_Data(IR::OpLessEqual), type(t)
    {
    }
};
struct Gte_Data : Operator_Data
{
    Type_Data *type;
    explicit Gte_Data(Type_Data *t) : Operator_Data(IR::OpGreaterEqual), type(t)
    {
    }
};
struct Lt_Data : Operator_Data
{
    Type_Data *type;
    explicit Lt_Data(Type_Data *t) : Operator_Data(IR::OpLess), type(t)
    {
    }
};
struct Gt_Data : Operator_Data
{
    Type_Data *type;
    explicit Gt_Data(Type_Data *t) : Operator_Data(IR::OpGreater), type(t)
    {
    }
};
struct NEq_Data : Operator_Data
{
    Type_Data *type;
    explicit NEq_Data(Type_Data *t) : Operator_Data(IR::OpNotEqual), type(t)
    {
    }
};
struct Eq_Data : Operator_Data
{
    Type_Data *type;
    explicit Eq_Data(Type_Data *t) : Operator_Data(IR::OpEqual), type(t)
    {
    }
};
struct BitwiseOr_Data : Operator_Data
{
    BitwiseOr_Data() : Operator_Data(IR::OpBitwiseOr)
    {
    }
};
struct BitwiseAnd_Data : Operator_Data
{
    BitwiseAnd_Data() : Operator_Data(IR::OpBitwiseAnd)
    {
    }
};
struct Div_Data : Operator_Data
{
    Type_Data *type;
    explicit Div_Data(Type_Data *t) : Operator_Data(IR::OpDivide), type(t)
    {
    }
};
struct Mul_Data : Operator_Data
{
    Type_Data *type;
    explicit Mul_Data(Type_Data *t) : Operator_Data(IR::OpMultiply), type(t)
    {
    }
};
struct Sub_Data : Operator_Data
{
    Type_Data *type;
    explicit Sub_Data(Type_Data *t) : Operator_Data(IR::OpSubtract), type(t)
    {
    }
};
struct Add_Data : Operator_Data
{
    Type_Data *type;
    explicit Add_Data(Type_Data *t) : Operator_Data(IR::OpAdd), type(t)
    {
    }
};
struct Expr_Data
{
    virtual void zzzzMakeRTTIWork();
    int kind;
    explicit Expr_Data(int k) : kind(k)
    {
    }
};
struct BinOp_Data : Expr_Data
{
    Operator_Data *operation;
    Expr_Data *left, *right;
    BinOp_Data(Operator_Data *o, Expr_Data *const &a, Expr_Data *const &b)
        : Expr_Data(IR::ExprBinary), operation(o), left(a), right(b)
    {
    }
};
struct UnOperator_Data
{
    virtual void zzzzMakeRTTIWork()
    {
    }
    int kind;
    explicit UnOperator_Data(int k) : kind(k)
    {
    }
};
struct FloatCast_Data : UnOperator_Data
{
    FloatCast_Data() : UnOperator_Data(IR::UnaryFloatCast)
    {
    }
};
struct Float4Cast_Data : UnOperator_Data
{
    Float4Cast_Data() : UnOperator_Data(IR::UnaryFloat4Cast)
    {
    }
};
struct IntCast_Data : UnOperator_Data
{
    Type_Data *type;
    IntCast_Data(Type_Data *t) : UnOperator_Data(IR::UnaryIntCast), type(t)
    {
    }
};
struct Neg_Data : UnOperator_Data
{
    Type_Data *type;
    Neg_Data(Type_Data *t) : UnOperator_Data(IR::UnaryNegate), type(t)
    {
    }
};
struct Not_Data : UnOperator_Data
{
    Not_Data() : UnOperator_Data(IR::UnaryLogicalNot)
    {
    }
};
struct UnOp_Data : Expr_Data
{
    UnOperator_Data *operation;
    Expr_Data *expr;
    UnOp_Data(UnOperator_Data *const &o, Expr_Data *e)
        : Expr_Data(IR::ExprUnary), operation(o), expr(e)
    {
    }
};
struct FunCallInfo
{
    bool registerReturn;
    ASTNodeList<bool> format;
    ASTNodeList<unsigned> parameterFlags;
    FunCallInfo(bool r, const ASTNodeList<bool> &f, const ASTNodeList<unsigned> &p)
        : registerReturn(r), format(f), parameterFlags(p)
    {
    }
};
struct FunCall_Data : Expr_Data
{
    MLGameString name;
    ASTNodeList<Expr_Data *> args;
    FunCallInfo info;
    FunCall_Data(const MLGameString &n, const ASTNodeList<Expr_Data *> &a, const FunCallInfo &i)
        : Expr_Data(IR::ExprCall), name(n), args(a), info(i)
    {
    }
};
struct Mem_Data : Expr_Data
{
    Type_Data *type;
    Expr_Data *address;
    Mem_Data(Type_Data *const &t, Expr_Data *const &e)
        : Expr_Data(IR::ExprMemory), type(t), address(e)
    {
    }
};
struct IndReg_Data : Expr_Data
{
    MLGameString name;
    Type_Data *type;
    Expr_Data *index;
    IndReg_Data(const MLGameString &n, Type_Data *const &t, Expr_Data *const &e)
        : Expr_Data(IR::ExprIndexedRegister), name(n), type(t), index(e)
    {
    }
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
struct ConstLit_Data : Expr_Data
{
    MLGameString value;
    ConstLit_Data(const MLGameString &n) : Expr_Data(IR::ExprLiteral), value(n)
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
};

struct Stmt_Data
{
    virtual void zzzzMakeRTTIWork()
    {
    }
    int kind;
    explicit Stmt_Data(int k) : kind(k)
    {
    }
};
struct Fragment_Data
{
    virtual void zzzzMakeRTTIWork()
    {
    }
    int kind;
    explicit Fragment_Data(int k) : kind(k)
    {
    }
};
struct Module_Data
{
    virtual void zzzzMakeRTTIWork()
    {
    }
    int kind;
    Module_Data() : kind(0)
    {
    }
};
struct Asm_Data : Stmt_Data
{
    MLGameString text;
    std::vector<AsmVariable> variables;
    int line;
    Asm_Data(const MLGameString &t, const std::vector<AsmVariable> &v, const int &l)
        : Stmt_Data(IR::StmtInlineAsm), text(t), variables(v), line(l)
    {
    }
};
struct Seq_Data : Stmt_Data
{
    Stmt_Data *first, *second;
    Seq_Data(Stmt_Data *const &a, Stmt_Data *const &b)
        : Stmt_Data(IR::StmtSequence), first(a), second(b)
    {
    }
};
struct Jump_Data : Stmt_Data
{
    MLGameString label;
    int line;
    Jump_Data(const int &l, const MLGameString &n) : Stmt_Data(IR::StmtJump), label(n), line(l)
    {
    }
};
struct FunCallStmt_Data : Stmt_Data
{
    MLGameString name;
    ASTNodeList<Expr_Data *> args;
    FunCallInfo info;
    int line;
    FunCallStmt_Data(const MLGameString &n, const ASTNodeList<Expr_Data *> &a, const FunCallInfo &i,
                     const int &l)
        : Stmt_Data(IR::StmtCall), name(n), args(a), info(i), line(l)
    {
    }
};
struct Assign_Data : Stmt_Data
{
    Expr_Data *left, *right;
    int line;
    Assign_Data(Expr_Data *a, Expr_Data *b, const int &l)
        : Stmt_Data(IR::StmtAssign), left(a), right(b), line(l)
    {
    }
};
struct For_Data : Stmt_Data
{
    Stmt_Data *initial;
    Expr_Data *condition;
    Stmt_Data *step, *body;
    MLGameString exit;
    int line;
    For_Data(Stmt_Data *i, Expr_Data *c, Stmt_Data *s, Stmt_Data *b, const MLGameString &e,
             const int &l)
        : Stmt_Data(IR::StmtFor), initial(i), condition(c), step(s), body(b), exit(e), line(l)
    {
    }
};
struct Do_Data : Stmt_Data
{
    Expr_Data *condition;
    Stmt_Data *body;
    MLGameString exit;
    int line;
    Do_Data(Expr_Data *c, Stmt_Data *b, const MLGameString &e, const int &l)
        : Stmt_Data(IR::StmtDo), condition(c), body(b), exit(e), line(l)
    {
    }
};
struct If_Data : Stmt_Data
{
    Expr_Data *condition;
    Stmt_Data *body, *otherwise;
    int line;
    If_Data(Expr_Data *c, Stmt_Data *b, Stmt_Data *o, const int &l)
        : Stmt_Data(IR::StmtIf), condition(c), body(b), otherwise(o), line(l)
    {
    }
};

static inline __attribute__((always_inline)) Stmt_Data *
MakeDo(const int &line, Expr_Data *condition, Stmt_Data *body, const MLGameString &label)
{
    return new Do_Data(condition, body, label, line);
}
static inline __attribute__((always_inline)) Stmt_Data *MakeFor(const int &line, Stmt_Data *initial,
                                                                Expr_Data *condition,
                                                                Stmt_Data *step, Stmt_Data *body,
                                                                const MLGameString &label)
{
    return new For_Data(initial, condition, step, body, label, line);
}
static inline __attribute__((always_inline)) Stmt_Data *
MakeIf(const int &line, Expr_Data *condition, Stmt_Data *body, Stmt_Data *otherwise)
{
    return new If_Data(condition, body, otherwise, line);
}
static inline __attribute__((always_inline)) Stmt_Data *MakeAssign(const int &line, Expr_Data *left,
                                                                   Expr_Data *right)
{
    return new Assign_Data(left, right, line);
}
static inline __attribute__((always_inline)) Stmt_Data *
MakeFunCallStmt(const int &line, const MLGameString &name, const ASTNodeList<Expr_Data *> &args,
                const FunCallInfo &info)
{
    return new FunCallStmt_Data(name, args, info, line);
}
static inline __attribute__((always_inline)) Stmt_Data *
MakeAsm(const MLGameString &text, const std::vector<AsmVariable> &variables, const int &line)
{
    return new Asm_Data(text, variables, line);
}

static inline __attribute__((always_inline)) Stmt_Data *MakeJump(const int &line,
                                                                 const MLGameString &label)
{
    return new Jump_Data(line, label);
}
static inline __attribute__((always_inline)) Stmt_Data *
MakeReturnSequence(Stmt_Data *const &value, const MLGameString &label, const int &line)
{
    Stmt_Data *jump = new Jump_Data(line, label);
    return new Seq_Data(value, jump);
}

} // namespace IR
class InstructionList
{
  public:
    static MLGameString GenLabel(const char *);
    static MLGameString GenTmp(const char *);
};
IR::Stmt_Data *Translate(ASTStmt *);
IR::Stmt_Data *Translate(ASTDecl *);
IR::Stmt_Data *Translate(ASTNodeList<ASTStmt *> &);
IR::Expr_Data *Translate(ASTExpr *, unsigned = TypeComponents, int = 0);
IR::Expr_Data *Translate(ASTLValExpr *, unsigned, int, const Type *);
ASTNodeList<IR::Expr_Data *> Translate(ASTNodeList<ASTExpr *> &);
IR::FunCallInfo TranslateCallInfo(ASTFunCall *);

IR::Type_Data *Translate(const Type &, unsigned, int);
inline IR::Operator_Data *Translate(ASTBinExpr::Operator op, Type type, unsigned int channels,
                                    unsigned int allocation)
{
    switch (op)
    {
    case ASTBinExpr::Add:
    {
        IR::Type_Data *o = Translate(type, channels, allocation);
        return new IR::Add_Data(o);
    }
    case ASTBinExpr::Sub:
    {
        IR::Type_Data *o = Translate(type, channels, allocation);
        return new IR::Sub_Data(o);
    }
    case ASTBinExpr::Mul:
    {
        IR::Type_Data *o = Translate(type, channels, allocation);
        return new IR::Mul_Data(o);
    }
    case ASTBinExpr::Div:
    {
        IR::Type_Data *o = Translate(type, channels, allocation);
        return new IR::Div_Data(o);
    }
    case ASTBinExpr::Eq:
    {
        IR::Type_Data *o = Translate(type, channels, allocation);
        return new IR::Eq_Data(o);
    }
    case ASTBinExpr::NEq:
    {
        IR::Type_Data *o = Translate(type, channels, allocation);
        return new IR::NEq_Data(o);
    }
    case ASTBinExpr::Gt:
    {
        IR::Type_Data *o = Translate(type, channels, allocation);
        return new IR::Gt_Data(o);
    }
    case ASTBinExpr::Lt:
    {
        IR::Type_Data *o = Translate(type, channels, allocation);
        return new IR::Lt_Data(o);
    }
    case ASTBinExpr::Gte:
    {
        IR::Type_Data *o = Translate(type, channels, allocation);
        return new IR::Gte_Data(o);
    }
    case ASTBinExpr::Lte:
    {
        IR::Type_Data *o = Translate(type, channels, allocation);
        return new IR::Lte_Data(o);
    }
    case ASTBinExpr::And:
        return new IR::And_Data();
    case ASTBinExpr::Or:
        return new IR::Or_Data();
    case ASTBinExpr::BitwiseAnd:
        return new IR::BitwiseAnd_Data();
    case ASTBinExpr::BitwiseOr:
        return new IR::BitwiseOr_Data();
    }
    return 0;
}
IR::Expr_Data *TranslateConst(const MLGameString &, const Type &);
IR::Type_Data *Translate(const Type &type, unsigned options, int allocation)
{
    int kind = type.flags & ~static_cast<unsigned>(TypeComponents);
    switch (kind)
    {
    case 1:
        if (!type.isUnsigned)
            return new IR::Int_Data;
        // Fall through to unsigned integer construction.
    case 2:
    make_uint:
        return new IR::UInt_Data;
    case 3:
    {
        int w = type.width;
        return new IR::Float_Data(w >> 10);
    }
    }
    if (type.flags & TypeArrayFlag)
    {
        if (!type.component)
            return new IR::UInt_Data;
        else
        {
            unsigned width = ((int)(type.width | allocation)) >> 10;
            IR::Type_Data *element = new IR::Float4_Data(0, width);
            return new IR::Array_Data(element, type.component);
        }
    }
    if (type.flags & 4)
    {
        unsigned c = (type.flags & options & static_cast<unsigned>(TypeComponents)) >> 10;
        unsigned width = ((int)(type.width | allocation)) >> 10;
        return new IR::Float4_Data(c, width);
    }
    return 0;
}

static inline unsigned RegisterMask(const Type &t)
{
    if (t.flags == 3)
        return 1;
    if (t.flags & 4)
    {
        if (!(t.flags & 256))
            return 15;
    }
    return 0;
}
IR::FunCallInfo TranslateCallInfo(ASTFunCall *call)
{
    ASTNodeList<bool> format;
    ASTNodeList<unsigned> flags;
    std::vector<Type> &types = call->callee->entry->params;
    for (int i = 0; i < call->args.Size(); ++i)
    {
        format.Add(types[i].isConstant);
        flags.Add(RegisterMask(types[i]));
    }
    return IR::FunCallInfo((call->callee->entry->returnType.flags & 6) != 6, format, flags);
}

IR::Stmt_Data *Translate(ASTNodeList<ASTStmt *> &statements)
{
    IR::Stmt_Data *result = 0;
    for (int i = 0; i < statements.length; ++i)
    {
        IR::Stmt_Data *item = Translate(statements.entries[i]);
        if (item)
        {
            if (result)
                result = new IR::Seq_Data(result, item);
            else
                result = item;
        }
    }
    return result;
}

ASTNodeList<IR::Expr_Data *> Translate(ASTNodeList<ASTExpr *> &input)
{
    ASTNodeList<IR::Expr_Data *> result;
    for (int i = 0; i < input.length; ++i)
    {
        ASTExpr *const &expr = input.entries[i];
        result.Add(Translate(expr, TypeComponents, 0));
    }
    return result;
}

IR::Stmt_Data *Translate(ASTStmt *node)
{
    using namespace IR;
    if (node)
        switch (node->kind)
        {
        case -1:
            return 0;
        case 0:
        {
            ScopedNode scope(node);
            ASTIfStmt *s = static_cast<ASTIfStmt *>(node);
            Expr_Data *condition = Translate(s->condition);
            Stmt_Data *body = Translate(s->body);
            Stmt_Data *otherwise = Translate(s->otherwise);
            return MakeIf(s->line, condition, body, otherwise);
        }
        case 1:
        {
            ScopedNode scope(node);
            ASTDoStmt *s = static_cast<ASTDoStmt *>(node);
            MLGameString label = InstructionList::GenLabel("DO_END");
            s->loop->registerName = label;
            Expr_Data *condition = Translate(s->condition);
            Stmt_Data *body = Translate(s->body);
            return MakeDo(s->line, condition, body, label);
        }
        case 2:
        {
            ScopedNode scope(node);
            ASTForStmt *s = static_cast<ASTForStmt *>(node);
            MLGameString label = InstructionList::GenLabel("FOR_END");
            s->loop->registerName = label;
            Stmt_Data *initial = Translate(s->initial);
            Expr_Data *condition = Translate(s->condition);
            Stmt_Data *step = Translate(s->step);
            Stmt_Data *body = Translate(s->body);
            return MakeFor(s->line, initial, condition, step, body, label);
        }
        case 3:
        {
            ScopedNode scope(node);
            ASTAssignStmt *s = static_cast<ASTAssignStmt *>(node);
            Expr_Data *left = Translate(s->left, TypeComponents, 0, 0);
            unsigned mask = s->type.flags & TypeComponents;
            int width = s->type.width;
            Expr_Data *right = Translate(s->right, mask, width);
            return MakeAssign(s->line, left, right);
        }
        case 4:
        {
            ScopedNode scope(node);
            return Translate(static_cast<ASTBlockStmt *>(node)->statements);
        }
        case 5:
        {
            ScopedNode scope(node);
            ASTCallStmt *s = static_cast<ASTCallStmt *>(node);
            MLGameString name(MLTempString("_") +
                              MLTempString(s->call->callee->entry->name.c_str()));
            ASTNodeList<Expr_Data *> args = Translate(s->call->args);
            FunCallInfo info = TranslateCallInfo(s->call);
            return MakeFunCallStmt(s->line, name, args, info);
        }
        case 6:
        {
            ScopedNode scope(node);
            return Translate(static_cast<ASTDeclStmt *>(node)->decl);
        }
        case 7:
        {
            ScopedNode scope(node);
            ASTReturnStmt *s = static_cast<ASTReturnStmt *>(node);
            Stmt_Data *value = Translate(s->value);
            if (value)
                return MakeReturnSequence(value, s->function->registerName, s->line);
            const MLGameString &label = s->function->registerName;
            const int &line = s->line;
            return MakeJump(line, label);
        }
        case 8:
        {
            ScopedNode scope(node);
            ASTBreakStmt *s = static_cast<ASTBreakStmt *>(node);
            const MLGameString &label = s->loop->registerName;
            const int &line = s->line;
            return MakeJump(line, label);
        }
        case 9:
        {
            ScopedNode scope(node);
            ASTAsmStmt *s = static_cast<ASTAsmStmt *>(node);
            return MakeAsm(s->text, s->variables, s->line);
        }
        }
    return 0;
}

IR::Expr_Data *TranslateConst(const MLGameString &value, const Type &type)
{
    MLGameString text("", false);
    switch (type.flags)
    {
    case 2:
    {
        text = MLGameString(value == MLGameString("true", false) ? "1" : "0", false);
        break;
    }
    case 3:
    {
#if defined(__GNUC__) && __GNUC__ == 3 && defined(__linux__)
        float scalar = (float)__strtod_internal(value.c_str(), 0, 0);
#else
        float scalar = (float)std::strtod(value.c_str(), 0);
#endif
        text = MLGameString(MLTempString("%e", (double)scalar));
        break;
    }
    default:
        text = value;
        break;
    }
    return new IR::ConstLit_Data(text);
}

static inline __attribute__((always_inline)) IR::UnOperator_Data *
TranslateUnary(int operation, Type type, unsigned channels, int width)
{
    using namespace IR;
    switch (operation)
    {
    case 1:
    {
        Type_Data *t = Translate(type, channels, width);
        return new Neg_Data(t);
    }
    case 0:
        return new Not_Data;
    case 2:
    {
        Type_Data *t = Translate(type, channels, width);
        return new IntCast_Data(t);
    }
    case 3:
        return new FloatCast_Data;
    case 4:
        return new Float4Cast_Data;
    }
    return 0;
}
IR::Expr_Data *Translate(ASTExpr *node, unsigned channels, int width)
{
    using namespace IR;
    if (node)
        switch (node->kind)
        {
        case -1:
            return 0;
        case 0:
        {
            ScopedNode scope(node);
            ASTBinExpr *n = static_cast<ASTBinExpr *>(node);
            Operator_Data *op = Translate(n->operatorKind, n->operandType, channels, width);
            Expr_Data *left = Translate(n->left, channels, width);
            Expr_Data *right = Translate(n->right, channels, width);
            Expr_Data *result = new BinOp_Data(op, left, right);
            if (node->type.isConstant)
            {
                Type_Data *t = Translate(node->type, channels, width);
                return new ConstExpr_Data(t, result);
            }
            return result;
        }
        case 1:
        {
            ScopedNode scope(node);
            ASTUnExpr *n = static_cast<ASTUnExpr *>(node);
            UnOperator_Data *op = TranslateUnary(n->operatorKind, n->operandType, channels, width);
            Expr_Data *operand = Translate(n->operand, channels, width);
            Expr_Data *result = new UnOp_Data(op, operand);
            if (node->type.isConstant)
            {
                Type_Data *t = Translate(node->type, channels, width);
                return new ConstExpr_Data(t, result);
            }
            return result;
        }
        case 2:
        {
            ScopedNode scope(node);
            ASTLiteral *n = static_cast<ASTLiteral *>(node);
            Type_Data *t = Translate(n->type, channels, width);
            Expr_Data *e = TranslateConst(n->value, n->type);
            return new ConstExpr_Data(t, e);
        }
        case 3:
        {
            ScopedNode scope(node);
            return Translate(static_cast<ASTLValExpr *>(node), channels, width, 0);
        }
        case 4:
        {
            ScopedNode scope(node);
            ASTCallExpr *n = static_cast<ASTCallExpr *>(node);
            MLGameString name(MLTempString("_") +
                              MLTempString(n->call->callee->entry->name.c_str()));
            ASTNodeList<Expr_Data *> args = Translate(n->call->args);
            FunCallInfo info = TranslateCallInfo(n->call);
            return new FunCall_Data(name, args, info);
        }
        }
    return 0;
}

static inline MLGameString PrepareRegister(ASTVarDecl *decl, MLGameString name)
{
    return decl->entry->GetType().isParameter
               ? MLGameString(MLTempString("\\") + MLTempString(name.c_str()))
               : name;
}

namespace IR
{
static inline __attribute__((always_inline)) Expr_Data *MakeReg_Data(const MLGameString &name,
                                                                     Type_Data *t)
{
    return new Reg_Data(name, t);
}
static inline __attribute__((always_inline)) Expr_Data *
MakeIndReg_Data(const MLGameString &name, Type_Data *t, Expr_Data *index)
{
    return new IndReg_Data(name, t, index);
}
} // namespace IR
IR::Expr_Data *Translate(ASTLValExpr *node, unsigned channels, int width, const Type *overrideType)
{
    using namespace IR;
    if (node)
    {
        int kind = node->lvalKind;
        switch (kind)
        {
        case 0:
        {
            ScopedNode scope(node);
            ASTNamedLVal *n = static_cast<ASTNamedLVal *>(node);
            if (n->type.isConstant)
            {
                Type_Data *const &t = Translate(n->type, channels, width);
                MLGameString name(n->entry->registerName.c_str(), false);
                Expr_Data *lit = new ConstLit_Data(name);
                return new ConstExpr_Data(t, lit);
            }
            MLGameString name(MLTempString("%s", n->entry->registerName.c_str()));
            return MakeReg_Data(name,
                                Translate(overrideType ? *overrideType : n->type, channels, width));
        }

        case 1:
        {
            ScopedNode scope(node);
            ASTIndexedLVal *n = static_cast<ASTIndexedLVal *>(node);
            if (!n->type.component)
            {
                Type_Data *const &t =
                    Translate(overrideType ? *overrideType : n->type, channels, width);
                Type_Data *integer = new UInt_Data;
                Operator_Data *op = new Add_Data(integer);
                Expr_Data *left = Translate(n->base, TypeComponents, 0, 0);
                Expr_Data *right = Translate(n->index, TypeComponents, 0);
                Expr_Data *address = new BinOp_Data(op, left, right);
                return new Mem_Data(t, address);
            }
            const MLGameString &name = static_cast<ASTNamedLVal *>(n->base)->entry->registerName;
            Type_Data *const &t =
                Translate(overrideType ? *overrideType : n->type, channels, width);
            return MakeIndReg_Data(name, t, Translate(n->index, TypeComponents, 0));
        }

        case 2:
        {
            ScopedNode scope(node);
            ASTMemberLVal *n = static_cast<ASTMemberLVal *>(node);
            return Translate(n->base, n->type.flags & TypeComponents, n->type.width, &n->type);
        }

        case -1:
        default:
            break;
        }
    }
    return 0;
}

IR::Stmt_Data *Translate(ASTDecl *node)
{
    if (node)
    {
        switch (node->kind)
        {
        case -1:
            return 0;
        case 0:
        {
            ScopedNode scope(node);
            ASTVarDecl *decl = static_cast<ASTVarDecl *>(node);
            SymbolTableEntry *entry = decl->entry;
            MLGameString *reg = &entry->registerName;
            entry->registerName =
                entry->GetType().isParameter
                    ? MLGameString(MLTempString("\\") + MLTempString(reg->c_str()))
                    : *reg;
            if (__builtin_expect(decl->initializer != 0, 0))
                return Translate(decl->initializer);
            return 0;
        }
        case 1:
        {
            ScopedNode scope(node);
            ASTArrayVarDecl *decl = static_cast<ASTArrayVarDecl *>(node);
            SymbolTableEntry *entry = decl->entry;
            entry->registerName =
                PrepareRegister(decl, InstructionList::GenTmp(entry->name.c_str()));
            if (__builtin_expect(decl->initializer != 0, 0))
                return Translate(decl->initializer);
        }
        break;
        case 2:
        {
            ScopedNode scope(node);
            break;
        }
        case 3:
        {
            ScopedNode scope(node);
        }
            return 0;
        }
    }
    return 0;
}

// These views follow the actual parser AST layout, including native pointer widths.
struct ASTLiteralLVal : ASTExpr
{
    MLGameString value;
};
struct ASTAssignment : ASTStmt
{
    ASTLValExpr *destination;
    ASTLiteralLVal *value;
};
struct ASTGroupDecl : ASTDecl
{
    unsigned field;
    ASTNodeList<ASTVarDecl *> variables;
};
struct ASTFunction
{
#ifdef REVCL_VUC_NATIVE_ABI
    void *vtable;
    int line, kind;
#else
    unsigned header[3];
#endif
    MLGameString name;
    ASTNodeList<ASTVarDecl *> params;
    SymbolTableEntry *entry, *returnEntry;
};
struct ASTFunDecl : ASTDecl
{
    ASTFunction *function;
    ASTStmt *body;
};
namespace IR
{
struct Stmt_Data;
class FragImport_Data : public Fragment_Data
{
  public:
    MLGameString name;
    explicit FragImport_Data(const MLGameString &text)
        : Fragment_Data(IR::FragmentImport), name(text)
    {
    }
};
struct FragConstant_Data : Fragment_Data
{
    MLGameString name, value;
    FragConstant_Data(const MLGameString &n, const MLGameString &v)
        : Fragment_Data(IR::FragmentConstant), name(n), value(v)
    {
    }
};
struct FragFunction_Data : Fragment_Data
{
    MLGameString name;
    ASTNodeList<MLGameString> params;
    Stmt_Data *body;
    MLGameString exit;
    FragFunction_Data(const MLGameString &n, const ASTNodeList<MLGameString> &p,
                      Stmt_Data *const &b, const MLGameString &e)
        : Fragment_Data(IR::FragmentFunction), name(n), params(p), body(b), exit(e)
    {
    }
};
} // namespace IR
IR::Stmt_Data *Translate(ASTStmt *);
template <class T> void Translate(ASTNodeList<T> &list)
{
    for (int i = 0; i < list.length; ++i)
        Translate(list.entries[i]);
}
static inline __attribute__((always_inline)) MLGameString FragmentRegister(MLGameString name,
                                                                           Type type)
{
    if (type.isParameter)
        return MLGameString(MLTempString("\\") + MLTempString(name.c_str()));
    return name;
}
static inline __attribute__((always_inline)) ASTNodeList<MLGameString>
ParameterNames(ASTNodeList<ASTVarDecl *> &decls)
{
    ASTNodeList<MLGameString> args;
    int i = 0;
    if (i < decls.Size())
        do
        {
            SymbolTableEntry *entry = decls[i]->entry;
            entry->registerName = InstructionList::GenTmp(entry->name.c_str());
            args.Add(decls[i]->entry->registerName);
            SymbolTableEntry *r = decls[i]->entry;
            MLGameString &name = r->registerName;
            Type type = r->type;
            r->registerName = type.isParameter
                                  ? MLGameString(MLTempString("\\") + MLTempString(name.c_str()))
                                  : name;
        } while (++i < decls.Size());
    return args;
}
IR::Fragment_Data *TranslateFrag(ASTDecl *node)
{
    using namespace IR;
    if (node)
        switch (node->kind)
        {
        case -1:
            return 0;
        case 0:
        {
            ScopedNode scope(node);
            ASTVarDecl *d = static_cast<ASTVarDecl *>(node);
            SymbolTableEntry *entry = d->entry;
            entry->registerName =
                FragmentRegister(InstructionList::GenTmp(entry->name.c_str()), d->type);
            if (__builtin_expect(d->initializer != 0, 0))
            {
                ASTAssignment *init = reinterpret_cast<ASTAssignment *>(d->initializer);
                const MLGameString &n = d->entry->registerName;
                const MLGameString &v = init->value->value;
                return new FragConstant_Data(n, v);
            }
            return 0;
        }
        case 1:
        {
            ScopedNode scope(node);
            return 0;
        }
        case 2:
        {
            ScopedNode scope(node);
            Translate(static_cast<ASTGroupDecl *>(node)->variables);
        }
        break;
        case 3:
        {
            ScopedNode scope(node);
            ASTFunDecl *d = static_cast<ASTFunDecl *>(node);
            ASTNodeList<MLGameString> params;
            MLGameString exit = InstructionList::GenLabel("RETURN");
            d->function->entry->registerName = exit;
            if ((d->function->entry->returnType.flags & 6) != 6)
            {
                SymbolTableEntry *entry = d->function->returnEntry;
                entry->registerName = entry->name;
                params.Add(entry->registerName);
                SymbolTableEntry *r = d->function->returnEntry;
                MLGameString &name = r->registerName;
                Type type = r->type;
                r->registerName =
                    type.isParameter ? MLGameString(MLTempString("\\") + MLTempString(name.c_str()))
                                     : name;
            }
            ASTNodeList<MLGameString> args = ParameterNames(d->function->params);
            params += args;
            const MLGameString &functionName = d->function->name;
            MLGameString name(MLTempString("_") + MLTempString(functionName.c_str()));
            Stmt_Data *body = Translate(d->body);
            FragFunction_Data *result = new FragFunction_Data(name, params, body, exit);
            return result;
        }
        }
    return 0;
}

IR::Fragment_Data *TranslateFrag(const MLGameString &name)
{
    return new IR::FragImport_Data(name);
}

struct ASTModule
{

#ifdef REVCL_VUC_NATIVE_ABI
    void *vtable;
    int line;
#else
    unsigned header[2];
#endif

    ASTNodeList<MLGameString> imports;
    ASTNodeList<ASTVarDecl *> variables;
    ASTNodeList<ASTDecl *> declarations;
};

namespace IR
{
struct OrdModule_Data : Module_Data
{
    ASTNodeList<Fragment_Data *> fragments;
    explicit OrdModule_Data(const ASTNodeList<Fragment_Data *> &items)
        : Module_Data(), fragments(items)
    {
    }
};
} // namespace IR

template <class T> ASTNodeList<IR::Fragment_Data *> TranslateFragList(ASTNodeList<T> &input)
{
    ASTNodeList<IR::Fragment_Data *> result;
    for (int i = 0; i < input.length; ++i)
        result.Add(TranslateFrag(input.entries[i]));
    return result;
}

IR::Module_Data *Translate_Translate(ASTModule *module)
{
    ASTNodeList<IR::Fragment_Data *> fragments = TranslateFragList(module->imports);
    fragments += TranslateFragList(module->variables);
    fragments += TranslateFragList(module->declarations);
    return new IR::OrdModule_Data(fragments);
}
