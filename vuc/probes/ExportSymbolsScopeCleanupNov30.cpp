// Historical export writer with original-length exception cleanup.
// Match-only partial owner; the function is not yet byte-exact.
#include "../src/MLGameString.h"
#include <vector>
#include <iostream>
#include <fstream>
#include <cstring>
struct Type { unsigned flags,component,width; bool isParameter,indirect,property2,property3; Type() {}  };
struct ASTNode { virtual void apa(); int line; };
struct ASTExpr : ASTNode { int kind; Type type; };
struct SymbolTableEntry {
    Type type,returnType;
    MLGameString name;
    std::vector<Type> params;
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
        length=previous;
        capacity=expanded;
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


template<class T> struct ASTNodeList { int length,capacity; T *entries; T &At(int i) {return entries[i];} T const &At(int i) const {return entries[i];} int Length() const {return length;} };
struct ASTDecl:ASTNode { int kind; };
struct ASTVarDecl:ASTDecl { MLGameString name; Type type; void *initializer; SymbolTableEntry *entry; };
struct ASTFuncDecl:ASTDecl { MLGameString name; ASTNodeList<ASTVarDecl*> parameters; SymbolTableEntry *entry; };
struct ASTFunctionDecl:ASTDecl { ASTFuncDecl *signature; };
struct ASTModule {
    unsigned header[2];
    ASTNodeList<MLGameString> imports;
    ASTNodeList<ASTVarDecl*> variables;
    ASTNodeList<ASTDecl*> declarations;
};
extern char *currFileName;
extern bool error;
static inline __attribute__((always_inline)) const char *ChannelSuffix(const Type &type)
{
    unsigned mask=type.flags&0x3c00;
    if(mask==0x3c00) return "";
    MLTempString suffix(mask?".":"");
    suffix+=MLTempString(type.flags&0x400?"x":"");
    suffix+=MLTempString(type.flags&0x800?"y":"");
    suffix+=MLTempString(type.flags&0x1000?"z":"");
    suffix+=MLTempString(type.flags&0x2000?"w":"");
    return suffix.text;
}
static inline __attribute__((always_inline)) std::ostream &WriteInt(std::ostream &out,int n){std::ios_base::fmtflags fmt=out.flags() & std::ios_base::basefield; if((fmt & std::ios_base::oct) || (fmt & std::ios_base::hex)) return out << static_cast<unsigned long>(static_cast<unsigned int>(n)); return out << static_cast<long>(n);}
inline __attribute__((always_inline)) std::ostream &operator<<(std::ostream &out,Type type)
{
    static const char *tn[]={"error","int","bool","float","float4","function","void"};
    const bool array=(type.flags>>8)&1;
    unsigned base=type.flags&~0x3d00u;
    if(array) {
        const char *suffix=ChannelSuffix(type);
        return WriteInt(out << (type.indirect?"const ":"") << tn[base] << "[",(int)type.component) << "]" << suffix;
    }
    const char *suffix=ChannelSuffix(type);
    return out << (type.indirect?"const ":"") << tn[base] << suffix;
}
static inline __attribute__((always_inline)) void WriteSymbols(ASTModule &obj,std::ofstream *stream){std::ofstream &out=*stream;ASTModule *module=&obj;
        for(int i=0;i<module->variables.Length();++i) {
            ASTVarDecl *v=module->variables.At(i);
            if(v) switch(v->kind) { case -1: break; case 0: {
                { ScopedNode scope(v);
                out << "$" << v->name.c_str() << std::endl;
                out << v->type << std::endl;
                out << v->entry->registerName.c_str() << std::endl; }
            break; } }
        }
        for(int i=0;i<module->declarations.Length();++i) {
            ASTDecl *const &d=module->declarations.At(i);
            if(d) switch(d->kind) { case -1: break; case 3: {
                ASTFunctionDecl *f=static_cast<ASTFunctionDecl*>(d);
                { ScopedNode scope(f);
                out << f->signature->entry->name.c_str() << std::endl;
                out << f->signature->entry->returnType << std::endl;
                out << f->signature->entry->params.size() << std::endl;
                for(unsigned j=0;j<f->signature->entry->params.size();++j)
                    out << f->signature->entry->params[j] << std::endl; }
            break; } }
        }
}
void ExportSymbols(ASTModule *module)
{
    char fileName[1024];
    strcpy(fileName,currFileName);
    char *extension=strrchr(fileName,'.');
    if (!extension) {
        error=true;
        std::cout << "Error: Invalid output name, cannot generate module export file.\n";
        return;
    }
    strcpy(extension,".vum");
    std::ofstream out(fileName,std::ios::out|std::ios::trunc);
    if(out.is_open()) WriteSymbols(*module,&out);
}
