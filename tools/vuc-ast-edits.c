/* Emit verified token edit locations from Clang's owner-qualified AST.
 * This tool only proposes edits; the source is not modified here.
 */
#define _POSIX_C_SOURCE 200809L
#include <clang-c/Index.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Context { const char *root; CXTranslationUnit tu; };
struct FieldRule { const char *owner, *old_name, *new_name; };
static const struct FieldRule field_rules[] = {
    {"ASTBinExpr","op","operatorKind"}, {"ASTUnExpr","op","operatorKind"},
    {"BinOp_Data","op","operation"}, {"UnOp_Data","op","operation"},
    {"Ref","ptr","pointer"},
    {"Type","indirect","isConstant"}, {"Type","constant","isConstant"},
    {"Type","property2","unsizedArray"}, {"Type","unsized","unsizedArray"},
    {"Type","property3","isUnsigned"}, {"Type","unsignedValue","isUnsigned"}
};
static const char *const types[]={"TypeArray","TypeUInt","TypeInt","TypeFloat4","TypeFloat",NULL};
static const char *const expressions[]={"ExprCall","ExprMemory","ExprIndexedRegister","ExprRegister","ExprUnary","ExprBinary","ExprConstant","ExprLiteral",NULL};
static const char *const binary[]={"OpLogicalOr","OpLogicalAnd","OpLessEqual","OpGreaterEqual","OpLess","OpGreater","OpNotEqual","OpEqual","OpBitwiseOr","OpBitwiseAnd","OpDivide","OpMultiply","OpSubtract","OpAdd",NULL};
static const char *const unary[]={"UnaryFloatCast","UnaryFloat4Cast","UnaryIntCast","UnaryNegate","UnaryLogicalNot",NULL};
static const char *const statements[]={"StmtInlineAsm","StmtSequence","StmtJump","StmtCall","StmtAssign","StmtFor","StmtDo","StmtIf",NULL};
static const char *const fragments[]={"FragmentImport","FragmentConstant","FragmentFunction",NULL};
struct Domain { const char *owner; const char *const *names; };
static const struct Domain domains[]={{"Type_Data",types},{"Expr_Data",expressions},{"Operator_Data",binary},{"UnOperator_Data",unary},{"Stmt_Data",statements},{"Fragment_Data",fragments}};

static int spelling_equals(CXCursor c,const char *name)
{
    CXString s=clang_getCursorSpelling(c); int result=!strcmp(clang_getCString(s),name); clang_disposeString(s); return result;
}
static void emit(struct Context *ctx,CXSourceLocation loc,const char *old_name,const char *new_name)
{
    CXFile file=NULL;unsigned line,column,offset;
    clang_getSpellingLocation(loc,&file,&line,&column,&offset);
    if (!file) return;
    CXString f=clang_getFileName(file);const char *path=clang_getCString(f);size_t n=strlen(ctx->root);
    if(path&&!strncmp(path,ctx->root,n)&&!strncmp(path+n,"/vuc/src/",9))
        printf("%s\t%u\t%s\t%s\n",path+n+1,offset,old_name,new_name);
    clang_disposeString(f);
}
static const char *const *domain(CXCursor c)
{
    if(clang_getCursorKind(c)!=CXCursor_MemberRefExpr) return NULL;
    CXCursor field=clang_getCursorReferenced(c);
    if(clang_getCursorKind(field)!=CXCursor_FieldDecl||!spelling_equals(field,"kind"))return NULL;
    CXCursor owner=clang_getCursorSemanticParent(field);
    CXCursor ns=clang_getCursorSemanticParent(owner);
    if(!spelling_equals(ns,"IR"))return NULL;
    for(size_t i=0;i<sizeof domains/sizeof domains[0];++i) if(spelling_equals(owner,domains[i].owner))return domains[i].names;
    return NULL;
}
struct Children { CXCursor cursors[12]; unsigned count; };
static enum CXChildVisitResult children(CXCursor c,CXCursor parent,CXClientData data)
{
    struct Children *v=data;(void)parent;
    if(v->count<12)v->cursors[v->count++]=c;
    return CXChildVisit_Continue;
}
static struct Children direct_children(CXCursor c)
{
    struct Children v;v.count=0;clang_visitChildren(c,children,&v);return v;
}
static CXCursor unwrap(CXCursor c)
{
    while(clang_getCursorKind(c)==CXCursor_UnexposedExpr||clang_getCursorKind(c)==CXCursor_ParenExpr) {
        struct Children v=direct_children(c);if(v.count!=1)break;c=v.cursors[0];
    }
    return c;
}
static void literal(struct Context *ctx,CXCursor c,const char *const *names)
{
    c=unwrap(c);if(clang_getCursorKind(c)!=CXCursor_IntegerLiteral)return;
    CXToken *tokens=NULL;unsigned count=0;clang_tokenize(ctx->tu,clang_getCursorExtent(c),&tokens,&count);
    if(count==1) {
        CXString s=clang_getTokenSpelling(ctx->tu,tokens[0]);const char *text=clang_getCString(s);char *end=NULL;
        long n=strtol(text,&end,0);size_t length=0;while(names[length])++length;
        if(end&&!*end&&n>=0&&(unsigned long)n<length) {
            char replacement[96];snprintf(replacement,sizeof replacement,"IR::%s",names[n]);
            emit(ctx,clang_getTokenLocation(ctx->tu,tokens[0]),text,replacement);
        }
        clang_disposeString(s);
    }
    clang_disposeTokens(ctx->tu,tokens,count);
}
struct SwitchContext { struct Context *ctx; const char *const *names; };
static enum CXChildVisitResult cases(CXCursor c,CXCursor parent,CXClientData data)
{
    struct SwitchContext *s=data;(void)parent;
    if(clang_getCursorKind(c)==CXCursor_SwitchStmt)return CXChildVisit_Continue;
    if(clang_getCursorKind(c)==CXCursor_CaseStmt){struct Children v=direct_children(c);if(v.count)literal(s->ctx,v.cursors[0],s->names);}
    return CXChildVisit_Recurse;
}
static enum CXChildVisitResult visit(CXCursor c,CXCursor parent,CXClientData data)
{
    struct Context *ctx=data;(void)parent;
    if(clang_Location_isInSystemHeader(clang_getCursorLocation(c)))return CXChildVisit_Continue;
    enum CXCursorKind kind=clang_getCursorKind(c);
    if(kind==CXCursor_FieldDecl||kind==CXCursor_MemberRefExpr||kind==CXCursor_MemberRef){
        CXCursor field=kind==CXCursor_FieldDecl?c:clang_getCursorReferenced(c);
        if(clang_getCursorKind(field)==CXCursor_FieldDecl){CXCursor owner=clang_getCursorSemanticParent(field);
            for(size_t i=0;i<sizeof field_rules/sizeof field_rules[0];++i){const struct FieldRule *r=&field_rules[i];
                if(spelling_equals(owner,r->owner)&&spelling_equals(field,r->old_name))emit(ctx,clang_getCursorLocation(c),r->old_name,r->new_name);
            }
        }
    }
    if(kind==CXCursor_BinaryOperator){
        struct Children v=direct_children(c);
        if(v.count==2){const char *const *names=domain(unwrap(v.cursors[0]));if(names)literal(ctx,v.cursors[1],names);
            names=domain(unwrap(v.cursors[1]));if(names)literal(ctx,v.cursors[0],names);}
    }
    if(kind==CXCursor_SwitchStmt){struct Children v=direct_children(c);
        if(v.count==2){const char *const *names=domain(unwrap(v.cursors[0]));if(names){struct SwitchContext s={ctx,names};clang_visitChildren(v.cursors[1],cases,&s);}}}
    return CXChildVisit_Recurse;
}
int main(int argc,char **argv)
{
    if(argc<3)return 2;
    CXIndex index=clang_createIndex(0,0);char inc[4096];snprintf(inc,sizeof inc,"-I%s/vuc/src",argv[1]);
    const char *args[]={"-x","c++","-std=gnu++98","-DREVCL_VUC_NATIVE_ABI",inc,"-Wno-write-strings"};int errors=0;
    for(int i=2;i<argc;++i){CXTranslationUnit tu=clang_parseTranslationUnit(index,argv[i],args,6,NULL,0,CXTranslationUnit_None);if(!tu){errors++;continue;}
        for(unsigned j=0;j<clang_getNumDiagnostics(tu);++j){CXDiagnostic d=clang_getDiagnostic(tu,j);if(clang_getDiagnosticSeverity(d)>=CXDiagnostic_Error){CXString s=clang_formatDiagnostic(d,clang_defaultDiagnosticDisplayOptions());fprintf(stderr,"%s\n",clang_getCString(s));clang_disposeString(s);errors++;}clang_disposeDiagnostic(d);}
        struct Context ctx={argv[1],tu};clang_visitChildren(clang_getTranslationUnitCursor(tu),visit,&ctx);clang_disposeTranslationUnit(tu);}
    clang_disposeIndex(index);return errors?1:0;
}
