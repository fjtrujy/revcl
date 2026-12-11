// Provisional expression checker recovered from 0x08063c60.
// Experimental only: operator table order and stack accessor recovered;
// function size and switch destinations remain unresolved.
#include "../src/MLGameString.h"
#include <vector>
#include <cstring>
#include <iostream>
struct Type {
    unsigned flags, component, width;
    bool isParameter, indirect, property2, property3;
    Type() {}
    Type(const Type &left, const Type &right) {
        if ((left.flags & ~0x3c00u) == (right.flags & ~0x3c00u))
            flags = left.flags & right.flags;
        else
            flags = left.flags;
        component = 0;
        isParameter = false;
        indirect = left.indirect && right.indirect;
        property2 = left.property2 || right.property2;
        width = left.width;
        property3 = left.property3 || right.property3;
    }

    Type(unsigned k) : flags(k), component(0), width(0), isParameter(false), indirect(false) {
        if (flags & 0x100) property2 = true; else property2 = false;
        property3 = false;
        if (flags == 4) flags = 0x3c04;
    }
    Type(unsigned f, unsigned c, unsigned w, bool p, bool i, bool q, bool r)
        : flags(f), component(c), width(w), isParameter(p), indirect(i), property2(q), property3(r) {}
    Type &Merge(const Type &, const Type &);
    bool IsAssignable(const Type &, bool) const;
};
struct ASTNode { virtual void apa(); int line; };
struct ASTExpr : ASTNode { int kind; Type type; };
struct ASTBinExpr : ASTExpr { ASTExpr *left,*right; unsigned op; Type operandType; };
struct ASTUnExpr : ASTExpr { ASTExpr *operand; unsigned op; Type operandType; };
struct SymbolTableEntry {
    Type type,returnType;
    MLGameString name;
    std::vector<Type> params;
    MLGameString registerName;
};
struct ASTLValExpr : ASTExpr { int lvalKind; };
struct ASTNamedLVal : ASTLValExpr { SymbolTableEntry *entry; };
struct ASTIndexedLVal : ASTLValExpr { unsigned field; ASTLValExpr *base; ASTExpr *index; };
struct ASTMemberLVal : ASTLValExpr { unsigned field; ASTLValExpr *base; };
struct MatchStack {
    int length,capacity;
    ASTNode **entries;
    void Resize(int expanded) {
        int previous=length;
        ASTNode **old=entries;
        entries=new ASTNode *[expanded];
        if(old) __builtin_memcpy(entries,old,previous*sizeof(ASTNode *));
        capacity=expanded;
        length=previous;
    }
    void Add(ASTNode *const &node) {
        if(length>=capacity) Resize(capacity ? 2*capacity : 16);
        entries[length++]=node;
    }
    ASTNode *Top() const { int i=length; --i; return entries[i]; }
    void Pop() { if(length>0) --length; }
};
extern MatchStack matchStack;
struct ScopedNode {
    explicit ScopedNode(ASTNode *node) {matchStack.Add(node);}
    ~ScopedNode(){matchStack.Pop();}
};

template<class T> struct ASTNodeList {
    int length,capacity; T *entries;
    ASTNodeList():length(0),capacity(0),entries(0){}
    ASTNodeList(const ASTNodeList &other):length(0),capacity(0),entries(0) {
        int cap=other.capacity;
        if (cap) {
            int n=other.length;
            T *old=other.entries;
            entries=new T[cap];
            if (old) __builtin_memcpy(entries,old,n*sizeof(T));
            capacity=cap;
            length=n;
        }
    }
};
struct ASTDecl; struct ASTStmt;
struct ASTFunCall { unsigned header[2]; ASTNamedLVal *callee; ASTNodeList<ASTExpr*> args; };
struct ASTFunCallExpr:ASTExpr { ASTFunCall *call; };
static inline const char *ChannelSuffix(const Type &type)
{
    unsigned mask=type.flags&0x3c00;
    if(mask==0x3c00) return "";
    MLTempString suffix(mask?".":"");
    suffix+=MLTempString(type.flags&0x400?"x":"");
    suffix+=MLTempString(type.flags&0x800?"y":"");
    suffix+=MLTempString(type.flags&0x1000?"z":"");
    suffix+=MLTempString(type.flags&0x2000?"w":"");
    return suffix.text;
}
static inline __attribute__((always_inline)) std::ostream &operator<<(std::ostream &out,Type type)
{
    static const char *tn[]={"error","int","bool","float","float4","function","void"};
    bool array=(type.flags>>8)&1; unsigned base=type.flags&~0x3d00u;
    if(array) {
        const char *suffix=ChannelSuffix(type);
        return out << (type.indirect?"const ":"") << tn[base] << "[" << (int)type.component << "]" << suffix;
    }
    const char *suffix=ChannelSuffix(type);
    return out << (type.indirect?"const ":"") << tn[base] << suffix;
}

extern bool error;
extern char *currFileName;
Type Check(ASTExpr *);
Type Check(ASTLValExpr *);
void Check(ASTStmt *);
void Check(ASTDecl *);
template<class T> void Check(ASTNodeList<T> &);
void CheckActualParamList(const ASTNodeList<ASTExpr*> &,const std::vector<Type> &,const MLGameString &);
static inline std::ostream &ErrorPrefix()
{
    error=true;
    std::cout << currFileName;
    return std::cout << "(" << matchStack.Top()->line;
}

static inline __attribute__((always_inline)) Type CheckEqual(const Type &actual,const Type &expected)
{
    if(actual.flags!=expected.flags)
        ErrorPrefix() << "): type '" << actual << "' must be equal to '" << expected << "'" << std::endl;
    return actual;
}
static inline __attribute__((always_inline)) const char *BinaryOperatorName(unsigned op)
{
    const char *names[14]={"+","-","*","/","==","!=",">","<",">=","<=","and","or",0,0};
    return names[op];
}
static inline __attribute__((always_inline)) int BinaryOperatorClass(unsigned op) {
    int classes[14]={0,0,0,0,1,1,1,1,1,1,2,2,0,0};
    return classes[op];
}
static inline __attribute__((always_inline)) void InvalidBinary(unsigned op,const Type &type)
{
    const char *name=BinaryOperatorName(op);
    ErrorPrefix() << "): the operator '" << name << "' is not defined for operands of type '" << type << "'" << std::endl;
}
static inline Type CheckCall(ASTFunCall *call)
{
    Check(call->callee);
    Check(call->args);
    CheckActualParamList(call->args,call->callee->entry->params,call->callee->entry->name);
    return call->callee->entry->type;
}
extern volatile int g_peep2_sink;
extern int g_peep2_fn(int);
void SemantPeephole2PhaseAnchor(int a) {
    int keep = g_peep2_fn(a);
    g_peep2_fn(0);
    g_peep2_sink = keep;
    int v1 = g_peep2_sink, v2 = g_peep2_sink, v3 = g_peep2_sink;
    g_peep2_sink = 0;
    g_peep2_sink = v1; g_peep2_sink = v2; g_peep2_sink = v3;
}
Type Check(ASTExpr *node)
{
    if(node) switch(node->kind) {
    case -1: break;
    case 0: {
        ScopedNode scope(node);
        ASTBinExpr *s=static_cast<ASTBinExpr *>(node);
        Type left=Check(s->left);
        Type right=Check(s->right);
        if(s->op<=1 && (left.flags&0x100) && right.flags==1) {
            s->operandType=left;
            return node->type=left;
        }
        CheckEqual(left,right);
        switch(BinaryOperatorClass(s->op)) {
        case 1:
            if(left.flags&4) if(!(left.flags&0x100)) InvalidBinary(s->op,left);
            s->operandType=left;
            node->type=Type(2);
            node->type.indirect=left.indirect && right.indirect;
            return node->type;
        case 2:
            if((left.flags&0x100) || (right.flags&0x100)) InvalidBinary(s->op,left);
            CheckEqual(left,Type(2));
            s->operandType=Type(2);
            return node->type=Type(2);
        case 0:
            if((left.flags&0x100) || (right.flags&0x100)) InvalidBinary(s->op,left);
            if(left.flags==2) InvalidBinary(s->op,left);
            if(s->op==3 && (left.flags&4))
                ErrorPrefix() << "): the operator '/' is not defined for operands of type 'float4'." << std::endl;
            s->operandType=Type(left,right);
            return node->type=s->operandType;
        }
        break;
    }
    case 1: {
        ScopedNode scope(node);
        ASTUnExpr *s=static_cast<ASTUnExpr *>(node);
        Type operand=Check(s->operand);
        switch(s->op) {
        case 0:
            CheckEqual(operand,Type(2));
            node->type=operand;
            return s->operandType=operand;
        case 1:
            if(operand.flags==2)
                ErrorPrefix() << "): unary '-' is not defined for operands of type '" << operand << "'" << std::endl;
            s->operandType=operand;
            return node->type=operand;
        case 2:
            if(operand.flags-2>1)
                ErrorPrefix() << "): the operator 'int()' is not defined for operands of type '" << operand << "'" << std::endl;
            s->operandType=operand;
            return node->type=Type(1);
        case 4:
            s->operandType=Type(3);
            CheckEqual(operand,Type(3));
            return node->type=Type(4);
        case 3:
            s->operandType=Type(3);
            s->operandType.width=0x400;
            CheckEqual(operand,Type(1));
            return node->type=s->operandType;
        }
        break;
    }
    case 2: {
        ScopedNode scope(node);
        return node->type;
    }
    case 3: {
        ScopedNode scope(node);
        return node->type=Check(static_cast<ASTLValExpr *>(node));
    }
    case 4: {
        ScopedNode scope(node);
        ASTFunCallExpr *s=static_cast<ASTFunCallExpr *>(node);
        CheckCall(s->call);
        return node->type=s->call->callee->entry->returnType;
    }
    }
    return Type(0);
}
