// Protected 716/754-byte TryOpenFile source-context experiment.
// The preceding Binder and vector bodies remain independent hypotheses;
// only TryOpenFile is selected by this manifest.
#include <iostream>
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
struct ASTNode { virtual void apa(); int line; };
struct ASTDecl : ASTNode {int kind;};
struct ASTVarDecl;
struct ASTStmt : ASTNode {int kind;};
template<class T> struct ASTNodeList {int length,capacity; T *entries; int Size() const {return length;} T &operator[](int i) {return entries[i];}};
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
    SymbolTableEntry(const Type &t,const MLGameString &n):type(t),returnType(),name(n),registerName("",false) {}
    SymbolTableEntry(const MLGameString &n,const Type &t)
        : type(t),returnType(),name(n),registerName("",false) {}
};




struct ASTExpr : ASTNode {
    int kind;
    unsigned exprFields[4];
};
struct ASTLValExpr : ASTExpr {
    int lvalueKind;
    SymbolTableEntry *entry;
};
struct ASTLValIDExpr : ASTLValExpr { MLGameString name; };
struct ASTLValArrayExpr : ASTLValExpr { ASTLValExpr *base; ASTExpr *index; };
struct ASTLValMemExpr : ASTLValExpr { ASTLValExpr *base, *member; };

struct ASTBinExpr : ASTExpr { ASTExpr *left,*right; };
struct ASTUnExpr : ASTExpr { ASTExpr *operand; };
struct ASTFunCall;
struct ASTFunCallExpr : ASTExpr { ASTFunCall *call; };

struct ASTAsmStmt : ASTStmt {};


struct ASTIfStmt : ASTStmt { ASTExpr *condition; ASTStmt *body,*otherwise; };
struct ASTDoStmt : ASTStmt { ASTExpr *condition; ASTStmt *body; SymbolTableEntry *loop; };
struct ASTForStmt : ASTStmt {
    ASTDecl *initial; ASTExpr *condition; ASTStmt *step,*body;
    SymbolTableEntry *loop;
};
struct ASTAssignStmt : ASTStmt { ASTLValExpr *left; ASTExpr *right; };
struct ASTBlockStmt : ASTStmt { ASTNodeList<ASTStmt*> statements; };
struct ASTCallStmt : ASTStmt { ASTFunCall *call; };
struct ASTDeclStmt : ASTStmt { ASTDecl *decl; };
struct ASTReturnStmt : ASTStmt { ASTStmt *value; SymbolTableEntry *function; static MLGameString regName; };
struct ASTBreakStmt : ASTStmt { SymbolTableEntry *loop; };
struct MatchStack {
    int length,capacity;
    ASTNode **entries;
    void Resize(int expanded) {
        int previous=length;
        ASTNode **old=entries;
        entries=new ASTNode *[expanded];
        if (old) __builtin_memcpy(entries,old,previous*sizeof(ASTNode *));
        capacity=expanded;
        length=previous;
    }
    void Add(ASTNode *const &node) {
        if (length>=capacity) Resize(capacity ? 2*capacity : 16);
        entries[length++]=node;
    }
    int Size() const { return length; }
    ASTNode *&operator[](int i) { return entries[i]; }
    void Pop() { if (length>0) --length; }
};
extern MatchStack matchStack;
struct ScopedNode {
    explicit ScopedNode(ASTNode *node) { matchStack.Add(node); }
    ~ScopedNode() { matchStack.Pop(); }
};
extern MLGameString enclosingFunID,enclosingLoopID;
extern char *currFileName;
extern bool error;
void Bind(ASTDecl *,SymbolTable &);
void Bind(ASTStmt *,SymbolTable &);
void Bind(ASTExpr *,SymbolTable &);
SymbolTableEntry *Bind(ASTLValExpr *,SymbolTable &);
void Bind(ASTFunCall *,SymbolTable &);
template<class T> void Bind(ASTNodeList<T>&,SymbolTable &);
void BindInlineAsm(ASTAsmStmt *,SymbolTable &);
static inline void ReportDuplicate(const MLGameString &id) {
    const char *name=id.c_str();
    error=true;
    std::cout << currFileName;
    std::cout << "(" << matchStack[matchStack.Size()-1]->line
              << "): symbol '" << name << "' already defined in scope" << std::endl;
}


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
struct InstructionList { static MLGameString GenTmp(const char *); };


struct ASTFunCall { unsigned header[2]; ASTLValExpr *callee; ASTNodeList<ASTExpr*> arguments; };
SymbolTableEntry *Bind(ASTLValExpr *node,SymbolTable &symbols)
{
    if (node) {
        int kind=node->lvalueKind;
        if (__builtin_expect(kind == 0,0)) {
            ScopedNode scope(node);
            ASTLValIDExpr *id=static_cast<ASTLValIDExpr *>(node);
            SymbolTableEntry *entry=symbols.Find(id->name,false);
            if (!entry) {
                const char *name=id->name.c_str();
                error=true;
                std::cout << currFileName;
                std::cout << "(" << matchStack[matchStack.Size()-1]->line
                          << "): symbol '" << name << "' not defined" << std::endl;
            }
            node->entry=entry;
            return entry;
        } else if (kind > 0) {
            if (kind == 1) {
                ScopedNode scope(node);
                ASTLValArrayExpr *array=static_cast<ASTLValArrayExpr *>(node);
                node->entry=Bind(array->base,symbols);
                Bind(array->index,symbols);
                return node->entry;
            } else if (kind == 2) {
                ScopedNode scope(node);
                ASTLValMemExpr *member=static_cast<ASTLValMemExpr *>(node);
                Bind(member->base,symbols);
                return node->entry=Bind(member->member,float4MemSymbols);
            }
        }
    }
    return 0;
}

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

#include <fstream>
bool TryOpenFile(const char *path) { std::ifstream input(path); if(!input.fail()) return true; return false; }
