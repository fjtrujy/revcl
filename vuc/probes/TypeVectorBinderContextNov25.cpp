// Historical match-only Type vector insertion with genuine Binder context.
// The shared ABI and neighboring implementations remain provisional.
#include <vector>
#include <bits/stl_uninitialized.h>
struct Type { unsigned flags,component,width; union {unsigned properties; struct {bool isParameter,indirect,property2,property3;};};
Type(unsigned k=6):flags(k),component(0),width(0),properties(0) {if(flags==4) flags=0x3c04;}
Type(const Type &t) { *this=t; }
};
// Historical match-only Binder owner: Binder_Bind is byte-exact.
// AddFloat4Members remains provisional; it supplies genuine compiler context.
// Do not link this overlapping ABI view into the portable library.
#include <vector>
#include "../src/MLGameString.h"
#include "../src/MLHashFunGameString.h"
#include "../src/MLHashTable.h"
#include "../src/ASTNodeList.h"
struct SymbolTableEntry;
typedef MLHashTable<MLGameString,SymbolTableEntry*,MLHashFun<MLGameString>,513> Scope;
struct SymbolTable {
    std::vector<Scope> scopes;
    SymbolTable() {scopes.reserve(100);}
    void Enter(const MLGameString &,SymbolTableEntry *);
    void BeginScope();
    void EndScope();
    SymbolTableEntry *Find(const MLGameString&, bool);
};
struct ASTModule {
    unsigned header[2];
    ASTNodeList<MLGameString> globals;
    ASTNodeList<ASTVarDecl*> variables;
    ASTNodeList<ASTDecl*> declarations;
};
extern SymbolTable float4MemSymbols;
extern bool exportModule;
struct SymbolTableEntry {
    Type type, returnType;
    MLGameString name;
    std::vector<Type> params;
    MLGameString registerName;
    SymbolTableEntry(const MLGameString &n,const Type &t)
        : type(t),returnType(),name(n),registerName("",false) {}
};

static inline __attribute__((always_inline)) void AddMember(SymbolTable &table,const char *name,unsigned kind,unsigned mask=0) {
    SymbolTableEntry *entry=new SymbolTableEntry(MLGameString(name,false),Type(kind));
    if(mask) entry->type.width=mask;
    table.Enter(MLGameString(name,false),entry);
}
void AddFloat4Members(SymbolTable &table)
{
    AddMember(table,"x",3,0x400);
    AddMember(table,"y",3,0x800);
    AddMember(table,"z",3,0x1000);
    AddMember(table,"w",3,0x2000);
    AddMember(table,"xy",0xc04);
    AddMember(table,"xz",0x1404);
    AddMember(table,"xw",0x2404);
    AddMember(table,"yz",0x1804);
    AddMember(table,"yw",0x2804);
    AddMember(table,"zw",0x3004);
    AddMember(table,"xyz",0x1c04);
    AddMember(table,"xyw",0x2c04);
    AddMember(table,"xzw",0x3404);
    AddMember(table,"yzw",0x3804);
    AddMember(table,"xyzw",0x3c04);
}

template<class T>void Bind(ASTNodeList<T>&,SymbolTable&);

void Binder_Bind(ASTModule *module)
{
    float4MemSymbols.BeginScope();
    AddFloat4Members(float4MemSymbols);
    SymbolTable table;
    table.BeginScope();
    Bind(module->globals,table);
    Bind(module->variables,table);
    Bind(module->declarations,table);
    MLGameString mainName("main",false);
    if (!table.Find(mainName,false)) exportModule=true;
    table.EndScope();
    float4MemSymbols.EndScope();
}

typedef std::vector<Type> TypeVector;
typedef __gnu_cxx::__normal_iterator<const Type *, TypeVector> ConstTypeIterator;
typedef __gnu_cxx::__normal_iterator<Type *, TypeVector> TypeIterator;

template void TypeVector::_M_insert_aux(TypeIterator,const Type&);
template Type *std::__uninitialized_copy_aux<ConstTypeIterator, Type *>(
    ConstTypeIterator, ConstTypeIterator, Type *, __false_type);
template TypeIterator std::__uninitialized_copy_aux<TypeIterator, TypeIterator>(
    TypeIterator, TypeIterator, TypeIterator, __false_type);
