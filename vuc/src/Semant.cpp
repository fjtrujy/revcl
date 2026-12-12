#include "TypeFlags.h"
// Consolidated VUC Semant.cpp translation unit.
#include "MLGameString.h"
#include <vector>
#include <cstring>
#include <iostream>

struct Type
{
    unsigned flags, component, width;
    bool isParameter, isConstant, unsizedArray, isUnsigned;
    Type()
    {
    }
    Type(const Type &left, const Type &right)
    {
        if ((left.flags & ~static_cast<unsigned>(TypeComponents)) ==
            (right.flags & ~static_cast<unsigned>(TypeComponents)))
            flags = left.flags & right.flags;
        else
            flags = left.flags;
        component = 0;
        isParameter = false;
        isConstant = left.isConstant && right.isConstant;
        unsizedArray = left.unsizedArray || right.unsizedArray;
        width = left.width;
        isUnsigned = left.isUnsigned || right.isUnsigned;
    }
    Type(unsigned k) : flags(k), component(0), width(0), isParameter(false), isConstant(false)
    {
        bool p2 = false;
        if (flags & TypeArrayFlag)
            p2 = true;
        unsizedArray = p2;
        isUnsigned = false;
        if (flags == 4)
            flags |= TypeComponents;
    }
    Type(int k) : flags(k), component(0), width(0), isParameter(false), isConstant(false)
    {
        bool p2;
        if (flags & TypeArrayFlag)
            p2 = true;
        else
            p2 = false;
        unsizedArray = p2;
        isUnsigned = false;
        if (flags == 4)
            flags |= TypeComponents;
    }
    Type(unsigned f, unsigned c, unsigned w, bool p, bool i, bool q, bool r)
        : flags(f), component(c), width(w), isParameter(p), isConstant(i), unsizedArray(q),
          isUnsigned(r)
    {
    }
    inline void Merge(const Type &left, const Type &right)
    {
        if ((left.flags & ~static_cast<unsigned>(TypeComponents)) ==
            (right.flags & ~static_cast<unsigned>(TypeComponents)))
            flags = left.flags & right.flags;
        else
            flags = left.flags;
        component = 0;
        isParameter = false;
        isConstant = left.isConstant && right.isConstant;
        unsizedArray = left.unsizedArray || right.unsizedArray;
        width = left.width;
        isUnsigned = left.isUnsigned || right.isUnsigned;
    }
    bool IsAssignable(const Type &other, bool allow) const __attribute__((pure));
};

inline bool Type::IsAssignable(const Type &other, bool allow) const
{
    if (flags != other.flags)
    {
        if ((flags & 0xffffc3ffu) == 4 && (other.flags & 0xffffc3ffu) == 4)
        {
            if ((other.flags & flags) == flags)
                return true;
        }
        return false;
    }
    if ((flags & static_cast<unsigned>(TypeArrayFlag)) && !component && other.component)
        return false;
    if (isConstant && (!other.isConstant || !allow))
        return false;
    return true;
}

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
struct ASTBinExpr : ASTExpr
{
    ASTExpr *left, *right;
    unsigned operatorKind;
    Type operandType;
};
struct ASTUnExpr : ASTExpr
{
    ASTExpr *operand;
    unsigned operatorKind;
    Type operandType;
};
struct SymbolTableEntry
{
    Type type, returnType;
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
    ASTNamedLVal *member;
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
    ASTNode *Last() const
    {
        int n = length;
        --n;
        return entries[n];
    }
    ASTNode *Top() const
    {
        int n = length;
        --n;
        return entries[n];
    }
    ASTNode *GetLast() const
    {
        int n = length;
        --n;
        return entries[n];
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
    ASTNodeList() : length(0), capacity(0), entries(0)
    {
    }
    ASTNodeList(const ASTNodeList &other) : length(0), capacity(0), entries(0)
    {
        int cap = other.capacity;
        if (cap)
        {
            int n = other.length;
            T *old = other.entries;
            entries = new T[cap];
            if (old)
                __builtin_memcpy(entries, old, n * sizeof(T));
            capacity = cap;
            length = n;
        }
    }
    int Size() const
    {
        return length;
    }
    T &operator[](int i)
    {
        return entries[i];
    }
    const T &operator[](int i) const
    {
        return entries[i];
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
    bool allowConstant;
};
struct ASTBlockStmt : ASTStmt
{
    ASTNodeList<ASTStmt *> statements;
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
struct ASTFunCallExpr : ASTExpr
{
    ASTFunCall *call;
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

struct ASTVarDecl : ASTDecl
{
    MLGameString name;
    Type type;
    ASTStmt *initializer;
    SymbolTableEntry *entry;
};
struct ASTArrayDecl : ASTVarDecl
{
};
struct ASTFuncDecl : ASTDecl
{
    MLGameString name;
    ASTNodeList<ASTVarDecl *> parameters;
    SymbolTableEntry *entry, *result;
};
struct ASTFunctionDecl : ASTDecl
{
    ASTFuncDecl *signature;
    ASTStmt *body;
    Type returnType;
};
struct ASTModule
{
#ifdef REVCL_VUC_NATIVE_ABI
    void *vtable;
    int line;
    ASTNodeList<MLGameString> imports;
#else
    char header_[0x14];
#endif
    ASTNodeList<ASTVarDecl *> vars;
    ASTNodeList<ASTDecl *> decls;
};

extern bool error;
extern char *currFileName;
extern const char *typeNames[];

Type Check(ASTExpr *);
Type Check(ASTLValExpr *);
void Check(ASTStmt *);
void Check(ASTDecl *);
template <class T> void Check(ASTNodeList<T> &);

static inline const char *ChannelSuffix(const Type &type)
{
    unsigned mask = type.flags & TypeComponents;
    if (mask == TypeComponents)
        return "";
    MLTempString suffix(mask ? "." : "");
    suffix += MLTempString(type.flags & TypeComponentX ? "x" : "");
    suffix += MLTempString(type.flags & TypeComponentY ? "y" : "");
    suffix += MLTempString(type.flags & TypeComponentZ ? "z" : "");
    suffix += MLTempString(type.flags & TypeComponentW ? "w" : "");
    return suffix.text;
}

inline __attribute__((always_inline)) std::ostream &operator<<(std::ostream &out, Type type)
{
    static const char *tn[] = {"error", "int", "bool", "float", "float4", "function", "void"};
    bool array = (type.flags >> 8) & 1;
    unsigned base = type.flags & ~0x3d00u;
    if (array)
    {
        const char *suffix = ChannelSuffix(type);
        return out << (type.isConstant ? "const " : "") << tn[base] << "[" << (int)type.component
                   << "]" << suffix;
    }
    const char *suffix = ChannelSuffix(type);
    return out << (type.isConstant ? "const " : "") << tn[base] << suffix;
}

static inline std::ostream &ErrorPrefix()
{
    error = true;
    std::cout << currFileName;
    return std::cout << "(" << matchStack.Last()->line;
}

static inline __attribute__((always_inline)) Type CheckEqual(const Type &actual,
                                                             const Type &expected)
{
    if (actual.flags != expected.flags)
        ErrorPrefix() << "): type '" << actual << "' must be equal to '" << expected << "'"
                      << std::endl;
    return actual;
}

static inline __attribute__((always_inline)) const char *BinaryOperatorName(unsigned op)
{
    const char *names[14] = {"+", "-",  "*",  "/",   "==", "!=", ">",
                             "<", ">=", "<=", "and", "or", 0,    0};
    return names[op];
}
static inline __attribute__((always_inline)) int BinaryOperatorClass(unsigned op)
{
    int classes[14] = {0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 2, 2, 0, 0};
    return classes[op];
}
static inline __attribute__((always_inline)) void InvalidBinary(unsigned op, const Type &type)
{
    const char *name = BinaryOperatorName(op);
    ErrorPrefix() << "): the operator '" << name << "' is not defined for operands of type '"
                  << type << "'" << std::endl;
}

template <class T> inline T Min(T a, T b)
{
    return a > b ? b : a;
}
void CheckActualParamList(const ASTNodeList<ASTExpr *> &args, const std::vector<Type> &params,
                          const MLGameString &name)
{
    if (args.Size() > (int)params.size())
        ErrorPrefix() << "): Too many actual parameters(" << args.Size() << ") to function "
                      << name.c_str() << " wants (" << params.size() << ")" << std::endl;
    else if (args.Size() < (int)params.size())
        ErrorPrefix() << "): Too few actual parameters(" << args.Size() << ") to function "
                      << name.c_str() << " wants (" << params.size() << ")" << std::endl;
    for (int i = 0; i < Min((int)params.size(), args.Size()); ++i)
    {
        CheckEqual(Check(args[i]), params[i]);
    }
}

Type Check(ASTFunCall *call)
{
    Check(call->callee);
    Check(call->args);
    CheckActualParamList(call->args, call->callee->entry->params, call->callee->entry->name);
    return call->callee->entry->type;
}

static inline __attribute__((always_inline)) void CheckBlockStmt(ASTStmt *node)
{
    ScopedNode scope(node);
    Check(static_cast<ASTBlockStmt *>(node)->statements);
}
static inline __attribute__((always_inline)) void CheckReturnStmt(ASTStmt *node)
{
    ScopedNode scope(node);
    Check(static_cast<ASTReturnStmt *>(node)->value);
}
static inline __attribute__((always_inline)) void CheckBreakStmt(ASTStmt *node)
{
    ScopedNode scope(node);
}

void Check(ASTStmt *node)
{
    if (!node)
        return;
    switch (node->kind)
    {
    case -1:
        return;
    case 0:
    {
        ScopedNode scope(node);
        ASTIfStmt *s = static_cast<ASTIfStmt *>(node);
        Check(s->condition);
        Check(s->body);
        if (s->otherwise)
            Check(s->otherwise);
        break;
    }
    case 1:
    {
        ScopedNode scope(node);
        ASTDoStmt *s = static_cast<ASTDoStmt *>(node);
        Check(s->condition);
        Check(s->body);
        break;
    }
    case 2:
    {
        ScopedNode scope(node);
        ASTForStmt *s = static_cast<ASTForStmt *>(node);
        Check(s->initial);
        Check(s->condition);
        Check(s->step);
        Check(s->body);
        break;
    }
    case 3:
    {
        ScopedNode scope(node);
        ASTAssignStmt *s = static_cast<ASTAssignStmt *>(node);
        Type result;
        Type left = Check(s->left);
        Type right = Check(s->right);
        if (!left.IsAssignable(right, s->allowConstant))
            ErrorPrefix() << "): variables of type '" << left
                          << "' cannot be assigned the value of '" << right << "'" << std::endl;
        result.Merge(left, right);
        s->type = result;
        break;
    }
    case 4:
        CheckBlockStmt(node);
        break;
    case 5:
    {
        ScopedNode scope(node);
        ASTFunCall *call = static_cast<ASTCallStmt *>(node)->call;
        CheckEqual(Check(call), Type(5));
        break;
    }
    case 6:
    {
        ScopedNode scope(node);
        Check(static_cast<ASTDeclStmt *>(node)->decl);
        break;
    }
    case 7:
        CheckReturnStmt(node);
        break;
    case 8:
        CheckBreakStmt(node);
        break;
    }
}

Type Check(ASTExpr *node)
{
    if (node)
        switch (node->kind)
        {
        case -1:
            break;
        case 0:
        {
            ScopedNode scope(node);
            ASTBinExpr *s = static_cast<ASTBinExpr *>(node);
            Type left = Check(s->left);
            Type right = Check(s->right);
            if (s->operatorKind <= 1 && (left.flags & TypeArrayFlag) && right.flags == 1)
            {
                s->operandType = left;
                return node->type = left;
            }
            CheckEqual(left, right);
            switch (BinaryOperatorClass(s->operatorKind))
            {
            case 1:
                if (left.flags & 4)
                    if (!(left.flags & TypeArrayFlag))
                        InvalidBinary(s->operatorKind, left);
                s->operandType = left;
                node->type = Type(2);
                node->type.isConstant = left.isConstant && right.isConstant;
                return node->type;
            case 2:
                if ((left.flags & TypeArrayFlag) || (right.flags & TypeArrayFlag))
                    InvalidBinary(s->operatorKind, left);
                CheckEqual(left, Type(2));
                s->operandType = Type(2);
                return node->type = Type(2);
            case 0:
                if ((left.flags & TypeArrayFlag) || (right.flags & TypeArrayFlag))
                    InvalidBinary(s->operatorKind, left);
                if (left.flags == 2)
                    InvalidBinary(s->operatorKind, left);
                if (s->operatorKind == 3 && (left.flags & 4))
                    ErrorPrefix()
                        << "): the operator '/' is not defined for operands of type 'float4'."
                        << std::endl;
                s->operandType = Type(left, right);
                return node->type = s->operandType;
            }
            break;
        }
        case 1:
        {
            ScopedNode scope(node);
            ASTUnExpr *s = static_cast<ASTUnExpr *>(node);
            Type operand = Check(s->operand);
            switch (s->operatorKind)
            {
            case 0:
                CheckEqual(operand, Type(2));
                node->type = operand;
                return s->operandType = operand;
            case 1:
                if (operand.flags == 2)
                    ErrorPrefix() << "): unary '-' is not defined for operands of type '" << operand
                                  << "'" << std::endl;
                s->operandType = operand;
                return node->type = operand;
            case 2:
                if (operand.flags - 2 > 1)
                    ErrorPrefix() << "): the operator 'int()' is not defined for operands of type '"
                                  << operand << "'" << std::endl;
                s->operandType = operand;
                return node->type = Type(1);
            case 4:
                s->operandType = Type(3);
                CheckEqual(operand, Type(3));
                return node->type = Type(4);
            case 3:
                s->operandType = Type(3);
                s->operandType.width = TypeComponentX;
                CheckEqual(operand, Type(1));
                return node->type = s->operandType;
            }
            break;
        }
        case 2:
        {
            ScopedNode scope(node);
            return node->type;
        }
        case 3:
        {
            ScopedNode scope(node);
            return node->type = Check(static_cast<ASTLValExpr *>(node));
        }
        case 4:
        {
            ScopedNode scope(node);
            ASTFunCallExpr *s = static_cast<ASTFunCallExpr *>(node);
            Check(s->call);
            return node->type = s->call->callee->entry->returnType;
        }
        }
    return Type(0);
}

Type Check(ASTLValExpr *node)
{
    if (node)
        switch (node->lvalKind)
        {
        case 0:
        {
            ScopedNode scope(node);
            node->type = static_cast<ASTNamedLVal *>(node)->entry->type;
            return node->type;
        }
        case 1:
        {
            ScopedNode scope(node);
            ASTIndexedLVal *n = static_cast<ASTIndexedLVal *>(node);
            Type base = Check(n->base);
            CheckEqual(base, Type(base.flags | TypeArrayFlag));
            CheckEqual(Check(n->index), Type(1));
            if (base.component && !n->index->type.isConstant)
                ErrorPrefix() << "): the indexing expression of a fixed length array must be a "
                                 "compile time constant (all terms constants)"
                              << std::endl;
            node->type = base;
            node->type.flags &= ~static_cast<unsigned>(TypeArrayFlag);
            return node->type;
        }
        case 2:
        {
            ScopedNode scope(node);
            ASTMemberLVal *n = static_cast<ASTMemberLVal *>(node);
            Type base = Check(n->base);
            if (base.flags & 4)
            {
                n->member->entry->type.unsizedArray = base.unsizedArray;
                node->type = n->member->entry->type;
                return node->type;
            }
        }
        case -1:
        default:
            break;
        }
    return Type(0);
}

static inline void AddFormalTypes(ASTFuncDecl *decl)
{
    ASTNodeList<ASTVarDecl *> &parameters = decl->parameters;
    std::vector<Type> &params = decl->entry->params;
    for (int i = 0; i < parameters.Size(); ++i)
        params.push_back(parameters[i]->entry->type);
}

template <class T> void Check(ASTNodeList<T> &list)
{
    for (int i = 0; i < list.length; ++i)
        Check(list.entries[i]);
}

void Check(ASTDecl *node)
{
    if (!node)
        return;
    switch (node->kind)
    {
    case -1:
        return;
    case 0:
    {
        ScopedNode scope(node);
        ASTVarDecl *decl = static_cast<ASTVarDecl *>(node);
        if (__builtin_expect((decl->type.flags & 3) == 3, 1))
            decl->type.width = TypeComponentX;
        decl->entry->type = decl->type;
        if (decl->initializer)
            Check(decl->initializer);
        break;
    }
    case 1:
    {
        ScopedNode scope(node);
        ASTArrayDecl *decl = static_cast<ASTArrayDecl *>(node);
        decl->entry->type = decl->type;
        if (decl->initializer)
            Check(decl->initializer);
        break;
    }
    case 2:
    {
        ScopedNode scope(node);
        ASTFuncDecl *decl = static_cast<ASTFuncDecl *>(node);
        decl->entry->type = Type(5);
        ASTNodeList<ASTVarDecl *> &parameters = decl->parameters;
        Check(parameters);
        for (int i = 0; i < parameters.Size(); ++i)
            parameters[i]->entry->type.isParameter = true;
        AddFormalTypes(decl);
        break;
    }
    case 3:
    {
        ScopedNode scope(node);
        ASTFunctionDecl *decl = static_cast<ASTFunctionDecl *>(node);
        Check(decl->signature);
        decl->signature->entry->type = Type(5);
        decl->signature->entry->returnType = decl->returnType;
        decl->signature->result->type = decl->returnType;
        decl->signature->result->type.isParameter = true;
        Check(decl->body);
    }
        return;
    }
}

void Semant_Check(ASTModule *module)
{
    Check(module->vars);
    Check(module->decls);
}
