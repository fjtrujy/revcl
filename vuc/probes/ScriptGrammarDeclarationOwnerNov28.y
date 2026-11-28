%{
#include "ScriptParserDeclarationOwnerNov28.h"
#define YYSTYPE void*
#define YYMAXDEPTH 200
#define YYERROR_VERBOSE 1
%} %debug %token T_IF T_DO T_FOR
%token T_BEGIN
%token T_END
%token T_ELSE
%token T_THEN
%token T_VAR
%token T_ASSIGN
%token T_ADD_ASSIGN
%token T_SUB_ASSIGN
%token T_MUL_ASSIGN
%token T_FNUM
%token T_BNUM
%token T_INUM
%token T_ID
%token T_FLOAT
%token T_FLOAT4
%token T_INT
%token T_UINT
%token T_BOOL
%token T_VOID
%token T_EOL
%token T_EOF
%token T_WHILE
%token T_RETURN
%token T_IMPORT
%token T_CONST
%token T_BREAK
%token T_PLUSPLUS
%token T_MINUSMINUS
%token T_ASM
%left T_EQ T_NEQ
%left T_OR
%left T_AND
%right T_NEG
%nonassoc '>' '<' T_GTE T_LTE
%left '+' '-'
%left '*' '/'
%left '&' '|'
%right T_UMINUS
%left '.' '[' ']' '!' '(' ')' ';' ','
%%


























































program : import_list const_decl_list fn_decl_list { result = new ASTModule(*node<ASTNodeList<MLGameString> >($1), *node<ASTNodeList<ASTVarDecl *> >($2), *node<ASTNodeList<ASTFunctionDecl *> >($3)); } ;


type : T_INT { $$=new Type(1); }
  | T_UINT { $$=new Type(1); node<Type>($$)->unsignedValue=true; }
  | T_BOOL { $$=new Type(2); }
  | T_VOID { $$=new Type(6); }
  | T_FLOAT { $$=new Type(3); }
  | T_FLOAT4 { $$=new Type(4); } ;


expr : T_FNUM { $$=new ASTConstValExpr(Type(3),script_line,MLGameString(node<char>($1),false)); }
  | T_BNUM { $$=new ASTConstValExpr(Type(2),script_line,MLGameString(node<char>($1),false)); }
  | T_INUM { $$=new ASTConstValExpr(Type(1),script_line,MLGameString(node<char>($1),false)); }
  | lvalue { $$=$1; }
  | expr T_EQ expr { $$=new ASTBinExpr(node<ASTExpr>($1),node<ASTExpr>($3),4); }
  | expr T_NEQ expr { $$=new ASTBinExpr(node<ASTExpr>($1),node<ASTExpr>($3),5); }
  | expr T_AND expr { $$=new ASTBinExpr(node<ASTExpr>($1),node<ASTExpr>($3),10); }
  | expr T_OR expr { $$=new ASTBinExpr(node<ASTExpr>($1),node<ASTExpr>($3),11); }
  | expr T_GTE expr { $$=new ASTBinExpr(node<ASTExpr>($1),node<ASTExpr>($3),8); }
  | expr T_LTE expr { $$=new ASTBinExpr(node<ASTExpr>($1),node<ASTExpr>($3),9); }
  | expr '>' expr { $$=new ASTBinExpr(node<ASTExpr>($1),node<ASTExpr>($3),6); }
  | expr '<' expr { $$=new ASTBinExpr(node<ASTExpr>($1),node<ASTExpr>($3),7); }
  | expr '*' expr { $$=new ASTBinExpr(node<ASTExpr>($1),node<ASTExpr>($3),2); }
  | expr '/' expr { $$=new ASTBinExpr(node<ASTExpr>($1),node<ASTExpr>($3),3); }
  | expr '+' expr { $$=new ASTBinExpr(node<ASTExpr>($1),node<ASTExpr>($3),0); }
  | expr '-' expr { $$=new ASTBinExpr(node<ASTExpr>($1),node<ASTExpr>($3),1); }
  | expr '&' expr { $$=new ASTBinExpr(node<ASTExpr>($1),node<ASTExpr>($3),12); }
  | expr '|' expr { $$=new ASTBinExpr(node<ASTExpr>($1),node<ASTExpr>($3),13); }
  | '-' expr %prec T_UMINUS { $$=new ASTUnExpr(node<ASTExpr>($2),1); }
  | '!' expr %prec T_NEG { $$=new ASTUnExpr(node<ASTExpr>($2),0); }
  | T_INT '(' expr ')' { $$=new ASTUnExpr(node<ASTExpr>($3),2); }
  | T_FLOAT '(' expr ')' { $$=new ASTUnExpr(node<ASTExpr>($3),3); }
  | T_FLOAT4 '(' expr ')' { $$=new ASTUnExpr(node<ASTExpr>($3),4); }
  | '(' expr ')' { $$=$2; }
  | func_call { $$=new ASTFunCallExpr(node<ASTFunCall>($1)); } ;


lvalue : T_ID { $$=new ASTLValIDExpr(script_line,MLGameString(node<char>($1),false)); }
  | lvalue '[' expr ']' { $$=new ASTLValArrayExpr(node<ASTLValExpr>($1),node<ASTExpr>($3)); }
  | lvalue '.' T_ID { $$=new ASTLValMemExpr(node<ASTLValExpr>($1),new ASTLValIDExpr(script_line,MLGameString(node<char>($3),false))); } ;


stmt : T_IF '(' expr ')' stmt { $$=new ASTIfStmt(node<ASTExpr>($3),node<ASTStmt>($5)); }
  | T_IF '(' expr ')' stmt T_ELSE stmt { $$=new ASTIfStmt(node<ASTExpr>($3),node<ASTStmt>($5),node<ASTStmt>($7)); }
  | T_WHILE '(' expr ')' stmt { $$=new ASTForStmt(0,node<ASTExpr>($3),0,node<ASTStmt>($5)); }
  | T_DO stmt T_WHILE '(' expr ')' ';' { $$=new ASTDoStmt(node<ASTExpr>($5),node<ASTStmt>($2)); }
  | assign_stmt ';' { $$=$1; }
  | for_stmt { $$=$1; }
  | block { $$=$1; }
  | func_call ';' { $$=new ASTFunCallStmt(node<ASTFunCall>($1)); }
  | var_decl { $$=new ASTVarDeclStmt(node<ASTDecl>($1)); }
  | T_RETURN expr ';' { $$=new ASTReturnStmt(script_line,new ASTAssignStmt(new ASTLValIDExpr(script_line,ASTReturnStmt::regName),node<ASTExpr>($2))); }
  | T_RETURN ';' { $$=new ASTReturnStmt(script_line); }
  | T_BREAK ';' { $$=new ASTBreakStmt(script_line); }
  | T_ASM { $$=new ASTAsmStmt(script_line,asmBuffer); } ;


assign_stmt : lvalue T_ASSIGN expr { $$=new ASTAssignStmt(node<ASTLValExpr>($1),node<ASTExpr>($3)); }
  | lvalue T_ADD_ASSIGN expr { $$=new ASTAssignStmt(node<ASTLValExpr>($1),new ASTBinExpr(node<ASTExpr>($1),node<ASTExpr>($3),0)); }
  | lvalue T_SUB_ASSIGN expr { $$=new ASTAssignStmt(node<ASTLValExpr>($1),new ASTBinExpr(node<ASTExpr>($1),node<ASTExpr>($3),1)); }
  | lvalue T_MUL_ASSIGN expr { $$=new ASTAssignStmt(node<ASTLValExpr>($1),new ASTBinExpr(node<ASTExpr>($1),node<ASTExpr>($3),2)); }
  | lvalue T_PLUSPLUS { $$=new ASTAssignStmt(node<ASTLValExpr>($1),new ASTBinExpr(node<ASTExpr>($1),new ASTConstValExpr(Type(1),script_line,MLGameString("1",false)),0)); }
  | T_PLUSPLUS lvalue { $$=new ASTAssignStmt(node<ASTLValExpr>($2),new ASTBinExpr(node<ASTExpr>($2),new ASTConstValExpr(Type(1),script_line,MLGameString("1",false)),0)); }
  | lvalue T_MINUSMINUS { $$=new ASTAssignStmt(node<ASTLValExpr>($1),new ASTBinExpr(node<ASTExpr>($1),new ASTConstValExpr(Type(1),script_line,MLGameString("1",false)),1)); }
  | T_MINUSMINUS lvalue { $$=new ASTAssignStmt(node<ASTLValExpr>($2),new ASTBinExpr(node<ASTExpr>($2),new ASTConstValExpr(Type(1),script_line,MLGameString("1",false)),1)); } ;


for_init_stmt : { $$=0; }
  | simple_var_decl T_ASSIGN expr { $$=$1; node<ASTVarDecl>($$)->initializer=new ASTAssignStmt(new ASTLValIDExpr(script_line,node<ASTVarDecl>($$)->name),node<ASTExpr>($3)); } ;


for_test_expr : { $$=0; }
  | expr { $$=$1; } ;


for_inc_stmt : { $$=0; }
  | assign_stmt { $$=$1; } ;


for_stmt : T_FOR '(' for_init_stmt ';' for_test_expr ';' for_inc_stmt ')' stmt { $$=new ASTForStmt(node<ASTDecl>($3),node<ASTExpr>($5),node<ASTStmt>($7),node<ASTStmt>($9)); } ;


func_call : lvalue '(' actual_param_list ')' { $$=new ASTFunCall(node<ASTLValExpr>($1),*node<ASTNodeList<ASTExpr *> >($3)); } ;


stmt_list : stmt_list stmt { node<ASTNodeList<ASTStmt *> >($1)->Add(node<ASTStmt>($2)); $$=$1; }
  | { $$=new ASTNodeList<ASTStmt *>; } ;


block : T_BEGIN stmt_list T_END { $$=new ASTBlockStmt(*node<ASTNodeList<ASTStmt *> >($2),script_line); } ;


simple_var_decl : T_CONST type T_ID { node<Type>($2)->constant=true; $$=new ASTVarDecl(script_line,node<Type>($2),MLGameString(node<char>($3),false)); }
  | type T_ID { $$=new ASTVarDecl(script_line,node<Type>($1),MLGameString(node<char>($2),false)); }
  | type T_ID '[' T_INUM ']' { Type *t=node<Type>($1); t->component=ParserArrayLength(node<char>($4)); t->unsized=false; t->flags|=0x100; $$=new ASTArrayVarDecl(MLGameString(node<char>($2),false),t,script_line,MLGameString(node<char>($4),false)); }
  | type T_ID '[' ']' { Type *t=node<Type>($1); t->component=0; t->unsized=true; t->flags|=0x100; $$=new ASTArrayVarDecl(MLGameString(node<char>($2),false),t,script_line,MLGameString("",false)); } ;


var_decl : simple_var_decl T_ASSIGN expr ';' { $$=$1; node<ASTVarDecl>($$)->initializer=new ASTAssignStmt(new ASTLValIDExpr(script_line,node<ASTVarDecl>($$)->name),node<ASTExpr>($3),true); }
  | simple_var_decl ';' { $$=$1; } ;


fun_header_decl : T_ID '(' formal_param_list ')' { $$=new ASTFuncDecl(*node<ASTNodeList<ASTVarDecl *> >($3),script_line,MLGameString(node<char>($1),false)); }
  | T_ID '(' ')' { $$=new ASTFuncDecl(ASTNodeList<ASTVarDecl *>(),script_line,MLGameString(node<char>($1),false)); } ;


formal_param_list : simple_var_decl { $$=new ASTNodeList<ASTVarDecl *>; node<ASTNodeList<ASTVarDecl *> >($$)->Add(node<ASTVarDecl>($1)); }
  | formal_param_list ',' simple_var_decl { node<ASTNodeList<ASTVarDecl *> >($1)->Add(node<ASTVarDecl>($3)); $$=$1; } ;


actual_param_list : { $$=new ASTNodeList<ASTExpr *>; }
  | actual_param_list1 { $$=$1; } ;


actual_param_list1 : expr { $$=new ASTNodeList<ASTExpr *>; node<ASTNodeList<ASTExpr *> >($$)->Add(node<ASTExpr>($1)); }
  | actual_param_list1 ',' expr { node<ASTNodeList<ASTExpr *> >($1)->Add(node<ASTExpr>($3)); $$=$1; } ;


function_decl : type fun_header_decl block { $$=new ASTFunctionDecl(node<Type>($1),node<ASTFuncDecl>($2),node<ASTStmt>($3)); }
  | type fun_header_decl ';' { $$=new ASTFunctionDecl(node<Type>($1),node<ASTFuncDecl>($2),0); } ;


fn_decl_list : fn_decl_list function_decl { node<ASTNodeList<ASTFunctionDecl *> >($1)->Add(node<ASTFunctionDecl>($2)); $$=$1; }
  | { $$=new ASTNodeList<ASTFunctionDecl *>; } ;


import_list : import_list T_IMPORT T_ID ';' { node<ASTNodeList<MLGameString> >($1)->Add(MLGameString(node<char>($3),false)); $$=$1; }
  | { $$=new ASTNodeList<MLGameString>; } ;


const_decl_list : const_decl_list T_CONST type T_ID T_ASSIGN T_INUM ';' { node<Type>($3)->constant=true; node<ASTNodeList<ASTVarDecl *> >($1)->Add(new ASTVarDecl(script_line,node<Type>($3),MLGameString(node<char>($4),false),new ASTAssignStmt(new ASTLValIDExpr(script_line,MLGameString(node<char>($4),false)),new ASTConstValExpr(Type(1),script_line,MLGameString(node<char>($6),false)),true))); $$=$1; }
  | { $$=new ASTNodeList<ASTVarDecl *>; } ;
%%
