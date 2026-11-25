// Provisional original file compilation pipeline (0x0806fb30).
#include <fstream>
#include <iostream>
#include <vector>
#include <cstring>
#include "../src/MLHashTable.h"
template<class T> class MLHashFun;
struct ASTModule;
namespace IR { struct Module_Data; }
struct Instruction;
class InstructionList {
    std::vector<Instruction *> instructions;
    MLHashTable<int,int,MLHashFun<int>,513> sourceLines;
};
class yyFlexLexer {
public:
    virtual ~yyFlexLexer();
    yyFlexLexer(std::istream *,std::ostream *);
private:
    unsigned char scannerState[116];
};
extern char inputFileName[256],outputFileName[256];
extern const char *currFileName;
extern ASTModule *result;
extern yyFlexLexer *lexer;
extern int script_debug,script_line;
extern bool error,exportModule;
int script_parse();
void Binder_Bind(ASTModule *);
void Semant_Check(ASTModule *);
IR::Module_Data *Translate_Translate(ASTModule *);
void Canonize2_Reduce(IR::Module_Data *);
void ExportSymbols(ASTModule *);
void AssembleModule(IR::Module_Data *,InstructionList &);
void AsmOutput_Emit(InstructionList &);
int ParseFile()
{
    currFileName=inputFileName;
    result=0;
    std::ifstream input(inputFileName);
    if (!input.is_open()) {
        std::cout << "File '" << inputFileName << "' could not be opened." << std::endl;
        currFileName="";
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
