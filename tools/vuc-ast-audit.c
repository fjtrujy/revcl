/* Optional development-only Clang declaration inventory for production VUC.
 * Build with libclang development headers; native CMake/CI needs no libclang.
 * All declarations are keyed by file and source location, not by short name.
 */
#define _POSIX_C_SOURCE 200809L
#include <clang-c/Index.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

struct Context { const char *root; int errors; };

static void print_string(CXString s)
{
    const char *p = clang_getCString(s);
    if (p) for (; *p; ++p) putchar(*p == '\t' || *p == '\n' ? ' ' : *p);
    clang_disposeString(s);
}

static void print_owner(CXCursor cursor, unsigned depth)
{
    enum CXCursorKind kind = clang_getCursorKind(cursor);
    if (depth > 20 || clang_Cursor_isNull(cursor) || kind == CXCursor_TranslationUnit) return;
    CXCursor parent = clang_getCursorSemanticParent(cursor);
    if (!clang_Cursor_isNull(parent) && clang_getCursorKind(parent) != CXCursor_TranslationUnit) {
        print_owner(parent, depth + 1);
        fputs("::", stdout);
    }
    print_string(clang_getCursorSpelling(cursor));
}

static int generic_name(const char *s)
{
    size_t n = strlen(s);
    if (!n || n <= 2 || !strcmp(s,"arg") || !strcmp(s,"tmp") || !strcmp(s,"ptr") || !strcmp(s,"val")) return 1;
    if (!strncmp(s,"field",5) || !strncmp(s,"flag",4)) {
        const char *p = s + (s[1] == 'i' ? 5 : 4);
        if (*p) { for (; *p; ++p) if (!isdigit((unsigned char)*p)) return 0; return 1; }
    }
    return !strcmp(s,"unknown") || !strcmp(s,"header") || !strcmp(s,"extra") || !strcmp(s,"reserved");
}

static enum CXChildVisitResult visit(CXCursor cursor, CXCursor parent, CXClientData data)
{
    struct Context *ctx = data;
    CXSourceLocation loc = clang_getCursorLocation(cursor);
    CXFile file = NULL;
    unsigned line, col, offset;
    enum CXCursorKind kind = clang_getCursorKind(cursor);
    (void)parent;
    if (clang_Location_isInSystemHeader(loc)) return CXChildVisit_Continue;
    clang_getSpellingLocation(loc,&file,&line,&col,&offset);
    if (file) {
        CXString filename = clang_getFileName(file);
        const char *path = clang_getCString(filename);
        size_t prefix = strlen(ctx->root);
        if (path && !strncmp(path,ctx->root,prefix) && !strncmp(path+prefix,"/vuc/src/",9)) {
            CXString name = clang_getCursorSpelling(cursor);
            const char *spelling = clang_getCString(name);
            const char *category = NULL;
            if (kind == CXCursor_FieldDecl) category = generic_name(spelling) ? "field-review" : "field";
            else if (kind == CXCursor_ParmDecl && generic_name(spelling)) category = "parameter-review";
            else if (kind == CXCursor_VarDecl && generic_name(spelling)) category = "variable-review";
            else if ((kind == CXCursor_StructDecl || kind == CXCursor_ClassDecl || kind == CXCursor_ClassTemplate) && clang_isCursorDefinition(cursor)) category = "record";
            else if (kind == CXCursor_EnumConstantDecl && generic_name(spelling)) category = "enum-review";
            if (category) {
                printf("%s\t%s:%u:%u\t",category,path+prefix+1,line,col);
                print_owner(clang_getCursorSemanticParent(cursor),0);
                putchar('\t'); print_string(clang_getCursorSpelling(cursor));
                putchar('\t');
                CXString type = clang_getTypeSpelling(clang_getCursorType(cursor));
                const char *type_name = clang_getCString(type);
                if (!type_name || !*type_name) putchar('-');
                print_string(type);
                putchar('\n');
            }
            clang_disposeString(name);
        }
        clang_disposeString(filename);
    }
    return CXChildVisit_Recurse;
}

int main(int argc, char **argv)
{
    if (argc < 3) { fprintf(stderr,"usage: %s ABSOLUTE_REPO SOURCE...\n",argv[0]); return 2; }
    struct Context ctx = {argv[1],0};
    CXIndex index = clang_createIndex(0,0);
    char include[PATH_MAX];
    if (snprintf(include,sizeof include,"-I%s/vuc/src",ctx.root) >= (int)sizeof include) return 2;
    const char *args[] = {"-x","c++","-std=gnu++98","-DREVCL_VUC_NATIVE_ABI",include,"-Wno-write-strings"};
    for (int i=2;i<argc;++i) {
        CXTranslationUnit tu = clang_parseTranslationUnit(index,argv[i],args,6,NULL,0,CXTranslationUnit_None);
        if (!tu) { fprintf(stderr,"Cannot parse %s\n",argv[i]); ctx.errors++; continue; }
        for (unsigned j=0;j<clang_getNumDiagnostics(tu);++j) {
            CXDiagnostic diag=clang_getDiagnostic(tu,j);
            if (clang_getDiagnosticSeverity(diag)>=CXDiagnostic_Error) {
                CXString text=clang_formatDiagnostic(diag,clang_defaultDiagnosticDisplayOptions());
                fprintf(stderr,"%s\n",clang_getCString(text)); clang_disposeString(text); ctx.errors++;
            }
            clang_disposeDiagnostic(diag);
        }
        clang_visitChildren(clang_getTranslationUnitCursor(tu),visit,&ctx);
        clang_disposeTranslationUnit(tu);
    }
    clang_disposeIndex(index);
    return ctx.errors ? 1 : 0;
}
