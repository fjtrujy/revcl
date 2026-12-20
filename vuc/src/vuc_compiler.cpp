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

#ifdef REVCL_VUC_NATIVE_ABI
// The LR parser's 200-entry stack does not bound left-associated expression
// trees. Subsequent recursive passes need a separate, conservative limit.
// A flat statement or parameter list does not consume nesting depth.
namespace
{
const unsigned MaxAstDepth = 256;
bool CheckDepth(const ASTExpr *, unsigned);
bool CheckDepth(const ASTStmt *, unsigned);
bool CheckDepth(const ASTDecl *, unsigned);

bool CheckDepth(const ASTFunCall *call, unsigned depth)
{
    if (!call) return true;
    if (depth > MaxAstDepth || !CheckDepth(call->callee, depth + 1)) return false;
    for (int index = 0; index < call->args.Size(); ++index)
        if (!CheckDepth(call->args[index], depth + 1)) return false;
    return true;
}

bool CheckDepth(const ASTExpr *expr, unsigned depth)
{
    if (!expr) return true;
    if (depth > MaxAstDepth) return false;
    switch (expr->kind) {
    case ASTExpr::Binary: {
        const ASTBinExpr *binary = static_cast<const ASTBinExpr *>(expr);
        return CheckDepth(binary->left, depth + 1) && CheckDepth(binary->right, depth + 1);
    }
    case ASTExpr::Unary:
        return CheckDepth(static_cast<const ASTUnExpr *>(expr)->operand, depth + 1);
    case ASTExpr::Call:
        return CheckDepth(static_cast<const ASTFunCallExpr *>(expr)->call, depth + 1);
    case ASTExpr::LValue: {
        const ASTLValExpr *lvalue = static_cast<const ASTLValExpr *>(expr);
        if (lvalue->lvalKind == ASTLValExpr::Array) {
            const ASTLValArrayExpr *array = static_cast<const ASTLValArrayExpr *>(lvalue);
            return CheckDepth(array->base, depth + 1) && CheckDepth(array->index, depth + 1);
        }
        if (lvalue->lvalKind == ASTLValExpr::Member) {
            const ASTLValMemExpr *member = static_cast<const ASTLValMemExpr *>(lvalue);
            return CheckDepth(member->base, depth + 1) && CheckDepth(member->member, depth + 1);
        }
        return true;
    }
    default: return true;
    }
}

bool CheckDepth(const ASTStmt *stmt, unsigned depth)
{
    if (!stmt) return true;
    if (depth > MaxAstDepth) return false;
    switch (stmt->kind) {
    case ASTStmt::IfStmt: {
        const ASTIfStmt *conditional = static_cast<const ASTIfStmt *>(stmt);
        return CheckDepth(conditional->condition, depth + 1) &&
               CheckDepth(conditional->body, depth + 1) && CheckDepth(conditional->otherwise, depth + 1);
    }
    case ASTStmt::DoStmt: {
        const ASTDoStmt *loop = static_cast<const ASTDoStmt *>(stmt);
        return CheckDepth(loop->condition, depth + 1) && CheckDepth(loop->body, depth + 1);
    }
    case ASTStmt::For: {
        const ASTForStmt *loop = static_cast<const ASTForStmt *>(stmt);
        return CheckDepth(loop->initial, depth + 1) && CheckDepth(loop->condition, depth + 1) &&
               CheckDepth(loop->step, depth + 1) && CheckDepth(loop->body, depth + 1);
    }
    case ASTStmt::Assign: {
        const ASTAssignStmt *assignment = static_cast<const ASTAssignStmt *>(stmt);
        return CheckDepth(assignment->left, depth + 1) && CheckDepth(assignment->right, depth + 1);
    }
    case ASTStmt::Block: {
        const ASTNodeList<ASTStmt *> &statements = static_cast<const ASTBlockStmt *>(stmt)->statements;
        for (int index = 0; index < statements.Size(); ++index)
            if (!CheckDepth(statements[index], depth + 1)) return false;
        return true;
    }
    case ASTStmt::Call:
        return CheckDepth(static_cast<const ASTFunCallStmt *>(stmt)->call, depth + 1);
    case ASTStmt::Declaration:
        return CheckDepth(static_cast<const ASTVarDeclStmt *>(stmt)->decl, depth + 1);
    case ASTStmt::Return:
        return CheckDepth(static_cast<const ASTReturnStmt *>(stmt)->value, depth + 1);
    default: return true;
    }
}

bool CheckDepth(const ASTDecl *decl, unsigned depth)
{
    if (!decl) return true;
    if (depth > MaxAstDepth) return false;
    switch (decl->kind) {
    case ASTDecl::Variable: case ASTDecl::ArrayVariable:
        return CheckDepth(static_cast<const ASTVarDecl *>(decl)->initializer, depth + 1);
    case ASTDecl::FunctionSignature: {
        const ASTNodeList<ASTVarDecl *> &parameters = static_cast<const ASTFuncDecl *>(decl)->parameters;
        for (int index = 0; index < parameters.Size(); ++index)
            if (!CheckDepth(parameters[index], depth + 1)) return false;
        return true;
    }
    case ASTDecl::Function: {
        const ASTFunctionDecl *function = static_cast<const ASTFunctionDecl *>(decl);
        return CheckDepth(function->signature, depth + 1) && CheckDepth(function->body, depth + 1);
    }
    default: return true;
    }
}

bool CheckModuleDepth(const ASTModule *module)
{
    if (!module) return false;
    for (int index = 0; index < module->constants.Size(); ++index)
        if (!CheckDepth(module->constants[index], 1)) return false;
    for (int index = 0; index < module->functions.Size(); ++index)
        if (!CheckDepth(module->functions[index], 1)) return false;
    return true;
}
} // namespace
#endif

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
#ifdef REVCL_VUC_NATIVE_ABI
    if (script_parse() != 0 || !result) error = true;
    if (!error && !CheckModuleDepth(result)) {
        error = true;
        std::cout << "Error: AST nesting exceeds the native limit of " << MaxAstDepth << "." << std::endl;
    }
#else
    script_parse();
#endif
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
