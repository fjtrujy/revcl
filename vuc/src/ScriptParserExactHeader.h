// Provisional parser AST constructor model. Layouts from original reduction
// actions; kept isolated from accepted reconstruction translation units.
#include "../src/MLGameString.h"
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <vector>
extern int script_line;
extern char asmBuffer[];
extern int script_lex();
extern void script_error(const char *);
// glibc 2.3.2 inlined atoi/strtol through this ABI entry point.
extern "C" long __strtol_internal(const char *,char **,int,int);
static inline unsigned ParserArrayLength(const char *s) { return __strtol_internal(s,0,10,0); }
struct Type {
    unsigned flags,component,width;
    bool isParameter,constant,unsized,unsignedValue;
    Type(unsigned k=0,bool u=false):flags(k),component(0),width(0),isParameter(false),constant(false),unsized(false),unsignedValue(u) { if(flags==4) flags=0x3c04; }
};
template<class T> struct ASTNodeList {
    int length,capacity; T *entries;
    static void *operator new(std::size_t n) {return ::operator new[](n);}
    ASTNodeList():length(0),capacity(0),entries(0){}
    ASTNodeList(const ASTNodeList &o) __attribute__((always_inline));
    void Resize(int cap,const ASTNodeList &src) __attribute__((always_inline));
    void Add(const T &x) __attribute__((always_inline));
};
template<class T> inline ASTNodeList<T>::ASTNodeList(const ASTNodeList &o) {
        capacity=0; entries=0; length=0;
        int cap=o.capacity;
        if(cap) {
            T *old=o.entries; int n=o.length;
            entries=static_cast<T *>(::operator new[](cap*sizeof(T))); if(old) __builtin_memcpy(entries,old,n*sizeof(T));
            capacity=cap; length=n;
        }
    }
template<class T> inline void ASTNodeList<T>::Resize(int cap,const ASTNodeList &src) {
        T *old=src.entries; int n=src.length;
        entries=static_cast<T *>(::operator new[](cap*sizeof(T))); if(old) __builtin_memcpy(entries,old,n*sizeof(T));
        capacity=cap; length=n;
    }
template<class T> inline void ASTNodeList<T>::Add(const T &x) {
        if(length>=capacity) Resize(capacity?capacity*2:16,*this);
        entries[length++]=x;
    }
struct ASTNode {
#ifdef VUC_SCRIPT_PARSER_FULL_UNIT
    virtual void apa() {}
#else
    virtual void apa();
#endif
    static void *operator new(std::size_t);
    int line;
    ASTNode(int l):line(l){}
};
struct ASTVarDecl;
struct ASTFunctionDecl;
struct ASTExpr;
struct ASTLValExpr;
struct ASTModule:ASTNode {
    ASTNodeList<MLGameString> imports;
    ASTNodeList<ASTVarDecl *> constants;
    ASTNodeList<ASTFunctionDecl *> functions;
    ASTModule(const ASTNodeList<MLGameString> &i,const ASTNodeList<ASTVarDecl *> &c,const ASTNodeList<ASTFunctionDecl *> &f):ASTNode(1),imports(i),constants(c),functions(f){}
};
struct ASTFunCall:ASTNode {
    ASTLValExpr *callee; ASTNodeList<ASTExpr *> args;
    ASTFunCall(int l,ASTLValExpr *c,const ASTNodeList<ASTExpr *> &a):ASTNode(l),callee(c),args(a){}
};
struct ASTExpr:ASTNode {
    enum Kind { BIN=0, UN=1, CONST=2, LVAL=3, CALL=4 } kind; Type type;
    ASTExpr(int k,int l):ASTNode(l),kind((Kind)k),type(){}
};
struct ASTBinExpr:ASTExpr {
    enum Operator { O0=0 };
    ASTExpr *left,*right; Operator op; Type operandType;
    ASTBinExpr(ASTExpr *a,ASTExpr *b,int k):ASTExpr(0,a->line),left(a),right(b),op((Operator)k),operandType(){}
};
struct ASTUnExpr:ASTExpr {
    enum Operator { O0=0 };
    ASTExpr *operand; Operator op; Type operandType;
    ASTUnExpr(ASTExpr *a,int k):ASTExpr(1,a->line),operand(a),op((Operator)k),operandType(){}
};
struct ASTConstValExpr:ASTExpr {
    MLGameString value; int literalIndex;
    ASTConstValExpr(int l,const Type &t,const MLGameString &s):ASTExpr(2,l),value(s),literalIndex(-1) {
        type=t; type.constant=true; if(type.flags==1) type.unsignedValue=true;
    }
};
struct SymbolTableEntry;
struct ASTLValExpr:ASTExpr {
    enum LValKind { L0=0 };
    LValKind lvalKind; SymbolTableEntry *entry;
    ASTLValExpr(int k,int l):ASTExpr(3,l),lvalKind((LValKind)k){}
};
struct ASTLValIDExpr:ASTLValExpr {
    MLGameString name;
    ASTLValIDExpr(int l,const MLGameString &n):ASTLValExpr(0,l),name(n){}
};
struct ASTLValArrayExpr:ASTLValExpr {
    ASTLValExpr *base; ASTExpr *index;
    ASTLValArrayExpr(ASTLValExpr *b,ASTExpr *i):ASTLValExpr(1,b->line),base(b),index(i){}
};
struct ASTLValMemExpr:ASTLValExpr {
    ASTLValExpr *base,*member;
    ASTLValMemExpr(ASTLValExpr *b,ASTLValExpr *m):ASTLValExpr(2,b->line),base(b),member(m){}
};
struct ASTFunCallExpr:ASTExpr {
    ASTFunCall *call;
    ASTFunCallExpr(ASTFunCall *c):ASTExpr(4,c->line),call(c){}
};
struct ASTStmt;
struct ASTDecl:ASTNode {
    enum Kind { D0=0, D1=1, D2=2, D3=3 } kind;
    ASTDecl(int k,int l):ASTNode(l),kind((Kind)k){}
};
struct ASTVarDecl:ASTDecl {
    MLGameString name; Type type; ASTStmt *initializer; SymbolTableEntry *entry;
    ASTVarDecl(int l,const Type *t,const MLGameString &n,ASTStmt *init):ASTDecl(0,l),name(n),type(),initializer(init){if(t)type=*t;}
    ASTVarDecl(int l,const Type *t,const MLGameString &n):ASTDecl(0,l),name(n),type(),initializer(0){if(t)type=*t;}
};
struct ASTArrayVarDecl:ASTVarDecl {
    MLGameString length;
    ASTArrayVarDecl(int l,const Type *t,const MLGameString &n,const MLGameString &len):ASTVarDecl(l,t,n),length(len){kind=D1;}
};
struct ASTFuncDecl:ASTDecl {
    MLGameString name; ASTNodeList<ASTVarDecl *> parameters; SymbolTableEntry *entry,*result; int extra;
    ASTFuncDecl(int l,const MLGameString &n,const ASTNodeList<ASTVarDecl *> &p):ASTDecl(2,l),name(n),parameters(p),result(0){}
};
struct ASTFunctionDecl:ASTDecl {
    ASTFuncDecl *signature; ASTStmt *body; Type returnType;
    ASTFunctionDecl(const Type *t,ASTFuncDecl *s,ASTStmt *b):ASTDecl(3,s->line),signature(s),body(b),returnType(){if(t)returnType=*t;}
};
struct ASTStmt:ASTNode {
    enum Kind { K0=0,K1,K2,K3,K4,K5,K6,K7,K8,K9 } kind;
    ASTStmt(int k,int l):ASTNode(l),kind((Kind)k){}
};
struct ASTIfStmt:ASTStmt {
    ASTExpr *condition; ASTStmt *body,*otherwise;
    ASTIfStmt(ASTExpr *c,ASTStmt *b,ASTStmt *o=0):ASTStmt(0,c->line),condition(c),body(b),otherwise(o){}
};
struct ASTDoStmt:ASTStmt {
    ASTExpr *condition; ASTStmt *body; SymbolTableEntry *loop;
    ASTDoStmt(ASTExpr *c,ASTStmt *b):ASTStmt(1,c->line),condition(c),body(b){}
};
struct ASTForStmt:ASTStmt {
    ASTDecl *initial; ASTExpr *condition; ASTStmt *step,*body; SymbolTableEntry *loop;
    ASTForStmt(ASTDecl *i,ASTExpr *c,ASTStmt *s,ASTStmt *b);
};
struct ASTAssignStmt:ASTStmt {
    ASTLValExpr *left; ASTExpr *right; Type type; bool allowConstant;
    ASTAssignStmt(ASTLValExpr *a,ASTExpr *b,bool allow=false):ASTStmt(3,a->line),left(a),right(b),type(),allowConstant(allow){}
};
struct ASTBlockStmt:ASTStmt {
    ASTNodeList<ASTStmt *> statements;
    ASTBlockStmt(const ASTNodeList<ASTStmt *> &s,int l):ASTStmt(4,l),statements(s){}
};
struct ASTFunCallStmt:ASTStmt {
    ASTFunCall *call;
    ASTFunCallStmt(ASTFunCall *c):ASTStmt(5,c->line),call(c){}
};
struct ASTVarDeclStmt:ASTStmt {
    ASTDecl *decl;
    ASTVarDeclStmt(ASTDecl *d);
};
struct ASTReturnStmt:ASTStmt {
    ASTStmt *value; SymbolTableEntry *function;
    static MLGameString regName;
    ASTReturnStmt(int l,ASTStmt *v=0):ASTStmt(7,l),value(v){}
};
struct ASTBreakStmt:ASTStmt {
    SymbolTableEntry *loop;
    ASTBreakStmt(int l):ASTStmt(8,l),loop(0){}
};
struct AsmVariable { unsigned offset; SymbolTableEntry *entry; };
struct ASTAsmStmt:ASTStmt {
    MLGameString text; std::vector<AsmVariable> variables;
    ASTAsmStmt(int l,const char *s):ASTStmt(9,l){text=MLGameString(s,false);}
};
inline ASTForStmt::ASTForStmt(ASTDecl *i,ASTExpr *c,ASTStmt *s,ASTStmt *b):ASTStmt(2,0),initial(i),condition(c),step(s),body(b){if(i)line=i->line;}
inline ASTVarDeclStmt::ASTVarDeclStmt(ASTDecl *d):ASTStmt(6,d->line),decl(d){}
extern ASTModule *result;
template<class T> static inline T *node(void *p) { return static_cast<T *>(p); }

union ParserValue { void *value; char *text; Type *type; ASTExpr *expr; ASTLValExpr *lval; ASTStmt *stmt; ASTDecl *decl; ASTVarDecl *var; ASTFuncDecl *func; ASTFunctionDecl *function; ASTFunCall *call; ASTNodeList<ASTExpr *>  *exprs; ASTNodeList<ASTStmt *>  *stmts; ASTNodeList<ASTVarDecl *>  *vars; ASTNodeList<ASTFunctionDecl *>  *functions; ASTNodeList<MLGameString>  *imports; };

// GCC 3.2's peep2_find_free_register keeps a TU-static search_ofs counter across functions.
// Two prior peep2 register splits align search_ofs with the original ScriptParser TU.
#ifndef VUC_SCRIPT_PARSER_FULL_UNIT
extern volatile int g_script_parser_peep2_0, g_script_parser_peep2_1;
void ScriptParserPeephole2PhaseAnchor() {
    g_script_parser_peep2_0 = 10;
    g_script_parser_peep2_1 = 11;
}
#endif
