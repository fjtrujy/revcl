// Provisional declaration fragment translation from original 0x0806d2c0.
#include "../src/MLGameString.h"
struct Type {unsigned flags,component,width;bool indirect,property1,property2,property3;};
struct ASTNode {virtual void apa();int line;};
struct ASTDecl:ASTNode {int kind;};
struct ASTStmt;
struct SymbolTableEntry {Type type,returnType;MLGameString name;unsigned fields[3];MLGameString registerName;};
struct ASTVarDecl:ASTDecl {unsigned reserved;Type type;ASTStmt *initializer;SymbolTableEntry *entry;};
struct ASTLValExpr {unsigned fields[7];MLGameString value;};
struct ASTAssignment {unsigned fields[4];ASTLValExpr *value;};
template<class T> struct ASTNodeList {
 int length,capacity;T *entries;
 T &operator[](int i){return entries[i];}
 const T &operator[](int i)const{return entries[i];}
 int Size()const{return length;}
 ASTNodeList():length(0),capacity(0),entries(0){}
 void Resize(int expanded) {int previous=length;T *old=entries;entries=reinterpret_cast<T *>(new char[expanded*sizeof(T)]);if(old) __builtin_memcpy(entries,old,previous*sizeof(T));capacity=expanded;length=previous;}
 void Add(const T &item) {if(length>=capacity) Resize(capacity?2*capacity:16);entries[length++]=item;}
 ASTNodeList &operator+=(const ASTNodeList &other) {for(int i=0;i<other.length;++i) Add(other.entries[i]);return *this;}
 ASTNodeList(const ASTNodeList &other) __attribute__((always_inline));
};
template<class T> inline ASTNodeList<T>::ASTNodeList(const ASTNodeList<T> &other):length(0),capacity(0),entries(0) {
 int cap=other.capacity;if(cap){int n=other.length;T *old=other.entries;entries=reinterpret_cast<T *>(new char[cap*sizeof(T)]);if(old)__builtin_memcpy(entries,old,n*sizeof(T));capacity=cap;length=n;}
}
struct ASTGroupDecl:ASTDecl {unsigned field;ASTNodeList<ASTVarDecl*> variables;};
struct ASTFunction {unsigned header[3];MLGameString name;ASTNodeList<ASTVarDecl*> params;SymbolTableEntry *entry,*returnEntry;};
struct ASTFunDecl:ASTDecl {ASTFunction *function;ASTStmt *body;};
extern ASTNodeList<ASTNode*> matchStack;
struct ScopedNode {
 explicit ScopedNode(ASTNode *node){matchStack.Add(node);}
 ~ScopedNode(){if(matchStack.length>0)--matchStack.length;}
};
class InstructionList {public:static MLGameString GenTmp(const char *);static MLGameString GenLabel(const char *);};
namespace IR {
 struct Stmt_Data;
 struct Fragment_Data {virtual void zzzzMakeRTTIWork();int kind;explicit Fragment_Data(int k):kind(k){}};
 struct FragConstant_Data:Fragment_Data {MLGameString name,value;FragConstant_Data(const MLGameString &n,const MLGameString &v):Fragment_Data(1),name(n),value(v){}};
 struct FragFunction_Data:Fragment_Data {MLGameString name;ASTNodeList<MLGameString> params;Stmt_Data *body;MLGameString exit;FragFunction_Data(const MLGameString &n,const ASTNodeList<MLGameString> &p,Stmt_Data *b,const MLGameString &e):Fragment_Data(2),name(n),params(p),body(b),exit(e){}};
}
IR::Stmt_Data *Translate(ASTStmt *);
template<class T> void Translate(ASTNodeList<T> &);
IR::Fragment_Data *TranslateFrag(ASTDecl *node)
{
 using namespace IR;
 if(node) switch(node->kind) {
 case -1:return 0;
 case 0:{
  ScopedNode scope(node);
  ASTVarDecl *d=static_cast<ASTVarDecl*>(node);
  SymbolTableEntry *entry=d->entry;
  MLGameString name=InstructionList::GenTmp(entry->name.c_str());
  Type type=d->type;
  entry->registerName=type.indirect?MLGameString(MLTempString("\\")+MLTempString(name.c_str())):name;
  if(__builtin_expect(!d->initializer,1))return 0;
  ASTAssignment *init=reinterpret_cast<ASTAssignment*>(d->initializer);
  const MLGameString &n=d->entry->registerName;
  const MLGameString &v=init->value->value;
  return new FragConstant_Data(n,v);
 }
 case 1:{ScopedNode scope(node);return 0;}
 case 2:{ScopedNode scope(node);Translate(static_cast<ASTGroupDecl*>(node)->variables);return 0;}
 case 3:{
  ScopedNode scope(node);
  ASTFunDecl *d=static_cast<ASTFunDecl*>(node);
  ASTNodeList<MLGameString> params;
  MLGameString exit=InstructionList::GenLabel("RETURN");
  d->function->entry->registerName=exit;
  if((d->function->entry->returnType.flags&6)!=6){
   SymbolTableEntry *entry=d->function->returnEntry;
   entry->registerName=entry->name;
   params.Add(entry->registerName);
   Type type=d->function->returnEntry->type;
   SymbolTableEntry *r=d->function->returnEntry;
   r->registerName=type.indirect?MLGameString(MLTempString("\\")+MLTempString(r->registerName.c_str())):r->registerName;
  }
  ASTNodeList<MLGameString> args;
  ASTNodeList<ASTVarDecl*> &decls=d->function->params;
  for(int i=0;i<decls.Size();++i){
   SymbolTableEntry *entry=decls[i]->entry;
   entry->registerName=InstructionList::GenTmp(entry->name.c_str());
   args.Add(decls[i]->entry->registerName);
   SymbolTableEntry *r=decls[i]->entry;
   Type type=r->type;
   r->registerName=type.indirect?MLGameString(MLTempString("\\")+MLTempString(r->registerName.c_str())):r->registerName;
  }
  params+=args;
  MLGameString name(MLTempString("_")+MLTempString(d->function->name.c_str()));
  Stmt_Data *body=Translate(d->body);
  return new FragFunction_Data(name,params,body,exit);
 }
 }
 return 0;
}
