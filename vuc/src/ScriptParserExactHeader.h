#include "TypeFlags.h"
#include "CompilationStorage.h"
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
extern "C" long __strtol_internal(const char *, char **, int, int);
#ifdef REVCL_VUC_NATIVE_ABI
#include "NativeNumeric.h"
#include <climits>
#endif
static inline unsigned ParserArrayLength(const char *text)
{
#ifdef REVCL_VUC_NATIVE_ABI
    unsigned length;
    if (!NativeNumeric::ParseUInt(text, length) || length > INT_MAX) {
        script_error("Invalid array length");
        return 0;
    }
    return length;
#else
    return __strtol_internal(text, 0, 10, 0);
#endif
}
#include "Type.h"

#include "ASTNodeList.h"
#include "ASTNode.h"
#include "AST.h"
extern ASTModule *result;
template <class T> static inline T *node(void *value)
{
    return static_cast<T *>(value);
}

union ParserValue
{
    void *value;
    char *text;
    Type *type;
    ASTExpr *expr;
    ASTLValExpr *lval;
    ASTStmt *stmt;
    ASTDecl *decl;
    ASTVarDecl *var;
    ASTFuncDecl *func;
    ASTDecl *function;
    ASTFunCall *call;
    ASTNodeList<ASTExpr *> *exprs;
    ASTNodeList<ASTStmt *> *stmts;
    ASTNodeList<ASTVarDecl *> *vars;
    ASTNodeList<ASTDecl *> *functions;
    ASTNodeList<MLGameString> *imports;
};

// GCC 3.2's peep2_find_free_register keeps a TU-static search_ofs counter across functions.
// Two prior peep2 register splits align search_ofs with the original ScriptParser TU.
#ifndef VUC_SCRIPT_PARSER_FULL_UNIT
extern volatile int g_script_parser_peep2_0, g_script_parser_peep2_1;
void ScriptParserPeephole2PhaseAnchor()
{
    g_script_parser_peep2_0 = 10;
    g_script_parser_peep2_1 = 11;
}
#endif
