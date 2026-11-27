// Historical match-only Binder.cpp unit: shared recovered binder functions, globals,
// stream reader, and genuine template instantiations. Not a complete or
// link-ready reconstruction; only individually verified symbols are credited.
#include <fstream>
#include <iostream>
#include "MLHashTable.h"
#include "MLHashFunGameString.h"
#include <vector>
#include "MLGameString.h"

struct ASTNode { virtual void apa(); int line; };
struct ASTStmt : ASTNode { int kind; };
struct ASTDecl : ASTNode { int kind; };
struct ASTExpr;
struct ASTLValExpr;
struct ASTFunCall;
struct ASTAsmStmt : ASTStmt {};
template<class T> struct ASTNodeList { int length,capacity; T *entries; };

struct Type {
    unsigned flags,component,width;
    bool isParameter,indirect,property2,property3;
    Type(unsigned k=6):flags(k),component(0),width(0),isParameter(false),
        indirect(false),property2(false),property3(false) { if (flags==4) flags=0x3c04; }
};
struct SymbolTableEntry {
    Type type,returnType;
    MLGameString name;
    std::vector<Type> params;
    MLGameString registerName;
    SymbolTableEntry(const Type &t,const MLGameString &n):
        type(t),returnType(),name(n),registerName("",false) {}
    SymbolTableEntry(const Type &t,const MLGameString &n,const std::vector<Type> &p):type(t),returnType(),name(n),params(p),registerName("",false) {}
};
typedef MLHashTable<MLGameString,SymbolTableEntry*,MLHashFun<MLGameString>,513> Scope;
struct SymbolTable {
    std::vector<Scope> scopes;
    SymbolTable() {scopes.reserve(100);}
    void BeginScope();
    void EndScope();
    void Enter(const MLGameString &,SymbolTableEntry *);
    SymbolTableEntry *Find(const MLGameString &,bool);
};
struct ASTExpr : ASTNode {
    int kind;
    unsigned exprFields[4];
};
struct ASTLValExpr : ASTExpr {
    int lvalueKind;
    SymbolTableEntry *entry;
};

struct ASTBinExpr : ASTExpr { ASTExpr *left,*right; };
struct ASTUnExpr : ASTExpr { ASTExpr *operand; };
struct ASTFunCall;
struct ASTFunCallExpr : ASTExpr { ASTFunCall *call; };
struct ASTLValIDExpr : ASTLValExpr { MLGameString name; };
struct ASTLValArrayExpr : ASTLValExpr { ASTLValExpr *base; ASTExpr *index; };
struct ASTLValMemExpr : ASTLValExpr { ASTLValExpr *base, *member; };

struct ASTFunCall {
    unsigned header[2];
    ASTLValExpr *callee;
    ASTNodeList<ASTExpr *> arguments;
};
extern SymbolTable float4MemSymbols;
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

static inline __attribute__((always_inline)) SymbolTableEntry *
FindOrCreate(SymbolTable &symbols, const MLGameString &name)
{
    SymbolTableEntry *entry=symbols.Find(name,true);
    if(entry) {
        ReportDuplicate(name);
        return entry;
    }
    entry=new SymbolTableEntry(Type(0),name);
    symbols.Enter(name,entry);
    return entry;
}


bool exportModule;
MLGameString enclosingFunID("@@enclosing_function",true),enclosingLoopID("@@enclosing_loop",true);
SymbolTable float4MemSymbols;

void Bind(ASTFunCall *call, SymbolTable &symbols)
{
    Bind(call->callee,symbols);
    Bind(call->arguments,symbols);
    if (call->callee->entry != symbols.Find(enclosingFunID,false))
        return;
    const char *functionName=call->callee->entry->name.c_str();
    error=true;
    std::cout << currFileName;
    std::cout << "(" << matchStack[matchStack.Size()-1]->line
              << "): function '" << functionName
              << "' uses recursion! Recursion is forbidden in VUC!"
              << std::endl;
}

static inline void ReportUndefined(const MLGameString &id) {
    const char *name=id.c_str();
    error=true;
    std::cout << currFileName;
    std::cout << "(" << matchStack[matchStack.Size()-1]->line
              << "): symbol '" << name << "' not defined" << std::endl;
}

void Bind(ASTStmt *node,SymbolTable &symbols)
{
    if (!node) return;
    switch (node->kind) {
    case -1: return;
    case 0: {
        ScopedNode scope(node);
        ASTIfStmt *s=static_cast<ASTIfStmt*>(node);
        Bind(s->condition,symbols);
        Bind(s->body,symbols);
        if (s->otherwise) Bind(s->otherwise,symbols);
        break;
    }
    case 1: {
        ScopedNode scope(node);
        ASTDoStmt *s=static_cast<ASTDoStmt*>(node);
        symbols.BeginScope();
        s->loop=new SymbolTableEntry(Type(0),enclosingLoopID);
        symbols.Enter(enclosingLoopID,s->loop);
        Bind(s->condition,symbols);
        Bind(s->body,symbols);
        symbols.EndScope();
        break;
    }
    case 2: {
        ScopedNode scope(node);
        ASTForStmt *s=static_cast<ASTForStmt*>(node);
        symbols.BeginScope();
        s->loop=new SymbolTableEntry(Type(0),enclosingLoopID);
        symbols.Enter(enclosingLoopID,s->loop);
        Bind(s->initial,symbols);
        Bind(s->condition,symbols);
        Bind(s->step,symbols);
        Bind(s->body,symbols);
        symbols.EndScope();
        break;
    }
    case 3: {
        ScopedNode scope(node);
        ASTAssignStmt *s=static_cast<ASTAssignStmt*>(node);
        Bind(s->left,symbols);
        Bind(s->right,symbols);
        break;
    }
    case 4: {
        ScopedNode scope(node);
        symbols.BeginScope();
        Bind(static_cast<ASTBlockStmt*>(node)->statements,symbols);
        symbols.EndScope();
        break;
    }
    case 5: {
        ScopedNode scope(node);
        Bind(static_cast<ASTCallStmt*>(node)->call,symbols);
        break;
    }
    case 6: {
        ScopedNode scope(node);
        Bind(static_cast<ASTDeclStmt*>(node)->decl,symbols);
        break;
    }
    case 7: {
        ScopedNode scope(node);
        ASTReturnStmt *s=static_cast<ASTReturnStmt*>(node);
        SymbolTableEntry *entry=symbols.Find(enclosingFunID,false);
        if (!entry) ReportUndefined(enclosingFunID);
        s->function=entry;
        Bind(s->value,symbols);
        break;
    }
    case 8: {
        ScopedNode scope(node);
        SymbolTableEntry *entry=symbols.Find(enclosingLoopID,false);
        if (!entry) ReportUndefined(enclosingLoopID);
        static_cast<ASTBreakStmt*>(node)->loop=entry;
        break;
    }
    case 9: {
        ScopedNode scope(node);
        BindInlineAsm(static_cast<ASTAsmStmt*>(node),symbols);
    }
        return;
    }
}

void Bind(ASTExpr *node,SymbolTable &symbols)
{
    if (!node) return;
    switch (node->kind) {
    case -1: return;
    case 0: {
        ScopedNode scope(node);
        ASTBinExpr *binary=static_cast<ASTBinExpr *>(node);
        Bind(binary->left,symbols);
        Bind(binary->right,symbols);
        break;
    }
    case 1: {
        ScopedNode scope(node);
        Bind(static_cast<ASTUnExpr *>(node)->operand,symbols);
        break;
    }
    case 2: {
        ScopedNode scope(node);
        break;
    }
    case 3: {
        ScopedNode scope(node);
        Bind(static_cast<ASTLValExpr *>(node),symbols);
        break;
    }
    case 4:
        {
            ScopedNode scope(node);
            Bind(static_cast<ASTFunCallExpr *>(node)->call,symbols);
        }
        return;
    }
}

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

void Bind(ASTDecl *node,SymbolTable &symbols)
{
    if (!node) return;
    switch (node->kind) {
    case -1: return;
    case 0: {
        ScopedNode scope(node);
        ASTVarDecl *d=static_cast<ASTVarDecl*>(node);
        SymbolTableEntry *entry=FindOrCreate(symbols,d->name);
        d->entry=entry;
        const MLGameString &id=entry->name;
        entry->registerName=InstructionList::GenTmp(id.c_str());
        if (d->initializer) Bind(d->initializer,symbols);
        break;
    }
    case 1: {
        ScopedNode scope(node);
        ASTArrayDecl *d=static_cast<ASTArrayDecl*>(node);
        SymbolTableEntry *entry=FindOrCreate(symbols,d->name);
        d->entry=entry;
        if (d->initializer) Bind(d->initializer,symbols);
        break;
    }
    case 2: {
        ScopedNode scope(node);
        ASTFuncDecl *d=static_cast<ASTFuncDecl*>(node);
        SymbolTableEntry *entry=FindOrCreate(symbols,d->name);
        d->entry=entry;
        symbols.BeginScope();
        Bind(d->parameters,symbols);
        symbols.EndScope();
        break;
    }
    case 3: {
        ScopedNode scope(node);
        ASTFunctionDecl *d=static_cast<ASTFunctionDecl*>(node);
        Bind(d->signature,symbols);
        symbols.BeginScope();
        symbols.Enter(enclosingFunID,d->signature->entry);
        d->signature->result=new SymbolTableEntry(Type(d->signature->entry->returnType),ASTReturnStmt::regName);
        symbols.Enter(ASTReturnStmt::regName,d->signature->result);
        Bind(d->signature->parameters,symbols);
        Bind(d->body,symbols);
        symbols.EndScope();
    }
        return;
    }
}

bool TryOpenFile(const char *path) {std::ifstream input(path); if(!input.fail()) return true; return false;}
extern char inputPath[];
extern bool error;
bool TryOpenFile(const char *);
std::istream &operator>>(std::istream &,Type &);
void Bind(MLGameString &name,SymbolTable &symbols)
{
    std::ifstream input;
    MLTempString path("%s%s.vum",inputPath,name.c_str());
    if (TryOpenFile(path.text)) input.open(path.text);
    else {
        MLTempString local("%s.vum",name.c_str());
        if (TryOpenFile(local.text)) input.open(local.text);
        else {
            const char *module=name.c_str();
            error=true;
            std::cout << "Error: Module '";
            std::cout << module << "' does not exist!" << std::endl;
            return;
        }
    }
    char token[1024];
    while (!input.eof()) {
        input >> token;
        if (token[0]=='$') {
            Type type(0);
            input >> type;
            type.isParameter=false;
            char reg[1024];
            input >> reg;
            SymbolTableEntry *entry=new SymbolTableEntry(Type(type),MLGameString(token+1,false));
            entry->registerName=MLGameString(reg,false);
            symbols.Enter(MLGameString(token+1,false),entry);
        } else if (!input.eof()) {
            Type result(0);
            std::vector<Type> params;
            int count;
            input >> result;
            input >> count;
            for (int i=0;i<count;++i) {
                Type type(0);
                input >> type;
                params.push_back(type);
            }
            SymbolTableEntry *entry=new SymbolTableEntry(Type(5),MLGameString(token,false),params);
            entry->returnType=Type(result);
            symbols.Enter(MLGameString(token,false),entry);
        }
    }
}
void AddFloat4Members(SymbolTable &table)
{
    { const MLGameString name=MLGameString("x",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(3),name); entry->type.width=0x400; table.Enter(MLGameString("x",false),entry); }
    { const MLGameString name=MLGameString("y",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(3),name); entry->type.width=0x800; table.Enter(MLGameString("y",false),entry); }
    { const MLGameString name=MLGameString("z",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(3),name); entry->type.width=0x1000; table.Enter(MLGameString("z",false),entry); }
    { const MLGameString name=MLGameString("w",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(3),name); entry->type.width=0x2000; table.Enter(MLGameString("w",false),entry); }
    { const MLGameString name=MLGameString("xy",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0xc04),name); table.Enter(MLGameString("xy",false),entry); }
    { const MLGameString name=MLGameString("xz",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0x1404),name); table.Enter(MLGameString("xz",false),entry); }
    { const MLGameString name=MLGameString("xw",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0x2404),name); table.Enter(MLGameString("xw",false),entry); }
    { const MLGameString name=MLGameString("yz",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0x1804),name); table.Enter(MLGameString("yz",false),entry); }
    { const MLGameString name=MLGameString("yw",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0x2804),name); table.Enter(MLGameString("yw",false),entry); }
    { const MLGameString name=MLGameString("zw",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0x3004),name); table.Enter(MLGameString("zw",false),entry); }
    { const MLGameString name=MLGameString("xyz",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0x1c04),name); table.Enter(MLGameString("xyz",false),entry); }
    { const MLGameString name=MLGameString("xyw",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0x2c04),name); table.Enter(MLGameString("xyw",false),entry); }
    { const MLGameString name=MLGameString("xzw",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0x3404),name); table.Enter(MLGameString("xzw",false),entry); }
    { const MLGameString name=MLGameString("yzw",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0x3804),name); table.Enter(MLGameString("yzw",false),entry); }
    { const MLGameString name=MLGameString("xyzw",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0x3c04),name); table.Enter(MLGameString("xyzw",false),entry); }
}

struct ASTModule {unsigned header[2]; ASTNodeList<MLGameString> globals; ASTNodeList<ASTVarDecl*> variables; ASTNodeList<ASTDecl*> declarations;};
extern bool exportModule;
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

template<class T> void Bind(ASTNodeList<T> &list,SymbolTable &symbols) {for(int i=0;i<list.length;++i){T *entries=list.entries; Bind(entries[i],symbols);}}

#include <cstring>
#include <cstdlib>
extern "C" long __strtol_internal(const char *, char **, int, int);

std::istream &operator>>(std::istream &input, Type &type)
{
    static const char *tn[] = {
        "error", "int", "bool", "float", "float4", "function", "void"
    };
    Type temporary(0);
    char text[1024];
    type = temporary;
    input >> text;
    if (std::strcmp(text, "const") == 0) {
        type.indirect = 1;
        input >> text;
    }
    for (unsigned i = 0; i <= 6; ++i)
        if (std::strstr(text, tn[i]))
            type.flags = i;
    if (type.flags == 4)
        type.flags = 0x3c04;
    char *left = std::strchr(text, '[');
    if (left) {
        type.flags |= 0x100;
        char *right = std::strchr(text, ']');
        *right = 0;
        type.component = __strtol_internal(left + 1, 0, 10, 0);
        if (type.component == 0)
            type.property2 = 1;
    }
    type.isParameter = 1;
    if (std::strstr(text, "const"))
        type.indirect = 0;
    type.width = 0;
    return input;
}
