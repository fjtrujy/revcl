#include <fstream>
// Byte-exact declaration binder at original VUC 0x0804bf80.
// Shared historical match-only binder unit in original function order.
// The neighboring lvalue body and complete class ABI remain provisional.
#include <iostream>
#include <vector>
// Provisional VUC string layout, reconstructed from ELF32 function behavior.
// This is not yet an authenticated original 2004 header.
#ifndef VUC_ML_GAME_STRING_H
#define VUC_ML_GAME_STRING_H

struct MLGameStringData {
    unsigned hash;
    const char *text;
    unsigned length;
    bool temporary;
    MLGameStringData(const char *value, bool temporary);
};

struct MLTempString {
    const char *text;
    MLTempString(const char *format, ...);
    void Set(const char *format, ...);
    MLTempString &operator+=(const MLTempString &other);
    MLTempString operator+(const MLTempString &other);
};

template <class T> class MLHashFun;

template <> class MLHashFun<const char *> {
public:
    unsigned Hash(const char * const &value);
    bool IsEqual(const char * const &lhs, const char * const &rhs);
};

class MLGameString {
public:
    MLGameString();
    ~MLGameString() {}
    MLGameString(const MLGameString &other);
    MLGameString(const char *text, bool temporary);
    MLGameString(const MLTempString &temporary);
    const char *c_str() const;
    bool operator==(const MLGameString &other) const {
        return data_ == other.data_;
    }

private:
    MLGameStringData *data_;
    template <class T> friend class MLHashFun;
};

#endif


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
    SymbolTableEntry(const Type &t,const MLGameString &n,const std::vector<Type> &p):
       type(t),returnType(),name(n),params(p),registerName("",false) {}
};
struct SymbolTable {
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
            std::cout << "Error: Module '" << module << "' does not exist!" << std::endl;
            return;
        }
    }
    char token[1024],reg[1024];
    while (!input.eof()) {
        input >> token;
        if (token[0]=='$') {
            Type type(0);
            input >> type;
            type.isParameter=false;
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

static inline __attribute__((always_inline)) void AddMember(SymbolTable &table,const char *name,unsigned kind,unsigned mask=0) {
    SymbolTableEntry *entry=new SymbolTableEntry(Type(kind),MLGameString(name,false));
    if(mask) entry->type.width=mask;
    table.Enter(MLGameString(name,false),entry);
}
void AddFloat4Members(SymbolTable &table)
{
    AddMember(table,"x",3,0x400);
    AddMember(table,"y",3,0x800);
    AddMember(table,"z",3,0x1000);
    AddMember(table,"w",3,0x2000);
    { const MLGameString name("xy",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0xc04),name); table.Enter(MLGameString("xy",false),entry); }
    { const MLGameString name("xz",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0x1404),name); table.Enter(MLGameString("xz",false),entry); }
    { const MLGameString name("xw",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0x2404),name); table.Enter(MLGameString("xw",false),entry); }
    { const MLGameString name("yz",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0x1804),name); table.Enter(MLGameString("yz",false),entry); }
    { const MLGameString name("yw",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0x2804),name); table.Enter(MLGameString("yw",false),entry); }
    { const MLGameString name("zw",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0x3004),name); table.Enter(MLGameString("zw",false),entry); }
    { const MLGameString name("xyz",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0x1c04),name); table.Enter(MLGameString("xyz",false),entry); }
    { const MLGameString name("xyw",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0x2c04),name); table.Enter(MLGameString("xyw",false),entry); }
    { const MLGameString name("xzw",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0x3404),name); table.Enter(MLGameString("xzw",false),entry); }
    { const MLGameString name("yzw",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0x3804),name); table.Enter(MLGameString("yzw",false),entry); }
    { const MLGameString name("xyzw",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0x3c04),name); table.Enter(MLGameString("xyzw",false),entry); }
}
