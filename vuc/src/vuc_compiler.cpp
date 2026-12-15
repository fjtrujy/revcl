#include "AST.h"
#include "CompilationStorage.h"
#include "TypeFlags.h"
// Compiler driver, module symbol export and source-file compilation.
#include <iostream>
#include "FlexLexer.h"

// Source-file compilation pipeline.
#include <fstream>
#include <iostream>
#include <vector>
#include <cstring>
#include "MLHashTable.h"

template <class T> class MLHashFun;
struct ASTModule;
namespace IR
{
struct Module_Data;
}
struct Instruction;
#include "Instruction.h"
extern char inputFileName[256], outputFileName[256];
char *currFileName = (char *)"";
static yyFlexLexer *lexer;
int script_line;
int asmBufferIndex;
char asmBuffer[65536] = {0};
inline bool init_error()
{
    return false;
}
bool error = init_error();
extern bool exportModule;
ASTModule *result;
extern int script_debug;
int script_parse();
void Binder_Bind(ASTModule *);
void Semant_Check(ASTModule *);
IR::Module_Data *Translate_Translate(ASTModule *);
void Canonize2_Reduce(IR::Module_Data *);
void ExportSymbols(ASTModule *);
void AssembleModule(IR::Module_Data *, InstructionList &);
bool AsmOutput_Emit(InstructionList &);
int script_lex()
{
    int token = lexer->yylex();
    script_line = lexer->lineno();
    return token;
}
void script_error(const char *message)
{
    error = true;
    std::cout << currFileName;
    std::cout << "(" << script_line << "):" << message << std::endl;
}

int ParseFile()
{
#ifdef REVCL_VUC_NATIVE_ABI
    CompilationStorage storage;
#endif
    currFileName = inputFileName;
    result = 0;
    std::ifstream input(inputFileName);
    if (!input.is_open())
    {
        std::cout << "File '" << inputFileName << "' could not be opened." << std::endl;
        currFileName = (char *)"";
#ifdef REVCL_VUC_NATIVE_ABI
        error = true;
#endif
        return 0;
    }
    script_debug = 0;
    script_line = 1;
    yyFlexLexer scanner(&input, 0);
    lexer = &scanner;
    script_parse();
    input.close();
    if (error)
    {
        std::cout << "Aborting compilation due to parse errors" << std::endl;
        return 0;
    }
    Binder_Bind(result);
    if (error)
    {
        std::cout << "Aborting compilation due to binding errors" << std::endl;
        return 0;
    }
    Semant_Check(result);
    if (error)
    {
        std::cout << "Aborting compilation due to semantic errors" << std::endl;
        return 0;
    }
    IR::Module_Data *module = Translate_Translate(result);
    Canonize2_Reduce(module);
    if (exportModule)
    {
        ExportSymbols(result);
#ifdef REVCL_VUC_NATIVE_ABI
        if (error) return 0;
#endif
        char *extension = std::strrchr(outputFileName, '.');
        if (extension)
            __builtin_strcpy(extension, ".i");
    }
    InstructionList instructions;
    AssembleModule(module, instructions);
    if (error)
    {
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
#include "Type.h"

#include "ASTNode.h"

#include "SymbolTableEntry.h"

#include "MatchStack.h"

#include "ASTNodeList.h"

extern char *currFileName;
extern bool error;
static inline __attribute__((always_inline)) const char *ChannelSuffix(const Type &type)
{
    unsigned mask = type.flags & TypeComponents;
    if (mask == TypeComponents)
        return "";
    MLTempString suffix(mask ? "." : "");
    suffix += MLTempString(type.flags & TypeComponentX ? "x" : "");
    suffix += MLTempString(type.flags & TypeComponentY ? "y" : "");
    suffix += MLTempString(type.flags & TypeComponentZ ? "z" : "");
    suffix += MLTempString(type.flags & TypeComponentW ? "w" : "");
    return suffix.text;
}
static inline __attribute__((always_inline)) std::ostream &WriteInt(std::ostream &out, int value)
{
    std::ios_base::fmtflags fmt = out.flags() & std::ios_base::basefield;
    if ((fmt & std::ios_base::oct) || (fmt & std::ios_base::hex))
        return out << static_cast<unsigned long>(static_cast<unsigned int>(value));
    return out << static_cast<long>(value);
}
inline __attribute__((always_inline)) std::ostream &operator<<(std::ostream &out, Type type)
{
    static const char *tn[] = {"error", "int", "bool", "float", "float4", "function", "void"};
    const bool array = (type.flags >> TypeArrayShift) & 1;
    unsigned base = type.flags & ~static_cast<unsigned>(TypeComponents | TypeArrayFlag);
    if (array)
    {
        const char *suffix = ChannelSuffix(type);
        return WriteInt(out << (type.isConstant ? "const " : "") << tn[base] << "[",
                        (int)type.arrayLength)
               << "]" << suffix;
    }
    const char *suffix = ChannelSuffix(type);
    return out << (type.isConstant ? "const " : "") << tn[base] << suffix;
}
static inline __attribute__((always_inline)) void WriteSymbols(ASTModule &obj,
                                                               std::ofstream *stream)
{
    std::ofstream &out = *stream;
    ASTModule *module = &obj;
    for (int i = 0; i < module->constants.Length(); ++i)
    {
        ASTVarDecl *variableDecl = module->constants.At(i);
        if (variableDecl)
            switch (variableDecl->kind)
            {
            case ASTDecl::Invalid:
                break;
            case ASTDecl::Variable:
            {
                {
                    ScopedNode scope(variableDecl);
                    out << "$" << variableDecl->name.c_str() << std::endl;
                    out << variableDecl->type << std::endl;
                    out << variableDecl->entry->registerName.c_str() << std::endl;
                }
                break;
            }
            }
    }
    for (int i = 0; i < module->functions.Length(); ++i)
    {
        ASTDecl *const &declaration = module->functions.At(i);
        if (declaration)
            switch (declaration->kind)
            {
            case ASTDecl::Invalid:
                break;
            case ASTDecl::Function:
            {
                ASTFunctionDecl *functionDecl = static_cast<ASTFunctionDecl *>(declaration);
                {
                    ScopedNode scope(functionDecl);
                    out << functionDecl->signature->entry->name.c_str() << std::endl;
                    out << functionDecl->signature->entry->returnType << std::endl;
                    out << functionDecl->signature->entry->params.size() << std::endl;
                    for (unsigned j = 0; j < functionDecl->signature->entry->params.size(); ++j)
                        out << functionDecl->signature->entry->params[j] << std::endl;
                }
                break;
            }
            }
    }
}
void ExportSymbols(ASTModule *module)
{
    char fileName[1024];
    strcpy(fileName, currFileName);
    char *extension = strrchr(fileName, '.');
    if (!extension)
    {
        error = true;
        std::cout << "Error: Invalid output name, cannot generate module export file.\n";
        return;
    }
    strcpy(extension, ".vum");
    std::ofstream out(fileName, std::ios::out | std::ios::trunc);
    if (out.is_open())
        WriteSymbols(*module, &out);
#ifdef REVCL_VUC_NATIVE_ABI
    out.close();
    if (!out) {
        error = true;
        std::cout << "Error: Unable to write module export file." << std::endl;
    }
#endif
}
// Byte-exact VUC original entry point status flow.
#ifdef REVCL_VUC_NATIVE_ABI
extern int ParseArguments(int argc, char **argv);
#else
extern bool ParseArguments(int argc, char **argv);
#endif
extern int ParseFile();
extern bool error;
int main(int argc, char **argv)
{
    if (!ParseArguments(argc, argv))
        return -1;
    ParseFile();
    if (error)
        return -2;
    return 0;
}
