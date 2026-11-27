// Byte-exact lvalue translator at 0x0806c8d0 (1351 bytes).
// Shared statement, expression and module translator context; match-only owner.
// Only Translate(ASTLValExpr*, unsigned, int, const Type*) is selected.
#include "MLGameString.h"
#include <vector>
#include <cstring>
struct Type { unsigned flags,component,width; bool isParameter,indirect,property2,property3; };
struct ASTNode { virtual void apa(); int line; };
struct ASTExpr : ASTNode { int kind; Type type; };
struct SymbolTableEntry {
    Type type,returnType;
    Type GetType() const { return type; }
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

template <class T>
struct ASTNodeList {
    int length;
    int capacity;
    T *entries;

    ASTNodeList() { capacity=0; entries=0; length=0; }
    T &operator[](int i) { return entries[i]; }
    const T &operator[](int i) const { return entries[i]; }
    int Size() const { return length; }
    void Resize(int expanded){Resize(expanded,entries,length);}
    void Resize(int expanded,T *old,int previous) {
        entries=new T[expanded];
        if (old) __builtin_memcpy(entries,old,previous*sizeof(T));
        capacity=expanded;
        length=previous;
    }
    void Add(const T &item) {
        if(length>=capacity) Resize(capacity ? 2*capacity : 16);
        entries[length++]=item;
    }
    ASTNodeList(const ASTNodeList &other) {capacity=0;entries=0;length=0;if(other.capacity) Resize(other.capacity,other.entries,other.length);}
    ASTNodeList &operator=(const ASTNodeList &other) {if(other.capacity) Resize(other.capacity,other.entries,other.length); return *this;}
    ASTNodeList &operator+=(const ASTNodeList &other) {for(int i=0;i<other.length;++i) Add(other.entries[i]); return *this;}

};

struct ASTBinExpr : ASTExpr {
 enum Operator { Add, Sub, Mul, Div, Eq, NEq, Gt, Lt, Gte, Lte, And, Or, BitwiseAnd, BitwiseOr };
 ASTExpr *left,*right; Operator op; Type operandType;
};
struct ASTUnExpr:ASTExpr {ASTExpr *operand; int op; Type operandType; };
struct ASTLiteral:ASTExpr {MLGameString value;};

struct AsmVariable {
    unsigned offset;
    SymbolTableEntry *symbol;
    AsmVariable():offset(0),symbol(0){}
};
struct ASTDecl:ASTNode { int kind; };
struct ASTStmt:ASTNode { int kind; };
struct ASTIfStmt:ASTStmt { ASTExpr *condition; ASTStmt *body,*otherwise; };
struct ASTDoStmt:ASTStmt { ASTExpr *condition; ASTStmt *body; SymbolTableEntry *loop; };
struct ASTForStmt:ASTStmt { ASTDecl *initial; ASTExpr *condition; ASTStmt *step,*body; SymbolTableEntry *loop; };
struct ASTAssignStmt:ASTStmt { ASTLValExpr *left; ASTExpr *right; Type type; };
struct ASTBlockStmt:ASTStmt { ASTNodeList<ASTStmt*> statements; };
struct ASTFunCall { unsigned header[2]; ASTNamedLVal *callee; ASTNodeList<ASTExpr*> args; };
struct ASTCallExpr:ASTExpr {ASTFunCall *call; SymbolTableEntry *entry;};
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
struct Type_Data { virtual void zzzzMakeRTTIWork(); int kind; explicit Type_Data(int k):kind(k){} };
struct UInt_Data : Type_Data { UInt_Data():Type_Data(1){} };
struct Operator_Data { virtual void zzzzMakeRTTIWork(); int kind; explicit Operator_Data(int k):kind(k){} };
struct Add_Data : Operator_Data { Type_Data *type; explicit Add_Data(Type_Data *t):Operator_Data(13),type(t){} };
struct Expr_Data { virtual void zzzzMakeRTTIWork(); int kind; explicit Expr_Data(int k):kind(k){} };
struct BinOp_Data : Expr_Data {
    Operator_Data *op; Expr_Data *left,*right;
    BinOp_Data(Operator_Data *o,Expr_Data *const &a,Expr_Data *const &b):Expr_Data(5),op(o),left(a),right(b){}
};
struct UnOperator_Data {virtual void zzzzMakeRTTIWork();int kind;explicit UnOperator_Data(int k):kind(k){}};
struct Not_Data:UnOperator_Data {Not_Data():UnOperator_Data(4){}};
struct Neg_Data:UnOperator_Data {Type_Data *type;Neg_Data(Type_Data *t):UnOperator_Data(3),type(t){}};
struct IntCast_Data:UnOperator_Data {Type_Data *type;IntCast_Data(Type_Data *t):UnOperator_Data(2),type(t){}};
struct Float4Cast_Data:UnOperator_Data {Float4Cast_Data():UnOperator_Data(1){}};
struct FloatCast_Data:UnOperator_Data {FloatCast_Data():UnOperator_Data(0){}};
struct UnOp_Data:Expr_Data {UnOperator_Data *op;Expr_Data *expr;UnOp_Data(UnOperator_Data *const &o,Expr_Data *e):Expr_Data(4){expr=e;op=o;}};

struct FunCall_Data:Expr_Data {
 MLGameString name; ASTNodeList<Expr_Data*> args; FunCallInfo info;
 FunCall_Data(const MLGameString &n,const ASTNodeList<Expr_Data*> &a,const FunCallInfo &i):Expr_Data(0),name(n),args(a),info(i){}
};
struct Mem_Data : Expr_Data {
    Type_Data *type; Expr_Data *address;
    Mem_Data(Type_Data *const &t,Expr_Data *const &e):Expr_Data(1),type(t),address(e){}
};
struct IndReg_Data : Expr_Data {
    MLGameString name; Type_Data *type; Expr_Data *index;
    IndReg_Data(const MLGameString &n,Type_Data *const &t,Expr_Data *const &e):Expr_Data(2),name(n),type(t),index(e){}
};
struct Reg_Data : Expr_Data {
    MLGameString name; Type_Data *type;
    Reg_Data(const MLGameString &n,Type_Data *const &t):Expr_Data(3),name(n),type(t){}
};
struct ConstLit_Data : Expr_Data {
    MLGameString value;
    ConstLit_Data(const MLGameString &n):Expr_Data(7),value(n){}
};
struct ConstExpr_Data : Expr_Data {
    Type_Data *type; Expr_Data *expr;
    ConstExpr_Data(Type_Data *const &t,Expr_Data *const &e):Expr_Data(6),type(t),expr(e){}
};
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

static inline __attribute__((always_inline)) Stmt_Data *MakeDo(const int &line,Expr_Data *condition,Stmt_Data *body,const MLGameString &label) { return new Do_Data(condition,body,label,line); }
static inline __attribute__((always_inline)) Stmt_Data *MakeFor(const int &line,Stmt_Data *initial,Expr_Data *condition,Stmt_Data *step,Stmt_Data *body,const MLGameString &label) { return new For_Data(initial,condition,step,body,label,line); }
static inline __attribute__((always_inline)) Stmt_Data *MakeIf(const int &line,Expr_Data *condition,Stmt_Data *body,Stmt_Data *otherwise) { return new If_Data(condition,body,otherwise,line); }
static inline __attribute__((always_inline)) Stmt_Data *MakeAssign(const int &line,Expr_Data *left,Expr_Data *right) { return new Assign_Data(left,right,line); }
static inline __attribute__((always_inline)) Stmt_Data *MakeFunCallStmt(const int &line,const MLGameString &name,const ASTNodeList<Expr_Data*> &args,const FunCallInfo &info) { return new FunCallStmt_Data(name,args,info,line); }
static inline __attribute__((always_inline)) Stmt_Data *MakeAsm(const MLGameString &text,const std::vector<AsmVariable> &variables,const int &line) { return new Asm_Data(text,variables,line); }

static inline __attribute__((always_inline)) Stmt_Data *MakeJump(const int &line,const MLGameString &label) { return new Jump_Data(line,label); }
static inline __attribute__((always_inline)) Stmt_Data *MakeReturnSequence(Stmt_Data *const &value,const MLGameString &label,const int &line) { Stmt_Data *jump=new Jump_Data(line,label); return new Seq_Data(value,jump); }

}
struct ASTVarDecl : ASTDecl {
    MLGameString name;
    Type type;
    ASTStmt *initializer;
    SymbolTableEntry *entry;
};
struct ASTArrayVarDecl : ASTVarDecl {};

class InstructionList { public: static MLGameString GenLabel(const char *); static MLGameString GenTmp(const char *); };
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
        return MakeIf(s->line,condition,body,otherwise);
    }
    case 1: {
        ScopedNode scope(node);
        ASTDoStmt *s=static_cast<ASTDoStmt*>(node);
        MLGameString label=InstructionList::GenLabel("DO_END");
        s->loop->registerName=label;
        Expr_Data *condition=Translate(s->condition);
        Stmt_Data *body=Translate(s->body);
        return MakeDo(s->line,condition,body,label);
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
        return MakeFor(s->line,initial,condition,step,body,label);
    }
    case 3: {
        ScopedNode scope(node);
        ASTAssignStmt *s=static_cast<ASTAssignStmt*>(node);
        Expr_Data *left=Translate(s->left,0x3c00,0,0);
        unsigned mask=s->type.flags&0x3c00;
        int width=s->type.width;
        Expr_Data *right=Translate(s->right,mask,width);
        return MakeAssign(s->line,left,right);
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
        return MakeFunCallStmt(s->line,name,args,info);
    }
    case 6: {
        ScopedNode scope(node);
        return Translate(static_cast<ASTDeclStmt*>(node)->decl);
    }
    case 7: {
        ScopedNode scope(node);
        ASTReturnStmt *s=static_cast<ASTReturnStmt*>(node);
        Stmt_Data *value=Translate(s->value);
        if(value) return MakeReturnSequence(value,s->function->registerName,s->line);
        const MLGameString &label=s->function->registerName;
        const int &line=s->line;
        return MakeJump(line,label);
    }
    case 8: {
        ScopedNode scope(node);
        ASTBreakStmt *s=static_cast<ASTBreakStmt*>(node);
        const MLGameString &label=s->loop->registerName;
        const int &line=s->line;
        return MakeJump(line,label);
    }
    case 9: {
        ScopedNode scope(node);
        ASTAsmStmt *s=static_cast<ASTAsmStmt*>(node);
        return MakeAsm(s->text,s->variables,s->line);
    }
    }
    return 0;
}

IR::Type_Data *Translate(const Type &,unsigned,int);
IR::Expr_Data *Translate(ASTExpr *,unsigned,int);
IR::Expr_Data *Translate(ASTLValExpr *,unsigned,int,const Type *);
IR::Operator_Data *Translate(ASTBinExpr::Operator,Type,unsigned,unsigned);
IR::Expr_Data *TranslateConst(const MLGameString &,const Type &);
ASTNodeList<IR::Expr_Data*> Translate(ASTNodeList<ASTExpr*> &);
IR::FunCallInfo TranslateCallInfo(ASTFunCall *);
IR::Expr_Data *Translate(ASTExpr *node,unsigned channels,int width)
{
 using namespace IR;
 if(node) switch(node->kind) {
 case -1: return 0;
 case 0: {
  ScopedNode scope(node);
  ASTBinExpr *n=static_cast<ASTBinExpr*>(node);
  Operator_Data *op=Translate(n->op,n->operandType,channels,width);
  Expr_Data *left=Translate(n->left,channels,width);
  Expr_Data *right=Translate(n->right,channels,width);
  Expr_Data *result=new BinOp_Data(op,left,right);
  if(node->type.indirect) {Type_Data *t=Translate(node->type,channels,width);return new ConstExpr_Data(t,result);}
  return result;
 }
 case 1: {
  ScopedNode scope(node);
  ASTUnExpr *n=static_cast<ASTUnExpr*>(node);
  const int operation=n->op;
  Type type=n->operandType;
  UnOperator_Data *op=0;
  switch(operation) {
  case 1: {Type_Data *t=Translate(type,channels,width);op=new Neg_Data(t);break;}
  case 0: op=new Not_Data;break;
  case 2: {Type_Data *t=Translate(type,channels,width);op=new IntCast_Data(t);break;}
  case 3: op=new FloatCast_Data;break;
  case 4: op=new Float4Cast_Data;break;
  }
  Expr_Data *operand=Translate(n->operand,channels,width);
  Expr_Data *result=new UnOp_Data(op,operand);
  if(node->type.indirect) {Type_Data *t=Translate(node->type,channels,width);return new ConstExpr_Data(t,result);}
  return result;
 }
 case 2: {
  ScopedNode scope(node);
  ASTLiteral *n=static_cast<ASTLiteral*>(node);
  Type_Data *t=Translate(n->type,channels,width);
  Expr_Data *e=TranslateConst(n->value,n->type);
  return new ConstExpr_Data(t,e);
 }
 case 3: {
  ScopedNode scope(node);
  return Translate(static_cast<ASTLValExpr*>(node),channels,width,0);
 }
 case 4: {
  ScopedNode scope(node);
  ASTCallExpr *n=static_cast<ASTCallExpr*>(node);
  MLGameString name(MLTempString("_") + MLTempString(n->call->callee->entry->name.c_str()));
  ASTNodeList<Expr_Data*> args=Translate(n->call->args);
  FunCallInfo info=TranslateCallInfo(n->call);
  return new FunCall_Data(name,args,info);
 }
 }
 return 0;
}



namespace IR {
static inline __attribute__((always_inline)) Expr_Data *MakeReg_Data(const MLGameString & name,Type_Data * t) { return new Reg_Data(name,t); }
static inline __attribute__((always_inline)) Expr_Data *MakeIndReg_Data(const MLGameString & name,Type_Data * t,Expr_Data * index) { return new IndReg_Data(name,t,index); }
}
IR::Expr_Data *Translate(ASTLValExpr *node,unsigned channels,int width,const Type *overrideType)
{
    using namespace IR;
    if (node) {
        int kind = node->lvalKind;
        switch (kind) {
        case 0: {
            ScopedNode scope(node);
            ASTNamedLVal *n=static_cast<ASTNamedLVal *>(node);
            if(n->type.indirect) {
                Type_Data *const &t=Translate(n->type,channels,width);
                MLGameString name(n->entry->registerName.c_str(),false);
                Expr_Data *lit=new ConstLit_Data(name);
                return new ConstExpr_Data(t,lit);
            }
            MLGameString name(MLTempString("%s",n->entry->registerName.c_str()));
            return MakeReg_Data(name,Translate(overrideType ? *overrideType : n->type,channels,width));
        }

        case 1: {
            ScopedNode scope(node);
            ASTIndexedLVal *n=static_cast<ASTIndexedLVal *>(node);
            if(!n->type.component) {
                Type_Data *const &t=Translate(overrideType ? *overrideType : n->type,channels,width);
                Type_Data *integer=new UInt_Data;
                Operator_Data *op=new Add_Data(integer);
                Expr_Data *left=Translate(n->base,0x3c00,0,0);
                Expr_Data *right=Translate(n->index,0x3c00,0);
                Expr_Data *address=new BinOp_Data(op,left,right);
                return new Mem_Data(t,address);
            }
            const MLGameString &name=static_cast<ASTNamedLVal *>(n->base)->entry->registerName;
            Type_Data *const &t=Translate(overrideType ? *overrideType : n->type,channels,width);
            return MakeIndReg_Data(name,t,Translate(n->index,0x3c00,0));
        }

        case 2: {
            ScopedNode scope(node);
            ASTMemberLVal *n=static_cast<ASTMemberLVal *>(node);
            return Translate(n->base,n->type.flags & 0x3c00,n->type.width,&n->type);
        }

        case -1:
        default:
            break;
        }
    }
    return 0;
}

struct ASTModule {
    unsigned header[2];
    ASTNodeList<MLGameString> imports;
    ASTNodeList<ASTVarDecl *> variables;
    ASTNodeList<ASTDecl *> declarations;
};

namespace IR {
struct Fragment_Data;
struct Data {
    virtual void zzzzMakeRTTIWork();
    int kind;
    Data() : kind(0) {}
};
struct Module_Data : Data {
    virtual void zzzzMakeRTTIWork();
    Module_Data() : Data() {}
};
struct OrdModule_Data : Module_Data {
    ASTNodeList<Fragment_Data *> fragments;
    virtual void zzzzMakeRTTIWork();
    explicit OrdModule_Data(const ASTNodeList<Fragment_Data *> &items)
        : Module_Data() { fragments=items; }
};
}

template <class T>
ASTNodeList<IR::Fragment_Data *> TranslateFragList(ASTNodeList<T> &list);

IR::Module_Data *Translate_Translate(ASTModule *module) {
    ASTNodeList<IR::Fragment_Data *> fragments=TranslateFragList(module->imports);
    fragments+=TranslateFragList(module->variables);
    fragments+=TranslateFragList(module->declarations);
    return new IR::OrdModule_Data(fragments);
}
