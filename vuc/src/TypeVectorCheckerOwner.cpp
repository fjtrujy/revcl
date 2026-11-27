// Historical match-only semantic checker owner of the byte-exact Type vector
// insertion (0x0804ee10). The checker bodies and ABI remain provisional.
// Do not link this overlapping owner into the portable library.
#include "MLGameString.h"
#include <vector>
#include <cstring>
#include <iostream>
struct Type { unsigned flags,component,width; bool isParameter,indirect,property2,property3; Type() {} Type(unsigned k):flags(k),component(0),width(0),isParameter(false),indirect(false),property2(false),property3(false) {} Type(unsigned f,unsigned c,unsigned w,bool p,bool i,bool q,bool r):flags(f),component(c),width(w),isParameter(p),indirect(i),property2(q),property3(r) {} void Merge(const Type &,const Type &); bool IsAssignable(const Type &,bool) const; };
struct ASTNode { virtual void apa(); int line; };
struct ASTExpr : ASTNode { int kind; Type type; };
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
struct AsmVariable {
    unsigned offset;
    SymbolTableEntry *symbol;
    AsmVariable():offset(0),symbol(0){}
};
struct ASTDecl;
struct ASTStmt:ASTNode { int kind; };
struct ASTIfStmt:ASTStmt { ASTExpr *condition; ASTStmt *body,*otherwise; };
struct ASTDoStmt:ASTStmt { ASTExpr *condition; ASTStmt *body; SymbolTableEntry *loop; };
struct ASTForStmt:ASTStmt { ASTDecl *initial; ASTExpr *condition; ASTStmt *step,*body; SymbolTableEntry *loop; };
struct ASTAssignStmt:ASTStmt { ASTLValExpr *left; ASTExpr *right; Type type; bool allowConstant; };
struct ASTBlockStmt:ASTStmt { ASTNodeList<ASTStmt*> statements; };
struct ASTFunCall { unsigned header[2]; ASTNamedLVal *callee; ASTNodeList<ASTExpr*> args; };
struct ASTCallStmt:ASTStmt { ASTFunCall *call; };
struct ASTDeclStmt:ASTStmt { ASTDecl *decl; };
struct ASTReturnStmt:ASTStmt { ASTStmt *value; SymbolTableEntry *function; };
struct ASTBreakStmt:ASTStmt { SymbolTableEntry *loop; };
struct ASTAsmStmt:ASTStmt { MLGameString text; std::vector<AsmVariable> variables; };
struct ASTDecl : ASTNode { int kind; };
struct ASTVarDecl : ASTDecl {
    MLGameString name;
    Type type;
    ASTStmt *initializer;
    SymbolTableEntry *entry;
};
struct ASTArrayDecl : ASTVarDecl {};
struct ASTFuncDecl : ASTDecl {
    MLGameString name;
    ASTNodeList<ASTVarDecl*> parameters;
    SymbolTableEntry *entry,*result;
};
struct ASTFunctionDecl : ASTDecl {
    ASTFuncDecl *signature;
    ASTStmt *body;
    Type returnType;
};

struct ASTBinExpr:ASTExpr { ASTExpr *left,*right; unsigned op; Type operandType; };
struct ASTUnExpr:ASTExpr { ASTExpr *operand; unsigned op; Type operandType; };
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
    unsigned base=type.flags&~0x3d00u;
    if(type.flags&0x100) {
        const char *suffix=ChannelSuffix(type);
        out << (type.indirect?"const ":"") << tn[base] << "[" << (int)type.component << "]" << suffix;
        return out;
    }
    const char *suffix=ChannelSuffix(type);
    out << (type.indirect?"const ":"") << tn[base] << suffix;
    return out;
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
    return std::cout << "(" << matchStack.entries[matchStack.length-1]->line;
}
inline void Type::Merge(const Type &left,const Type &right) {
    unsigned f=left.flags;
    if ((f&~0x3c00u)==(right.flags&~0x3c00u)) f &= right.flags;
    flags=f;
    component=0;
    isParameter=false;
    indirect=left.indirect && right.indirect;
    property2=left.property2 || right.property2;
    width=left.width;
    property3=left.property3 || right.property3;
}
static inline Type Check(ASTFunCall *call)
{
    Check(call->callee);
    Check(call->args);
    CheckActualParamList(call->args,call->callee->entry->params,call->callee->entry->name);
    return call->callee->entry->type;
}
static inline Type CheckEqual(const Type &actual,const Type &expected)
{
    if(actual.flags!=expected.flags)
        ErrorPrefix() << "): type '" << actual << "' must be equal to '" << expected << "'" << std::endl;
    return actual;
}
void Check(ASTStmt *node)
{
    if (!node) return;
    switch(node->kind) {
    case -1: return;
    case 0: {
        ScopedNode scope(node);
        ASTIfStmt *s=static_cast<ASTIfStmt*>(node);
        Check(s->condition);
        Check(s->body);
        if(s->otherwise) Check(s->otherwise);
        break;
    }
    case 1: {
        ScopedNode scope(node);
        ASTDoStmt *s=static_cast<ASTDoStmt*>(node);
        Check(s->condition);
        Check(s->body);
        break;
    }
    case 2: {
        ScopedNode scope(node);
        ASTForStmt *s=static_cast<ASTForStmt*>(node);
        Check(s->initial);
        Check(s->condition);
        Check(s->step);
        Check(s->body);
        break;
    }
    case 3: {
        ScopedNode scope(node);
        ASTAssignStmt *s=static_cast<ASTAssignStmt*>(node);
        Type result; Type left=Check(s->left);
        Type right=Check(s->right);
        if (!left.IsAssignable(right,s->allowConstant))
            ErrorPrefix() << "): variables of type '" << left << "' cannot be assigned the value of '" << right << "'" << std::endl;
        result.Merge(left,right); s->type=result;
        break;
    }
    case 4: {
        ScopedNode scope(node);
        Check(static_cast<ASTBlockStmt*>(node)->statements);
        break;
    }
    case 5: {
        ScopedNode scope(node);
        ASTFunCall *call=static_cast<ASTCallStmt*>(node)->call;
        CheckEqual(Check(call),Type(5));
        break;
    }
    case 6: {
        ScopedNode scope(node);
        Check(static_cast<ASTDeclStmt*>(node)->decl);
        break;
    }
    case 7: {
        ScopedNode scope(node);
        Check(static_cast<ASTReturnStmt*>(node)->value);
        break;
    }
    case 8: {
        ScopedNode scope(node);
        break;
    }
    }
}

static inline void AddFormalTypes(ASTFuncDecl *decl)
{
    ASTNodeList<ASTVarDecl *> &parameters=decl->parameters;
    std::vector<Type> &params=decl->entry->params;
    for (int i=0;i<parameters.length;++i)
        params.push_back(parameters.entries[i]->entry->type);
}

void Check(ASTDecl *node)
{
    if (!node) return;
    switch(node->kind) {
    case -1: return;
    case 0: {
        ScopedNode scope(node);
        ASTVarDecl *decl=static_cast<ASTVarDecl *>(node);
        if (__builtin_expect((decl->type.flags&3)==3,1)) decl->type.width=0x400;
        decl->entry->type=decl->type;
        if (decl->initializer) Check(decl->initializer);
        break;
    }
    case 1: {
        ScopedNode scope(node);
        ASTArrayDecl *decl=static_cast<ASTArrayDecl *>(node);
        decl->entry->type=decl->type;
        if (decl->initializer) Check(decl->initializer);
        break;
    }
    case 2: {
        ScopedNode scope(node);
        ASTFuncDecl *decl=static_cast<ASTFuncDecl *>(node);
        decl->entry->type=Type(5);
        ASTNodeList<ASTVarDecl *> &parameters=decl->parameters;
        Check(parameters);
        for (int i=0;i<parameters.length;++i)
            parameters.entries[i]->entry->type.isParameter=true;
        AddFormalTypes(decl);
        break;
    }
    case 3:
    {
        ScopedNode scope(node);
        ASTFunctionDecl *decl=static_cast<ASTFunctionDecl *>(node);
        Check(decl->signature);
        decl->signature->entry->type=Type(5);
        decl->signature->entry->returnType=decl->returnType;
        decl->signature->result->type=decl->returnType;
        decl->signature->result->type.isParameter=true;
        Check(decl->body);
    }
        return;
    }
}

template<class T> inline T Min(T a,T b) {return a>b?b:a;}
void CheckActualParamList(const ASTNodeList<ASTExpr*> &args,const std::vector<Type> &params,const MLGameString &name)
{
    if(args.length>(int)params.size())
        ErrorPrefix() << "): Too many actual parameters(" << args.length << ") to function " << name.c_str() << " wants (" << params.size() << ")" << std::endl;
    else if(args.length<(int)params.size())
        ErrorPrefix() << "): Too few actual parameters(" << args.length << ") to function " << name.c_str() << " wants (" << params.size() << ")" << std::endl;
    for(int i=0;i<Min((int)params.size(),args.length);++i) {
        Type actual;
        const Type &expected=params[i];
        if((actual=Check(args.entries[i])).flags!=expected.flags)
            ErrorPrefix() << "): type '" << actual << "' must be equal to '" << expected << "'" << std::endl;
    }
}

static inline __attribute__((always_inline)) void CheckExprEqual(const Type &actual,const Type &expected)
{
    if(actual.flags!=expected.flags)
        ErrorPrefix() << "): type '" << actual << "' must be equal to '" << expected << "'" << std::endl;
}
static inline __attribute__((always_inline)) const char *BinaryOperatorName(unsigned op)
{
    const char *names[14]={"+","-","*","/","==","!=",">","<",">=","<=","and","or",0,0};
    return names[op];
}
static inline __attribute__((always_inline)) void InvalidBinary(unsigned op,const Type &type)
{
    const char *name=BinaryOperatorName(op);
    ErrorPrefix() << "): the operator '" << name << "' is not defined for operands of type '" << type << "'" << std::endl;
}
static inline Type MergeType(const Type &left,const Type &right)
{
    unsigned flags=left.flags;
    if ((flags&~0x3c00u)==(right.flags&~0x3c00u)) flags &= right.flags;
    Type result; result.Merge(left,right); return result;
}
static inline Type CheckCall(ASTFunCall *call)
{
    Check(call->callee);
    Check(call->args);
    CheckActualParamList(call->args,call->callee->entry->params,call->callee->entry->name);
    return call->callee->entry->returnType;
}
Type Check(ASTExpr *node)
{
    if(node) switch(node->kind) {
    case -1: return Type(0);
    case 0: {
        ScopedNode scope(node);
        ASTBinExpr *s=static_cast<ASTBinExpr *>(node);
        Type left=Check(s->left);
        Type right=Check(s->right);
        if(s->op<=1 && (left.flags&0x100) && right.flags==1) {
            s->operandType=left;
            return node->type=left;
        }
        CheckExprEqual(left,right);
        Type result=left;
        int classes[14]={0,0,0,0,1,1,1,1,1,1,2,2,0,0};
        switch(classes[s->op]) {
        case 0:
            if((left.flags&0x100) || (right.flags&0x100)) InvalidBinary(s->op,left);
            if(left.flags==2) InvalidBinary(s->op,left);
            if(s->op==3 && (left.flags&4))
                ErrorPrefix() << "): the operator '/' is not defined for operands of type 'float4'." << std::endl;
            s->operandType=MergeType(left,right);
            return node->type=s->operandType;
        case 1:
            if((left.flags&4) && !(left.flags&0x100)) InvalidBinary(s->op,left);
            s->operandType=left;
            node->type=Type(2);
            node->type.indirect=left.indirect && right.indirect;
            return node->type;
        case 2:
            if((left.flags&0x100) || (right.flags&0x100)) InvalidBinary(s->op,left);
            CheckExprEqual(left,Type(2));
            s->operandType=Type(2);
            return node->type=Type(2);
        }
        return Type(0);
    }
    case 1: {
        ScopedNode scope(node);
        ASTUnExpr *s=static_cast<ASTUnExpr *>(node);
        Type operand=Check(s->operand);
        switch(s->op) {
        case 0:
            CheckExprEqual(operand,Type(2));
            s->operandType=operand;
            return node->type=operand;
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
        case 3:
            s->operandType=Type(3);
            s->operandType.width=0x400;
            CheckExprEqual(operand,Type(1));
            return node->type=s->operandType;
        case 4:
            s->operandType=Type(3);
            CheckExprEqual(operand,Type(3));
            return node->type=Type(0x3c04);
        }
        return Type(0);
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
        return node->type=CheckCall(static_cast<ASTFunCallExpr *>(node)->call);
    }
    }
    return Type(0);
}
