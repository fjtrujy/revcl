// Provisional semantic statement checker recovered from 0x08062470.
#include "../src/MLGameString.h"
#include <vector>
#include <cstring>
#include <iostream>
struct Type { unsigned flags,component,width; bool isParameter,indirect,property2,property3; Type(unsigned k=0):flags(k),component(0),width(0),isParameter(false),indirect(false),property2(false),property3(false) {} bool IsAssignable(const Type &,bool) const; };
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
inline __attribute__((always_inline)) std::ostream &operator<<(std::ostream &out,Type type)
{
    static const char *tn[]={"error","int","bool","float","float4","function","void"};
    unsigned base=type.flags&~0x3d00u;
    if(type.flags&0x100) {
        const char *channels="";
        if((type.flags&0x3c00)!=0x3c00) {
            MLTempString suffix(type.flags&0x3c00?".":"");
            suffix+=MLTempString(type.flags&0x400?"x":"");
            suffix+=MLTempString(type.flags&0x800?"y":"");
            suffix+=MLTempString(type.flags&0x1000?"z":"");
            suffix+=MLTempString(type.flags&0x2000?"w":"");
            channels=suffix.text;
        }
        return out << (type.indirect?"const ":"") << tn[base] << "[" << (int)type.component << "]" << channels;
    } else {
        const char *channels="";
        if((type.flags&0x3c00)!=0x3c00) {
            MLTempString suffix(type.flags&0x3c00?".":"");
            suffix+=MLTempString(type.flags&0x400?"x":"");
            suffix+=MLTempString(type.flags&0x800?"y":"");
            suffix+=MLTempString(type.flags&0x1000?"z":"");
            suffix+=MLTempString(type.flags&0x2000?"w":"");
            channels=suffix.text;
        }
        return out << (type.indirect?"const ":"") << tn[base] << channels;
    }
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
static inline Type AssignmentType(const Type &left,const Type &right)
{
    Type result;
    if ((left.flags&~0x3c00u)==(right.flags&~0x3c00u))
        result.flags=left.flags&right.flags;
    else result.flags=left.flags;
    result.component=0;
    result.isParameter=false;
    result.indirect=left.indirect && right.indirect;
    result.property2=left.property2 || right.property2;
    result.width=left.width;
    result.property3=left.property3 || right.property3;
    return result;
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
        Type left=Check(s->left);
        Type right=Check(s->right);
        if (left.IsAssignable(right,s->allowConstant))
            s->type=AssignmentType(left,right);
        else
            ErrorPrefix() << "): variables of type '" << left << "' cannot be assigned the value of '" << right << "'" << std::endl;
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
