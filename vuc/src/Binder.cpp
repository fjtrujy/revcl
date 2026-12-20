#include "CompilationStorage.h"
#include "AST.h"
#include "TypeFlags.h"
// Symbol binding, stream reader, globals and template instantiations.
#ifdef REVCL_VUC_NATIVE_ABI
#include <cstring>
#include <string>
#include <cerrno>
#include <climits>
#include <set>
#include <cctype>
#endif
#include <fstream>
#include <iostream>
#include "MLHashTable.h"
#include "MLHashFunGameString.h"
#include <vector>
#include "MLGameString.h"

#include "ASTNode.h"

struct ASTExpr;
struct ASTLValExpr;
struct ASTFunCall;

#include "ASTNodeList.h"

#include "Type.h"

#include <cstdlib>
inline std::istream &operator>>(std::istream &input, Type &type)
{
    // Original static-local symbol spelling is retained for ELF identity.
    static const char *tn[] = {"error", "int", "bool", "float", "float4", "function", "void"};
    Type temporary(ASTTypeError, Type::FromBinding);
#ifdef REVCL_VUC_NATIVE_ABI
    std::string typeText;
    type = temporary;
    if (!(input >> typeText)) return input;
    if (typeText == "const") {
        type.isConstant = 1;
        if (!(input >> typeText)) return input;
    }
    const char *text = typeText.c_str();
#else
    char text[1024];
    type = temporary;
    input >> text;
    if (std::strcmp(text, "const") == 0)
    {
        type.isConstant = 1;
        input >> text;
    }
#endif
#ifdef REVCL_VUC_NATIVE_ABI
    // Match complete type names, followed only by the optional array and
    // component suffixes emitted by the module writer.
    std::string::size_type cursor = typeText.find_first_of("[.");
    const std::string base = typeText.substr(0, cursor);
    for (unsigned kind = ASTTypeInt; kind <= ASTTypeVoid; ++kind)
        if (kind != ASTTypeFunction && base == tn[kind]) type.flags = kind;
    if (type.flags == ASTTypeError) {
        input.setstate(std::ios::failbit);
        return input;
    }
    if (type.flags == ASTTypeFloat4) type.flags = TypeFloat4WithComponents;
    if (cursor != std::string::npos && typeText[cursor] == '[') {
        const std::string::size_type close = typeText.find(']', cursor + 1);
        if (close == std::string::npos || type.flags == ASTTypeVoid) {
            input.setstate(std::ios::failbit);
            return input;
        }
        const std::string lengthText = typeText.substr(cursor + 1, close - cursor - 1);
        unsigned long length = 0;
        if (!lengthText.empty()) {
            char *end = 0;
            errno = 0;
            length = std::strtoul(lengthText.c_str(), &end, 10);
            if (lengthText.find_first_not_of("0123456789") != std::string::npos ||
                *end || errno == ERANGE || length > INT_MAX) {
                input.setstate(std::ios::failbit);
                return input;
            }
        }
        type.flags |= TypeArrayFlag;
        type.arrayLength = static_cast<unsigned>(length);
        type.unsizedArray = type.arrayLength == 0;
        cursor = close + 1;
    }
    if (cursor != std::string::npos && cursor < typeText.size()) {
        // Module types encode the original XYZW mask in an ordered suffix.
        unsigned mask = 0;
        const char *components = "xyzw";
        int previous = -1;
        if (!(type.flags & TypeComponents) || typeText[cursor++] != '.' || cursor == typeText.size()) {
            input.setstate(std::ios::failbit);
            return input;
        }
        for (; cursor < typeText.size(); ++cursor) {
            const char *component = std::strchr(components, typeText[cursor]);
            if (!component || component - components <= previous) {
                input.setstate(std::ios::failbit);
                return input;
            }
            previous = static_cast<int>(component - components);
            mask |= TypeComponentX << previous;
        }
        type.flags = (type.flags & ~static_cast<unsigned>(TypeComponents)) | mask;
    }
#else
    for (unsigned i = 0; i <= ASTTypeVoid; ++i)
        if (std::strstr(text, tn[i]))
            type.flags = i;
    if (type.flags == ASTTypeFloat4)
        type.flags = TypeFloat4WithComponents;
    char *left = std::strchr(text, '[');
    if (left)
    {
        type.flags |= TypeArrayFlag;
        char *right = std::strchr(text, ']');
        *right = 0;
        type.arrayLength = std::atoi(left + 1);
        if (type.arrayLength == 0)
            type.unsizedArray = 1;
    }
#endif
    type.isParameter = 1;
    if (std::strstr(text, "const"))
        type.isConstant = 0;
    type.componentBits = 0;
    return input;
}
#include "SymbolTableEntry.h"

#include "SymbolTable.h"
typedef SymbolScope Scope;

struct ASTFunCall;

extern SymbolTable float4MemSymbols;

#include "MatchStack.h"

extern char *currFileName;
extern bool error;
void Bind(ASTDecl *, SymbolTable &);
void Bind(ASTStmt *, SymbolTable &);
void Bind(ASTExpr *, SymbolTable &);
SymbolTableEntry *Bind(ASTLValExpr *, SymbolTable &);
void Bind(ASTFunCall *, SymbolTable &);
template <class T> void Bind(ASTNodeList<T> &, SymbolTable &);
void BindInlineAsm(ASTAsmStmt *, SymbolTable &);
static inline void ReportDuplicate(const MLGameString &identifier)
{
    const char *name = identifier.c_str();
    error = true;
    std::cout << currFileName;
    std::cout << "(" << matchStack[matchStack.Size() - 1]->line << "): symbol '" << name
              << "' already defined in scope" << std::endl;
}

#include "Instruction.h"

static inline __attribute__((always_inline)) SymbolTableEntry *
FindOrCreate(SymbolTable &symbols, const MLGameString &name)
{
    SymbolTableEntry *entry = symbols.Find(name, true);
    if (entry)
    {
        ReportDuplicate(name);
        return entry;
    }
    entry = VUC_OWN(new SymbolTableEntry(Type(ASTTypeError, Type::FromBinding), name));
    symbols.Enter(name, entry);
    return entry;
}

struct BuiltinIDString : MLGameString
{
    BuiltinIDString(const char *identifier, bool temporary) : MLGameString(identifier, temporary)
    {
    }
};
bool exportModule;
static BuiltinIDString enclosingFunID("@@enclosing_function", true),
    enclosingLoopID("@@enclosing_loop", true);
SymbolTable float4MemSymbols;

void Bind(ASTFunCall *call, SymbolTable &symbols)
{
    Bind(call->callee, symbols);
    Bind(call->args, symbols);
    if (call->callee->entry != symbols.Find(enclosingFunID, false))
        return;
    const char *functionName = call->callee->entry->name.c_str();
    error = true;
    std::cout << currFileName;
    std::cout << "(" << matchStack[matchStack.Size() - 1]->line << "): function '" << functionName
              << "' uses recursion! Recursion is forbidden in VUC!" << std::endl;
}

static inline void ReportUndefined(const MLGameString &identifier)
{
    const char *name = identifier.c_str();
    error = true;
    std::cout << currFileName;
    std::cout << "(" << matchStack[matchStack.Size() - 1]->line << "): symbol '" << name
              << "' not defined" << std::endl;
}

void Bind(ASTStmt *node, SymbolTable &symbols)
{
    if (!node)
        return;
    switch (node->kind)
    {
    case ASTStmt::Invalid:
        return;
    case ASTStmt::IfStmt:
    {
        ScopedNode scope(node);
        ASTIfStmt *conditional = static_cast<ASTIfStmt *>(node);
        Bind(conditional->condition, symbols);
        Bind(conditional->body, symbols);
        if (conditional->otherwise)
            Bind(conditional->otherwise, symbols);
        break;
    }
    case ASTStmt::DoStmt:
    {
        ScopedNode scope(node);
        ASTDoStmt *doLoop = static_cast<ASTDoStmt *>(node);
        symbols.BeginScope();
        doLoop->loop =
            VUC_OWN(new SymbolTableEntry(Type(ASTTypeError, Type::FromBinding), enclosingLoopID));
        symbols.Enter(enclosingLoopID, doLoop->loop);
        Bind(doLoop->condition, symbols);
        Bind(doLoop->body, symbols);
        symbols.EndScope();
        break;
    }
    case ASTStmt::For:
    {
        ScopedNode scope(node);
        ASTForStmt *forLoop = static_cast<ASTForStmt *>(node);
        symbols.BeginScope();
        forLoop->loop =
            VUC_OWN(new SymbolTableEntry(Type(ASTTypeError, Type::FromBinding), enclosingLoopID));
        symbols.Enter(enclosingLoopID, forLoop->loop);
        Bind(forLoop->initial, symbols);
        Bind(forLoop->condition, symbols);
        Bind(forLoop->step, symbols);
        Bind(forLoop->body, symbols);
        symbols.EndScope();
        break;
    }
    case ASTStmt::Assign:
    {
        ScopedNode scope(node);
        ASTAssignStmt *assignment = static_cast<ASTAssignStmt *>(node);
        Bind(assignment->left, symbols);
        Bind(assignment->right, symbols);
        break;
    }
    case ASTStmt::Block:
    {
        ScopedNode scope(node);
        symbols.BeginScope();
        Bind(static_cast<ASTBlockStmt *>(node)->statements, symbols);
        symbols.EndScope();
        break;
    }
    case ASTStmt::Call:
    {
        ScopedNode scope(node);
        Bind(static_cast<ASTFunCallStmt *>(node)->call, symbols);
        break;
    }
    case ASTStmt::Declaration:
    {
        ScopedNode scope(node);
        Bind(static_cast<ASTVarDeclStmt *>(node)->decl, symbols);
        break;
    }
    case ASTStmt::Return:
    {
        ScopedNode scope(node);
        ASTReturnStmt *returnStatement = static_cast<ASTReturnStmt *>(node);
        SymbolTableEntry *entry = symbols.Find(enclosingFunID, false);
        if (!entry)
            ReportUndefined(enclosingFunID);
        returnStatement->function = entry;
        Bind(returnStatement->value, symbols);
        break;
    }
    case ASTStmt::Break:
    {
        ScopedNode scope(node);
        SymbolTableEntry *entry = symbols.Find(enclosingLoopID, false);
        if (!entry)
            ReportUndefined(enclosingLoopID);
        static_cast<ASTBreakStmt *>(node)->loop = entry;
        break;
    }
    case ASTStmt::InlineAsm:
    {
        ScopedNode scope(node);
        BindInlineAsm(static_cast<ASTAsmStmt *>(node), symbols);
    }
        return;
    }
}

void Bind(ASTExpr *node, SymbolTable &symbols)
{
    if (!node)
        return;
    switch (node->kind)
    {
    case ASTExpr::Invalid:
        return;
    case ASTExpr::Binary:
    {
        ScopedNode scope(node);
        ASTBinExpr *binary = static_cast<ASTBinExpr *>(node);
        Bind(binary->left, symbols);
        Bind(binary->right, symbols);
        break;
    }
    case ASTExpr::Unary:
    {
        ScopedNode scope(node);
        Bind(static_cast<ASTUnExpr *>(node)->operand, symbols);
        break;
    }
    case ASTExpr::Constant:
    {
        ScopedNode scope(node);
        break;
    }
    case ASTExpr::LValue:
    {
        ScopedNode scope(node);
        Bind(static_cast<ASTLValExpr *>(node), symbols);
        break;
    }
    case ASTExpr::Call:
    {
        ScopedNode scope(node);
        Bind(static_cast<ASTFunCallExpr *>(node)->call, symbols);
    }
        return;
    }
}

SymbolTableEntry *Bind(ASTLValExpr *node, SymbolTable &symbols)
{
    if (node)
    {
        int kind = node->lvalKind;
        switch (kind)
        {
        case ASTLValExpr::Identifier:
        {
            ScopedNode scope(node);
            ASTLValIDExpr *identifierExpr = static_cast<ASTLValIDExpr *>(node);
            SymbolTableEntry *entry = symbols.Find(identifierExpr->name, false);
            if (!entry)
            {
                const char *name = identifierExpr->name.c_str();
                error = true;
                std::cout << currFileName;
                std::cout << "(" << matchStack[matchStack.Size() - 1]->line << "): symbol '" << name
                          << "' not defined" << std::endl;
            }
            node->entry = entry;
            return entry;
        }
        case ASTLValExpr::Array:
        {
            ScopedNode scope(node);
            ASTLValArrayExpr *array = static_cast<ASTLValArrayExpr *>(node);
            node->entry = Bind(array->base, symbols);
            Bind(array->index, symbols);
            return node->entry;
        }
        case ASTLValExpr::Member:
        {
            ScopedNode scope(node);
            ASTLValMemExpr *member = static_cast<ASTLValMemExpr *>(node);
            Bind(member->base, symbols);
            return node->entry = Bind(member->member, float4MemSymbols);
        }
        case ASTLValExpr::InvalidLValue:
        default:
            break;
        }
    }
    return 0;
}

void Bind(ASTDecl *node, SymbolTable &symbols)
{
    if (!node)
        return;
    switch (node->kind)
    {
    case ASTDecl::Invalid:
        return;
    case ASTDecl::Variable:
    {
        ScopedNode scope(node);
        ASTVarDecl *variableDecl = static_cast<ASTVarDecl *>(node);
        SymbolTableEntry *entry = FindOrCreate(symbols, variableDecl->name);
        variableDecl->entry = entry;
        const MLGameString &identifier = entry->name;
        entry->registerName = InstructionList::GenTmp(identifier.c_str());
        if (variableDecl->initializer)
            Bind(variableDecl->initializer, symbols);
        break;
    }
    case ASTDecl::ArrayVariable:
    {
        ScopedNode scope(node);
        ASTArrayVarDecl *arrayDecl = static_cast<ASTArrayVarDecl *>(node);
        SymbolTableEntry *entry = FindOrCreate(symbols, arrayDecl->name);
        arrayDecl->entry = entry;
        if (arrayDecl->initializer)
            Bind(arrayDecl->initializer, symbols);
        break;
    }
    case ASTDecl::FunctionSignature:
    {
        ScopedNode scope(node);
        ASTFuncDecl *signature = static_cast<ASTFuncDecl *>(node);
        SymbolTableEntry *entry = FindOrCreate(symbols, signature->name);
        signature->entry = entry;
        symbols.BeginScope();
        Bind(signature->parameters, symbols);
        symbols.EndScope();
        break;
    }
    case ASTDecl::Function:
    {
        ScopedNode scope(node);
        ASTFunctionDecl *functionDecl = static_cast<ASTFunctionDecl *>(node);
        Bind(functionDecl->signature, symbols);
        symbols.BeginScope();
        symbols.Enter(enclosingFunID, functionDecl->signature->entry);
        functionDecl->signature->result = VUC_OWN(new SymbolTableEntry(
            Type(functionDecl->signature->entry->returnType), ASTReturnStmt::regName));
        symbols.Enter(ASTReturnStmt::regName, functionDecl->signature->result);
        Bind(functionDecl->signature->parameters, symbols);
        Bind(functionDecl->body, symbols);
        symbols.EndScope();
    }
        return;
    }
}

bool TryOpenFile(const char *path)
{
    std::ifstream input(path);
    if (!input.fail())
        return true;
    return false;
}
extern char inputPath[];
extern bool error;
bool TryOpenFile(const char *);
#ifdef REVCL_VUC_NATIVE_ABI
static bool ValidModuleIdentifier(const std::string &identifier)
{
    if (identifier.empty() || !std::isalpha(static_cast<unsigned char>(identifier[0]))) return false;
    for (std::string::size_type index = 1; index < identifier.size(); ++index)
        if (!std::isalnum(static_cast<unsigned char>(identifier[index])) && identifier[index] != '_') return false;
    return true;
}
#endif
void Bind(MLGameString &name, SymbolTable &symbols)
{
    std::ifstream input;
    MLTempString path("%s%s.vum", inputPath, name.c_str());
    if (TryOpenFile(path.text))
        input.open(path.text);
    else
    {
        MLTempString local("%s.vum", name.c_str());
        if (TryOpenFile(local.text))
            input.open(local.text);
        else
        {
            const char *module = name.c_str();
            error = true;
            std::cout << "Error: Module '";
            std::cout << module << "' does not exist!" << std::endl;
            return;
        }
    }
#ifdef REVCL_VUC_NATIVE_ABI
    std::string token;
    std::set<std::string> identifiers;
    while (input >> token) {
        const std::string identifierText = token[0] == '$' ? token.substr(1) : token;
        if (!ValidModuleIdentifier(identifierText) || !identifiers.insert(identifierText).second) goto malformed;
        if (token[0] == '$') {
            Type type(ASTTypeError, Type::FromBinding);
            std::string reg;
            if (!(input >> type >> reg) || type.flags == ASTTypeVoid) goto malformed;
            type.isParameter = false;
            MLGameString identifier(token.c_str()+1, false);
            SymbolTableEntry *entry = VUC_OWN(new SymbolTableEntry(Type(type), identifier));
            entry->registerName = MLGameString(reg.c_str(), false);
            symbols.Enter(identifier, entry);
        } else {
            Type result(ASTTypeError, Type::FromBinding);
            std::vector<Type> params;
            int count = 0;
            if (!(input >> result >> count) || count < 0 || (result.flags & TypeArrayFlag)) goto malformed;
            for (int index=0; index<count; ++index) {
                Type type(ASTTypeError, Type::FromBinding);
                if (!(input >> type) || type.flags == ASTTypeVoid) goto malformed;
                params.push_back(type);
            }
            MLGameString identifier(token.c_str(), false);
            SymbolTableEntry *entry = VUC_OWN(new SymbolTableEntry(
                Type(ASTTypeFunction, Type::FromBinding), identifier, params));
            entry->returnType = Type(result);
            symbols.Enter(identifier, entry);
        }
    }
    if (input.eof() && !input.bad()) return;
malformed:
    error = true;
    std::cout << "Error: Invalid module '" << name.c_str() << "'." << std::endl;
#else
    char token[1024];
    while (!input.eof())
    {
        input >> token;
        if (token[0] == '$')
        {
            Type type(ASTTypeError, Type::FromBinding);
            input >> type;
            type.isParameter = false;
            char reg[1024];
            input >> reg;
            SymbolTableEntry *entry =
                VUC_OWN(new SymbolTableEntry(Type(type), MLGameString(token + 1, false)));
            entry->registerName = MLGameString(reg, false);
            symbols.Enter(MLGameString(token + 1, false), entry);
        }
        else if (!input.eof())
        {
            Type result(ASTTypeError, Type::FromBinding);
            std::vector<Type> params;
            int count;
            input >> result;
            input >> count;
            for (int i = 0; i < count; ++i)
            {
                Type type(ASTTypeError, Type::FromBinding);
                input >> type;
                params.push_back(type);
            }
            SymbolTableEntry *entry = VUC_OWN(new SymbolTableEntry(
                Type(ASTTypeFunction, Type::FromBinding), MLGameString(token, false), params));
            entry->returnType = Type(result);
            symbols.Enter(MLGameString(token, false), entry);
        }
    }
#endif
}
void AddFloat4Members(SymbolTable &table)
{
    SymbolTableEntry *entry;
    entry = VUC_OWN(
        new SymbolTableEntry(Type(ASTTypeFloat, Type::FromBinding), MLGameString("x", false)));
    entry->type.componentBits = TypeComponentX;
    table.Enter(MLGameString("x", false), entry);
    entry = VUC_OWN(
        new SymbolTableEntry(Type(ASTTypeFloat, Type::FromBinding), MLGameString("y", false)));
    entry->type.componentBits = TypeComponentY;
    table.Enter(MLGameString("y", false), entry);
    entry = VUC_OWN(
        new SymbolTableEntry(Type(ASTTypeFloat, Type::FromBinding), MLGameString("z", false)));
    entry->type.componentBits = TypeComponentZ;
    table.Enter(MLGameString("z", false), entry);
    entry = VUC_OWN(
        new SymbolTableEntry(Type(ASTTypeFloat, Type::FromBinding), MLGameString("w", false)));
    entry->type.componentBits = TypeComponentW;
    table.Enter(MLGameString("w", false), entry);
    entry = VUC_OWN(new SymbolTableEntry(
        Type(ASTTypeFloat4 | TypeComponentX | TypeComponentY, Type::FromBinding),
        MLGameString("xy", false)));
    table.Enter(MLGameString("xy", false), entry);
    entry = VUC_OWN(new SymbolTableEntry(
        Type(ASTTypeFloat4 | TypeComponentX | TypeComponentZ, Type::FromBinding),
        MLGameString("xz", false)));
    table.Enter(MLGameString("xz", false), entry);
    entry = VUC_OWN(new SymbolTableEntry(
        Type(ASTTypeFloat4 | TypeComponentX | TypeComponentW, Type::FromBinding),
        MLGameString("xw", false)));
    table.Enter(MLGameString("xw", false), entry);
    entry = VUC_OWN(new SymbolTableEntry(
        Type(ASTTypeFloat4 | TypeComponentY | TypeComponentZ, Type::FromBinding),
        MLGameString("yz", false)));
    table.Enter(MLGameString("yz", false), entry);
    entry = VUC_OWN(new SymbolTableEntry(
        Type(ASTTypeFloat4 | TypeComponentY | TypeComponentW, Type::FromBinding),
        MLGameString("yw", false)));
    table.Enter(MLGameString("yw", false), entry);
    entry = VUC_OWN(new SymbolTableEntry(
        Type(ASTTypeFloat4 | TypeComponentZ | TypeComponentW, Type::FromBinding),
        MLGameString("zw", false)));
    table.Enter(MLGameString("zw", false), entry);
    entry = VUC_OWN(new SymbolTableEntry(
        Type(ASTTypeFloat4 | TypeComponentX | TypeComponentY | TypeComponentZ, Type::FromBinding),
        MLGameString("xyz", false)));
    table.Enter(MLGameString("xyz", false), entry);
    entry = VUC_OWN(new SymbolTableEntry(
        Type(ASTTypeFloat4 | TypeComponentX | TypeComponentY | TypeComponentW, Type::FromBinding),
        MLGameString("xyw", false)));
    table.Enter(MLGameString("xyw", false), entry);
    entry = VUC_OWN(new SymbolTableEntry(
        Type(ASTTypeFloat4 | TypeComponentX | TypeComponentZ | TypeComponentW, Type::FromBinding),
        MLGameString("xzw", false)));
    table.Enter(MLGameString("xzw", false), entry);
    entry = VUC_OWN(new SymbolTableEntry(
        Type(ASTTypeFloat4 | TypeComponentY | TypeComponentZ | TypeComponentW, Type::FromBinding),
        MLGameString("yzw", false)));
    table.Enter(MLGameString("yzw", false), entry);
    entry = VUC_OWN(new SymbolTableEntry(Type(TypeFloat4WithComponents, Type::FromBinding),
                                         MLGameString("xyzw", false)));
    table.Enter(MLGameString("xyzw", false), entry);
}

extern bool exportModule;
void Binder_Bind(ASTModule *module)
{
    float4MemSymbols.BeginScope();
    AddFloat4Members(float4MemSymbols);
    SymbolTable table;
    table.BeginScope();
    Bind(module->imports, table);
    Bind(module->constants, table);
    Bind(module->functions, table);
    MLGameString mainName("main", false);
    if (!table.Find(mainName, false))
        exportModule = true;
    table.EndScope();
    float4MemSymbols.EndScope();
}

template <class T> void Bind(ASTNodeList<T> &list, SymbolTable &symbols)
{
    for (int i = 0; i < list.Size(); ++i)
        Bind(list[i], symbols);
}

#include <cstring>
