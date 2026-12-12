// Byte-exact ExportSymbols(ASTModule*) at 0x08070340.
// Historical compiler-unit context; only ExportSymbols is selected here.
// Preserve separate ParseFile and other accepted owners until reconciled.
#include <iostream>
struct yy_buffer_state;
class FlexLexer {
public:
 virtual ~FlexLexer() {}
 virtual void yy_switch_to_buffer(yy_buffer_state*)=0;
 virtual yy_buffer_state *yy_create_buffer(std::istream*,int)=0;
 virtual void yy_delete_buffer(yy_buffer_state*)=0;
 virtual void yyrestart(std::istream*)=0;
 virtual int yylex()=0;
 virtual void switch_streams(std::istream*,std::ostream*)=0;
 int lineno() const {return yylineno;}
protected:
 char *yytext; int yyleng,yylineno,yy_flex_debug;
};
class yyFlexLexer:public FlexLexer {
public:
 yyFlexLexer(std::istream*,std::ostream*);
 virtual ~yyFlexLexer();
 void yy_switch_to_buffer(yy_buffer_state*);
 yy_buffer_state *yy_create_buffer(std::istream*,int);
 void yy_delete_buffer(yy_buffer_state*);
 void yyrestart(std::istream*);
 int yylex();
 void switch_streams(std::istream*,std::ostream*);
protected:
 virtual int LexerInput(char*,int);
 virtual void LexerOutput(const char*,int);
 virtual void LexerError(const char*);
 int startStackPtr,startStackDepth; int *startStack;
 std::istream *input; std::ostream *output;
 yy_buffer_state *currentBuffer;
 char holdChar;
 int nChars; char *bufferPos; int init,start,didSwitch;
 int lastAcceptingState; char *lastAcceptingPos;
 int *stateBuffer,*statePtr; char *fullMatch; int *fullState;
 int fullLp,lp,lookingForTrailBegin,moreFlag,moreLen,moreOffset,prevMoreOffset;
};

// Provisional original file compilation pipeline (0x0806fb30).
#include <fstream>
#include <iostream>
#include <vector>
#include <cstring>
#include "MLHashTable.h"

template <class Key, class Value, class Hasher, int Buckets>
void MLHashTable<Key, Value, Hasher, Buckets>::clear()
{
    for (int index = 0; index < Buckets; ++index) {
        while (heads[index]) {
            Node *node = heads[index];
            heads[index] = node->next;
            ::operator delete(node);
        }
    }
}
template<class T> class MLHashFun;
struct ASTModule;
namespace IR { struct Module_Data; }
struct Instruction;
class InstructionList {
    std::vector<Instruction *> instructions;
    MLHashTable<int,int,MLHashFun<int>,513> sourceLines;
};
extern char inputFileName[256],outputFileName[256];
char *currFileName=(char *)"";
static yyFlexLexer *lexer;
int script_line;
int asmBufferIndex;
char asmBuffer[65536] = {0};
inline bool init_error() { return false; }
bool error = init_error(); extern bool exportModule;
ASTModule *result;
extern int script_debug;
int script_parse();
void Binder_Bind(ASTModule *);
void Semant_Check(ASTModule *);
IR::Module_Data *Translate_Translate(ASTModule *);
void Canonize2_Reduce(IR::Module_Data *);
void ExportSymbols(ASTModule *);
void AssembleModule(IR::Module_Data *,InstructionList &);
bool AsmOutput_Emit(InstructionList &);
int script_lex() {int token=lexer->yylex(); script_line=lexer->lineno(); return token;}
void script_error(const char *message)
{
    error = true;
    std::cout << currFileName;
    std::cout << "(" << script_line << "):"
              << message << std::endl;
}

int ParseFile()
{
    currFileName=inputFileName;
    result=0;
    std::ifstream input(inputFileName);
    if (!input.is_open()) {
        std::cout << "File '" << inputFileName << "' could not be opened." << std::endl;
        currFileName=(char *)"";
        return 0;
    }
    script_debug=0;
    script_line=1;
    yyFlexLexer scanner(&input,0);
    lexer=&scanner;
    script_parse();
    input.close();
    if (error) {
        std::cout << "Aborting compilation due to parse errors" << std::endl;
        return 0;
    }
    Binder_Bind(result);
    if (error) {
        std::cout << "Aborting compilation due to binding errors" << std::endl;
        return 0;
    }
    Semant_Check(result);
    if (error) {
        std::cout << "Aborting compilation due to semantic errors" << std::endl;
        return 0;
    }
    IR::Module_Data *module=Translate_Translate(result);
    Canonize2_Reduce(module);
    if (exportModule) {
        ExportSymbols(result);
        char *extension=std::strrchr(outputFileName,'.');
        if(extension) __builtin_strcpy(extension,".i");
    }
    InstructionList instructions;
    AssembleModule(module,instructions);
    if(error) {
        std::cout << "Aborting compilation due to assembler generation errors" << std::endl;
        return 0;
    }
    AsmOutput_Emit(instructions);
    return !error;
}

// Provisional module export writer recovered from 0x08070340.
#include "MLGameString.h"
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
struct ASTIndexedLVal : ASTLValExpr {
#ifdef REVCL_VUC_NATIVE_ABI
    SymbolTableEntry *field;
#else
    unsigned field;
#endif
    ASTLValExpr *base; ASTExpr *index; };
struct ASTMemberLVal : ASTLValExpr {
#ifdef REVCL_VUC_NATIVE_ABI
    SymbolTableEntry *field;
#else
    unsigned field;
#endif
    ASTLValExpr *base; };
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


template<class T> struct ASTNodeList { int length,capacity; T *entries; T &At(int i) {return entries[i];} T const &At(int i) const {return entries[i];} int Length() const {return length;} };
struct ASTDecl:ASTNode { int kind; };
struct ASTVarDecl:ASTDecl { MLGameString name; Type type; void *initializer; SymbolTableEntry *entry; };
struct ASTFuncDecl:ASTDecl { MLGameString name; ASTNodeList<ASTVarDecl*> parameters; SymbolTableEntry *entry; };
struct ASTFunctionDecl:ASTDecl { ASTFuncDecl *signature; };
struct ASTModule {

#ifdef REVCL_VUC_NATIVE_ABI
    void *vtable; int line;
#else
    unsigned header[2];
#endif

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
// Byte-exact VUC original entry point status flow.
extern bool ParseArguments(int argc, char **argv);
extern int ParseFile();
extern bool error;
int main(int argc, char **argv)
{
    if (!ParseArguments(argc, argv))
        return -1;
    ParseFile();
    if (error) return -2;
    return 0;
}
