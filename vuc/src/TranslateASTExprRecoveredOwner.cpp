// Byte-exact Translate(ASTExpr*, unsigned, int) at 0x0806bf00.
// Historical match-only owner; overlapping IR layouts remain provisional.
#include "MLGameString.h"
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
struct ASTBinExpr : ASTExpr {
 enum Operator { Add, Sub, Mul, Div, Eq, NEq, Gt, Lt, Gte, Lte, And, Or, BitwiseAnd, BitwiseOr };
 ASTExpr *left,*right; Operator op; Type operandType;
};
struct ASTUnExpr:ASTExpr {ASTExpr *operand; int op; Type operandType; };
struct ASTLiteral:ASTExpr {MLGameString value;};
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

struct ASTFunCall {unsigned header[2];ASTNamedLVal *callee;ASTNodeList<ASTExpr*> args;};
struct ASTCallExpr:ASTExpr {ASTFunCall *call; SymbolTableEntry *entry;};
namespace IR {
struct Type_Data { virtual void zzzzMakeRTTIWork(); int kind; explicit Type_Data(int k):kind(k){} };
struct UInt_Data : Type_Data { UInt_Data():Type_Data(1){} };
struct Operator_Data { virtual void zzzzMakeRTTIWork(); int kind; explicit Operator_Data(int k):kind(k){} };
struct Add_Data : Operator_Data { Type_Data *type; explicit Add_Data(Type_Data *t):Operator_Data(13),type(t){} };
struct Expr_Data { virtual void zzzzMakeRTTIWork(); int kind; explicit Expr_Data(int k):kind(k){} Expr_Data(){} };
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
struct UnOp_Data:Expr_Data {UnOperator_Data *op;Expr_Data *expr;UnOp_Data(UnOperator_Data *const &o,Expr_Data *e):Expr_Data(4),op(o),expr(e){}};
struct FunCallInfo {bool registerReturn; ASTNodeList<unsigned char> format; ASTNodeList<unsigned> parameterFlags;};
struct FunCall_Data:Expr_Data {
 MLGameString name; ASTNodeList<Expr_Data*> args; FunCallInfo info;
 FunCall_Data(const MLGameString &n,const ASTNodeList<Expr_Data*> &a,const FunCallInfo &i):Expr_Data(0),name(n),args(a),info(i){}
};
struct Mem_Data : Expr_Data {
    Type_Data *type; Expr_Data *address;
    Mem_Data(Type_Data *t,Expr_Data *e):Expr_Data(1),type(t),address(e){}
};
struct IndReg_Data : Expr_Data {
    MLGameString name; Type_Data *type; Expr_Data *index;
    IndReg_Data(const MLGameString &n,Type_Data *t,Expr_Data *e):Expr_Data(2),name(n),type(t),index(e){}
};
struct Reg_Data : Expr_Data {
    MLGameString name; Type_Data *type;
    Reg_Data(const MLGameString &n,Type_Data *t):Expr_Data(3),name(n),type(t){}
};
struct ConstLit_Data : Expr_Data {
    MLGameString value;
    ConstLit_Data(const MLGameString &n):Expr_Data(7),value(n){}
};
struct ConstExpr_Data : Expr_Data {
    Type_Data *type; Expr_Data *expr;
    ConstExpr_Data(Type_Data *t,Expr_Data *e):Expr_Data(6),type(t),expr(e){}
};
}
IR::Type_Data *Translate(const Type &,unsigned,int);
IR::Expr_Data *Translate(ASTExpr *,unsigned,int);
IR::Expr_Data *Translate(ASTLValExpr *,unsigned,int,const Type *);
IR::Operator_Data *Translate(ASTBinExpr::Operator,Type,unsigned,unsigned);
IR::Expr_Data *TranslateConst(const MLGameString &,const Type &);
ASTNodeList<IR::Expr_Data*> Translate(ASTNodeList<ASTExpr*> &);
IR::FunCallInfo TranslateCallInfo(ASTFunCall *);
static inline __attribute__((always_inline)) IR::UnOperator_Data *
TranslateUnary(int operation, Type type, unsigned channels, int width)
{
    using namespace IR;
    switch (operation) {
    case 1: { Type_Data *t=Translate(type,channels,width); return new Neg_Data(t); }
    case 0: return new Not_Data;
    case 2: { Type_Data *t=Translate(type,channels,width); return new IntCast_Data(t); }
    case 3: return new FloatCast_Data;
    case 4: return new Float4Cast_Data;
    }
    return 0;
}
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
  UnOperator_Data *op=TranslateUnary(n->op,n->operandType,channels,width);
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
