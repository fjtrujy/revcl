// Provisional reconstruction of Translate(ASTLValExpr*, unsigned,int,const Type*).
#include "../src/MLGameString.h"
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
namespace IR {
struct Type_Data { virtual void zzzzMakeRTTIWork(); int kind; explicit Type_Data(int k):kind(k){} };
struct UInt_Data : Type_Data { UInt_Data():Type_Data(1){} };
struct Operator_Data { virtual void zzzzMakeRTTIWork(); int kind; explicit Operator_Data(int k):kind(k){} };
struct Add_Data : Operator_Data { Type_Data *type; explicit Add_Data(Type_Data *t):Operator_Data(13),type(t){} };
struct Expr_Data { virtual void zzzzMakeRTTIWork(); int kind; explicit Expr_Data(int k):kind(k){} };
struct BinOp_Data : Expr_Data {
    Operator_Data *op; Expr_Data *left,*right;
    BinOp_Data(Operator_Data *o,Expr_Data *const &a,Expr_Data *const &b):Expr_Data(5),op(o),left(a),right(b){}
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
IR::Expr_Data *Translate(ASTLValExpr *node,unsigned channels,int width,const Type *overrideType)
{
    using namespace IR;
    if(node) {
    if (node->lvalKind==0) {
        ScopedNode scope(node);
        ASTNamedLVal *n=static_cast<ASTNamedLVal *>(node);
        if(n->type.indirect) {
            Type_Data *t=Translate(n->type,channels,width);
            MLGameString name(n->entry->registerName.c_str(),false);
            Expr_Data *lit=new ConstLit_Data(name);
            return new ConstExpr_Data(t,lit);
        }
        MLGameString name(MLTempString("%s",n->entry->registerName.c_str()));
        Type_Data *t=Translate(overrideType ? *overrideType : n->type,channels,width);
        return new Reg_Data(name,t);
    }
    else if (node->lvalKind==1) {
        ScopedNode scope(node);
        ASTIndexedLVal *n=static_cast<ASTIndexedLVal *>(node);
        if(!n->type.component) {
            Type_Data *t=Translate(overrideType ? *overrideType : n->type,channels,width);
            Type_Data *integer=new UInt_Data;
            Operator_Data *op=new Add_Data(integer);
            Expr_Data *left=Translate(n->base,0x3c00,0,0);
            Expr_Data *right=Translate(n->index,0x3c00,0);
            Expr_Data *address=new BinOp_Data(op,left,right);
            return new Mem_Data(t,address);
        }
        const MLGameString &name=static_cast<ASTNamedLVal *>(n->base)->entry->registerName;
        Type_Data *t=Translate(overrideType ? *overrideType : n->type,channels,width);
        Expr_Data *index=Translate(n->index,0x3c00,0);
        return new IndReg_Data(name,t,index);
    }
    else if (node->lvalKind==2) {
        ScopedNode scope(node);
        ASTMemberLVal *n=static_cast<ASTMemberLVal *>(node);
        return Translate(n->base,n->type.flags & 0x3c00,n->type.width,&n->type);
    }
    }
    return 0;
}
