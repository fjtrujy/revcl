// Historical match-only owner for script_error (0x0806fa80).
// The neighboring pipeline bodies and lexer ABI remain reconstruction hypotheses.
// Source order is a code-generation hypothesis, not a recovered original file.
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
extern ASTModule *result;
extern yyFlexLexer *lexer;
extern int script_debug,script_line;
bool error; extern bool exportModule;
int script_parse();
void Binder_Bind(ASTModule *);
void Semant_Check(ASTModule *);
IR::Module_Data *Translate_Translate(ASTModule *);
void Canonize2_Reduce(IR::Module_Data *);
void ExportSymbols(ASTModule *);
void AssembleModule(IR::Module_Data *,InstructionList &);
void AsmOutput_Emit(InstructionList &);
int script_lex() {int token=lexer->yylex(); script_line=lexer->lineno(); return token;}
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

void script_error(const char *message)
{
    error = true;
    std::cout << currFileName;
    std::cout << "(" << script_line << "):"
              << message << std::endl;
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
