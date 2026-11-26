// Protected provisional statement translator: original extent and all switch destinations.
#include "../src/MLGameString.h"
#include <vector>
#include <cstring>
struct Type { unsigned flags,component,width; bool isParameter,indirect,property2,property3; };
struct ASTNode { virtual void apa(); int line; };
struct ASTExpr : ASTNode { int kind; Type type; };
struct SymbolTableEntry {
    Type type,returnType;
    MLGameString name;
    unsigned fields[3];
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
    ASTNodeList(const ASTNodeList &other) __attribute__((always_inline));
};
template<class T> inline ASTNodeList<T>::ASTNodeList(const ASTNodeList<T> &other):length(0),capacity(0),entries(0) {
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
struct ASTAssignStmt:ASTStmt { ASTLValExpr *left; ASTExpr *right; Type type; };
struct ASTBlockStmt:ASTStmt { ASTNodeList<ASTStmt*> statements; };
struct ASTFunCall { unsigned header[2]; ASTNamedLVal *callee; ASTNodeList<ASTExpr*> args; };
struct ASTCallStmt:ASTStmt { ASTFunCall *call; };
struct ASTDeclStmt:ASTStmt { ASTDecl *decl; };
struct ASTReturnStmt:ASTStmt { ASTStmt *value; SymbolTableEntry *function; };
struct ASTBreakStmt:ASTStmt { SymbolTableEntry *loop; };
struct ASTAsmStmt:ASTStmt { MLGameString text; std::vector<AsmVariable> variables; };
namespace IR {
struct Expr_Data;
struct Stmt_Data {
    virtual void zzzzMakeRTTIWork();
    int kind;
    explicit Stmt_Data(int k):kind(k){}
};
struct If_Data:Stmt_Data {
    Expr_Data *condition; Stmt_Data *body,*otherwise; int line;
    If_Data(Expr_Data *c,Stmt_Data *b,Stmt_Data *o,const int &l):Stmt_Data(7),condition(c),body(b),otherwise(o),line(l){}
};
struct Do_Data:Stmt_Data {
    Expr_Data *condition; Stmt_Data *body; MLGameString exit; int line;
    Do_Data(Expr_Data *c,Stmt_Data *b,const MLGameString &e,const int &l):Stmt_Data(6),condition(c),body(b),exit(e),line(l){}
};
struct For_Data:Stmt_Data {
    Stmt_Data *initial; Expr_Data *condition; Stmt_Data *step,*body; MLGameString exit; int line;
    For_Data(Stmt_Data *i,Expr_Data *c,Stmt_Data *s,Stmt_Data *b,const MLGameString &e,const int &l):
        Stmt_Data(5),initial(i),condition(c),step(s),body(b),exit(e),line(l){}
};
struct Assign_Data:Stmt_Data {
    Expr_Data *left,*right; int line;
    Assign_Data(Expr_Data *a,Expr_Data *b,const int &l):Stmt_Data(4),left(a),right(b),line(l){}
};
struct FunCallInfo {bool registerReturn; ASTNodeList<unsigned char> format; ASTNodeList<unsigned> parameterFlags;};
struct FunCallStmt_Data:Stmt_Data {
    MLGameString name; ASTNodeList<Expr_Data*> args; FunCallInfo info; int line;
    FunCallStmt_Data(const MLGameString &n,const ASTNodeList<Expr_Data*> &a,const FunCallInfo &i,const int &l):
        Stmt_Data(3),name(n),args(a),info(i),line(l){}
};
struct Jump_Data:Stmt_Data {
    MLGameString label; int line;
    Jump_Data(const int &l,const MLGameString &n):Stmt_Data(2),label(n),line(l){}
};
struct Seq_Data:Stmt_Data {
    Stmt_Data *first,*second;
    Seq_Data(Stmt_Data *const &a,Stmt_Data *const &b):Stmt_Data(1),first(a),second(b){}
};
struct Asm_Data:Stmt_Data {
    MLGameString text; std::vector<AsmVariable> variables; int line;
    Asm_Data(const MLGameString &t,const std::vector<AsmVariable> &v,const int &l):
        Stmt_Data(0),text(t),variables(v),line(l){}
};

static inline __attribute__((always_inline)) Stmt_Data *MakeDo(const ASTNode &node,Expr_Data *condition,Stmt_Data *body,const MLGameString &label) { return new Do_Data(condition,body,label,node.line); }
static inline __attribute__((always_inline)) Stmt_Data *MakeFor(const ASTNode &node,Stmt_Data *initial,Expr_Data *condition,Stmt_Data *step,Stmt_Data *body,const MLGameString &label) { return new For_Data(initial,condition,step,body,label,node.line); }
static inline __attribute__((always_inline)) Stmt_Data *MakeIf(const ASTNode &node,Expr_Data *condition,Stmt_Data *body,Stmt_Data *otherwise) { return new If_Data(condition,body,otherwise,node.line); }
static inline __attribute__((always_inline)) Stmt_Data *MakeAssign(const ASTNode &node,Expr_Data *left,Expr_Data *right) { return new Assign_Data(left,right,node.line); }
static inline __attribute__((always_inline)) Stmt_Data *MakeFunCallStmt(const ASTNode &node,const MLGameString &name,const ASTNodeList<Expr_Data*> &args,const FunCallInfo &info) { return new FunCallStmt_Data(name,args,info,node.line); }
static inline __attribute__((always_inline)) Stmt_Data *MakeAsm(const ASTNode &node,const MLGameString &text,const std::vector<AsmVariable> &variables) { return new Asm_Data(text,variables,node.line); }

static inline __attribute__((always_inline)) Stmt_Data *MakeJump(const int &line,const MLGameString &label) { return new Jump_Data(line,label); }
}
class InstructionList { public: static MLGameString GenLabel(const char *); };
IR::Stmt_Data *Translate(ASTStmt *);
IR::Stmt_Data *Translate(ASTDecl *);
IR::Stmt_Data *Translate(ASTNodeList<ASTStmt*> &);
IR::Expr_Data *Translate(ASTExpr *,unsigned=0x3c00,int=0);
IR::Expr_Data *Translate(ASTLValExpr *,unsigned,int,const Type *);
ASTNodeList<IR::Expr_Data*> Translate(ASTNodeList<ASTExpr*> &);
IR::FunCallInfo TranslateCallInfo(ASTFunCall *);
IR::Stmt_Data *Translate(ASTStmt *node)
{
    using namespace IR;
    if (node) switch (node->kind) {
    case -1: return 0;
    case 0: {
        ScopedNode scope(node);
        ASTIfStmt *s=static_cast<ASTIfStmt*>(node);
        Expr_Data *condition=Translate(s->condition);
        Stmt_Data *body=Translate(s->body);
        Stmt_Data *otherwise=Translate(s->otherwise);
        return MakeIf(*s,condition,body,otherwise);
    }
    case 1: {
        ScopedNode scope(node);
        ASTDoStmt *s=static_cast<ASTDoStmt*>(node);
        MLGameString label=InstructionList::GenLabel("DO_END");
        s->loop->registerName=label;
        Expr_Data *condition=Translate(s->condition);
        Stmt_Data *body=Translate(s->body);
        return MakeDo(*s,condition,body,label);
    }
    case 2: {
        ScopedNode scope(node);
        ASTForStmt *s=static_cast<ASTForStmt*>(node);
        MLGameString label=InstructionList::GenLabel("FOR_END");
        s->loop->registerName=label;
        Stmt_Data *initial=Translate(s->initial);
        Expr_Data *condition=Translate(s->condition);
        Stmt_Data *step=Translate(s->step);
        Stmt_Data *body=Translate(s->body);
        return MakeFor(*s,initial,condition,step,body,label);
    }
    case 3: {
        ScopedNode scope(node);
        ASTAssignStmt *s=static_cast<ASTAssignStmt*>(node);
        Expr_Data *left=Translate(s->left,0x3c00,0,0);
        Expr_Data *right=Translate(s->right,s->type.flags&0x3c00,s->type.width);
        return MakeAssign(*s,left,right);
    }
    case 4: {
        ScopedNode scope(node);
        return Translate(static_cast<ASTBlockStmt*>(node)->statements);
    }
    case 5: {
        ScopedNode scope(node);
        ASTCallStmt *s=static_cast<ASTCallStmt*>(node);
        MLGameString name(MLTempString("_")+MLTempString(s->call->callee->entry->name.c_str()));
        ASTNodeList<Expr_Data*> args=Translate(s->call->args);
        FunCallInfo info=TranslateCallInfo(s->call);
        return MakeFunCallStmt(*s,name,args,info);
    }
    case 6: {
        ScopedNode scope(node);
        return Translate(static_cast<ASTDeclStmt*>(node)->decl);
    }
    case 7: {
        ScopedNode scope(node);
        ASTReturnStmt *s=static_cast<ASTReturnStmt*>(node);
        Stmt_Data *value=Translate(s->value);
        if(value) { Stmt_Data *jump=MakeJump(s->line,s->function->registerName); return new Seq_Data(value,jump); }
        return MakeJump(s->line,s->function->registerName);
    }
    case 8: {
        ScopedNode scope(node);
        ASTBreakStmt *s=static_cast<ASTBreakStmt*>(node);
        return MakeJump(s->line,s->loop->registerName);
    }
    case 9: {
        ScopedNode scope(node);
        ASTAsmStmt *s=static_cast<ASTAsmStmt*>(node);
        return MakeAsm(*s,s->text,s->variables);
    }
    }
    return 0;
}
