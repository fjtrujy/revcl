%{
#include "ScriptParserExactHeader.h"
#define YYSTYPE ParserValue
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


























































program : import_list const_decl_list fn_decl_list { result = VUC_OWN_AST(new ASTModule(*$1.imports, *$2.vars, *$3.functions)); } ;


type : T_INT { $$.type=VUC_OWN(new Type(ASTTypeInt, false)); }
  | T_UINT { $$.type=VUC_OWN(new Type(ASTTypeInt, false)); $$.type->isUnsigned=true; }
  | T_BOOL { $$.type=VUC_OWN(new Type(ASTTypeBool, false)); }
  | T_VOID { $$.type=VUC_OWN(new Type(ASTTypeVoid, false)); }
  | T_FLOAT { $$.type=VUC_OWN(new Type(ASTTypeFloat, false)); }
  | T_FLOAT4 { $$.type=VUC_OWN(new Type(ASTTypeFloat4, false)); } ;


expr : T_FNUM { $$.expr=VUC_OWN_AST(new ASTConstValExpr(script_line,Type(ASTTypeFloat, false),MLGameString($1.text,false))); }
  | T_BNUM { $$.expr=VUC_OWN_AST(new ASTConstValExpr(script_line,Type(ASTTypeBool, false),MLGameString($1.text,false))); }
  | T_INUM { $$.expr=VUC_OWN_AST(new ASTConstValExpr(script_line,Type(ASTTypeInt, false),MLGameString($1.text,false))); }
  | lvalue { $$.expr=$1.lval; }
  | expr T_EQ expr { $$.expr=VUC_OWN_AST(new ASTBinExpr($1.expr,$3.expr,ASTBinExpr::Equal)); }
  | expr T_NEQ expr { $$.expr=VUC_OWN_AST(new ASTBinExpr($1.expr,$3.expr,ASTBinExpr::NEq)); }
  | expr T_AND expr { $$.expr=VUC_OWN_AST(new ASTBinExpr($1.expr,$3.expr,ASTBinExpr::And)); }
  | expr T_OR expr { $$.expr=VUC_OWN_AST(new ASTBinExpr($1.expr,$3.expr,ASTBinExpr::LogicalOr)); }
  | expr T_GTE expr { $$.expr=VUC_OWN_AST(new ASTBinExpr($1.expr,$3.expr,ASTBinExpr::Gte)); }
  | expr T_LTE expr { $$.expr=VUC_OWN_AST(new ASTBinExpr($1.expr,$3.expr,ASTBinExpr::Lte)); }
  | expr '>' expr { $$.expr=VUC_OWN_AST(new ASTBinExpr($1.expr,$3.expr,ASTBinExpr::GreaterThan)); }
  | expr '<' expr { $$.expr=VUC_OWN_AST(new ASTBinExpr($1.expr,$3.expr,ASTBinExpr::LessThan)); }
  | expr '*' expr { $$.expr=VUC_OWN_AST(new ASTBinExpr($1.expr,$3.expr,ASTBinExpr::Mul)); }
  | expr '/' expr { $$.expr=VUC_OWN_AST(new ASTBinExpr($1.expr,$3.expr,ASTBinExpr::Div)); }
  | expr '+' expr { $$.expr=VUC_OWN_AST(new ASTBinExpr($1.expr,$3.expr,ASTBinExpr::Add)); }
  | expr '-' expr { $$.expr=VUC_OWN_AST(new ASTBinExpr($1.expr,$3.expr,ASTBinExpr::Sub)); }
  | expr '&' expr { $$.expr=VUC_OWN_AST(new ASTBinExpr($1.expr,$3.expr,ASTBinExpr::BitwiseAnd)); }
  | expr '|' expr { $$.expr=VUC_OWN_AST(new ASTBinExpr($1.expr,$3.expr,ASTBinExpr::BitwiseOr)); }
  | '-' expr %prec T_UMINUS { $$.expr=VUC_OWN_AST(new ASTUnExpr($2.expr,ASTUnExpr::Negate)); }
  | '!' expr %prec T_NEG { $$.expr=VUC_OWN_AST(new ASTUnExpr($2.expr,ASTUnExpr::Not)); }
  | T_INT '(' expr ')' { $$.expr=VUC_OWN_AST(new ASTUnExpr($3.expr,ASTUnExpr::ToInt)); }
  | T_FLOAT '(' expr ')' { $$.expr=VUC_OWN_AST(new ASTUnExpr($3.expr,ASTUnExpr::ToFloat)); }
  | T_FLOAT4 '(' expr ')' { $$.expr=VUC_OWN_AST(new ASTUnExpr($3.expr,ASTUnExpr::ToFloat4)); }
  | '(' expr ')' { $$.expr=$2.expr; }
  | func_call { $$.expr=VUC_OWN_AST(new ASTFunCallExpr($1.call)); } ;


lvalue : T_ID { $$.lval=VUC_OWN_AST(new ASTLValIDExpr(script_line,MLGameString($1.text,false))); }
  | lvalue '[' expr ']' { $$.lval=VUC_OWN_AST(new ASTLValArrayExpr($1.lval,$3.expr)); }
  | lvalue '.' T_ID { $$.lval=VUC_OWN_AST(new ASTLValMemExpr($1.lval,VUC_OWN_AST(new ASTLValIDExpr(script_line,MLGameString($3.text,false))))); } ;


stmt : T_IF '(' expr ')' stmt { $$.stmt=VUC_OWN_AST(new ASTIfStmt($3.expr,$5.stmt)); }
  | T_IF '(' expr ')' stmt T_ELSE stmt { $$.stmt=VUC_OWN_AST(new ASTIfStmt($3.expr,$5.stmt,$7.stmt)); }
  | T_WHILE '(' expr ')' stmt { $$.stmt=VUC_OWN_AST(new ASTForStmt(0,$3.expr,0,$5.stmt)); }
  | T_DO stmt T_WHILE '(' expr ')' ';' { $$.stmt=VUC_OWN_AST(new ASTDoStmt($5.expr,$2.stmt)); }
  | assign_stmt ';' { $$.stmt=$1.stmt; }
  | for_stmt { $$.stmt=$1.stmt; }
  | block { $$.stmt=$1.stmt; }
  | func_call ';' { $$.stmt=VUC_OWN_AST(new ASTFunCallStmt($1.call)); }
  | var_decl { $$.stmt=VUC_OWN_AST(new ASTVarDeclStmt($1.var)); }
  | T_RETURN expr ';' { $$.stmt=VUC_OWN_AST(new ASTReturnStmt(script_line,VUC_OWN_AST(new ASTAssignStmt(VUC_OWN_AST(new ASTLValIDExpr(script_line,ASTReturnStmt::regName)),$2.expr)))); }
  | T_RETURN ';' { $$.stmt=VUC_OWN_AST(new ASTReturnStmt(script_line)); }
  | T_BREAK ';' { $$.stmt=VUC_OWN_AST(new ASTBreakStmt(script_line)); }
  | T_ASM { $$.stmt=VUC_OWN_AST(new ASTAsmStmt(script_line,asmBuffer)); } ;


assign_stmt : lvalue T_ASSIGN expr { $$.stmt=VUC_OWN_AST(new ASTAssignStmt($1.lval,$3.expr)); }
  | lvalue T_ADD_ASSIGN expr { $$.stmt=VUC_OWN_AST(new ASTAssignStmt($1.lval,VUC_OWN_AST(new ASTBinExpr($1.lval,$3.expr,ASTBinExpr::Add)))); }
  | lvalue T_SUB_ASSIGN expr { $$.stmt=VUC_OWN_AST(new ASTAssignStmt($1.lval,VUC_OWN_AST(new ASTBinExpr($1.lval,$3.expr,ASTBinExpr::Sub)))); }
  | lvalue T_MUL_ASSIGN expr { $$.stmt=VUC_OWN_AST(new ASTAssignStmt($1.lval,VUC_OWN_AST(new ASTBinExpr($1.lval,$3.expr,ASTBinExpr::Mul)))); }
  | lvalue T_PLUSPLUS { $$.stmt=VUC_OWN_AST(new ASTAssignStmt($1.lval,VUC_OWN_AST(new ASTBinExpr($1.lval,VUC_OWN_AST(new ASTConstValExpr(script_line,Type(ASTTypeInt, false),MLGameString("1",false))),ASTBinExpr::Add)))); }
  | T_PLUSPLUS lvalue { $$.stmt=VUC_OWN_AST(new ASTAssignStmt($2.lval,VUC_OWN_AST(new ASTBinExpr($2.lval,VUC_OWN_AST(new ASTConstValExpr(script_line,Type(ASTTypeInt, false),MLGameString("1",false))),ASTBinExpr::Add)))); }
  | lvalue T_MINUSMINUS { $$.stmt=VUC_OWN_AST(new ASTAssignStmt($1.lval,VUC_OWN_AST(new ASTBinExpr($1.lval,VUC_OWN_AST(new ASTConstValExpr(script_line,Type(ASTTypeInt, false),MLGameString("1",false))),ASTBinExpr::Sub)))); }
  | T_MINUSMINUS lvalue { $$.stmt=VUC_OWN_AST(new ASTAssignStmt($2.lval,VUC_OWN_AST(new ASTBinExpr($2.lval,VUC_OWN_AST(new ASTConstValExpr(script_line,Type(ASTTypeInt, false),MLGameString("1",false))),ASTBinExpr::Sub)))); } ;


for_init_stmt : { $$.var=0; }
  | simple_var_decl T_ASSIGN expr { $$.var=$1.var; $$.var->initializer=VUC_OWN_AST(new ASTAssignStmt(VUC_OWN_AST(new ASTLValIDExpr(script_line,$1.var->name)),$3.expr)); } ;


for_test_expr : { $$.expr=0; }
  | expr { $$.expr=$1.expr; } ;


for_inc_stmt : { $$.stmt=0; }
  | assign_stmt { $$.stmt=$1.stmt; } ;


for_stmt : T_FOR '(' for_init_stmt ';' for_test_expr ';' for_inc_stmt ')' stmt { $$.stmt=VUC_OWN_AST(new ASTForStmt($3.var,$5.expr,$7.stmt,$9.stmt)); } ;


func_call : lvalue '(' actual_param_list ')' { $$.call=VUC_OWN_AST(new ASTFunCall($1.lval->line,$1.lval,*$3.exprs)); } ;


stmt_list : stmt_list stmt { $$.stmts=$1.stmts; $1.stmts->Append($2.stmt); }
  | { $$.stmts=VUC_OWN(new ASTNodeList<ASTStmt *>); } ;


block : T_BEGIN stmt_list T_END { $$.stmt=VUC_OWN_AST(new ASTBlockStmt(*$2.stmts,script_line)); } ;


simple_var_decl : T_CONST type T_ID { $2.type->isConstant=true; $$.var=VUC_OWN_AST(new ASTVarDecl(script_line,$2.type,MLGameString($3.text,false))); }
  | type T_ID { $$.var=VUC_OWN_AST(new ASTVarDecl(script_line,$1.type,MLGameString($2.text,false))); }
  | type T_ID '[' T_INUM ']' { $1.type->arrayLength=ParserArrayLength($4.text); $1.type->unsizedArray=false; $1.type->flags|=TypeArrayFlag; $$.var=VUC_OWN_AST(new ASTArrayVarDecl(script_line,$1.type,MLGameString($2.text,false),MLGameString($4.text,false))); }
  | type T_ID '[' ']' { $1.type->arrayLength=0; $1.type->unsizedArray=true; $1.type->flags|=TypeArrayFlag; $$.var=VUC_OWN_AST(new ASTArrayVarDecl(script_line,$1.type,MLGameString($2.text,false),MLGameString("",false))); } ;


var_decl : simple_var_decl T_ASSIGN expr ';' { $$.var=$1.var; $$.var->initializer=VUC_OWN_AST(new ASTAssignStmt(VUC_OWN_AST(new ASTLValIDExpr(script_line,$1.var->name)),$3.expr,true)); }
  | simple_var_decl ';' { $$.var=$1.var; } ;


fun_header_decl : T_ID '(' formal_param_list ')' { $$.func=VUC_OWN_AST(new ASTFuncDecl(script_line,MLGameString($1.text,false),*$3.vars)); }
  | T_ID '(' ')' { $$.func=VUC_OWN_AST(new ASTFuncDecl(script_line,MLGameString($1.text,false),ASTNodeList<ASTVarDecl *>())); } ;


formal_param_list : simple_var_decl { $$.vars=VUC_OWN(new ASTNodeList<ASTVarDecl *>); $$.vars->Append($1.var); }
  | formal_param_list ',' simple_var_decl { $$.vars=$1.vars; $1.vars->Append($3.var); } ;


actual_param_list : { $$.exprs=VUC_OWN(new ASTNodeList<ASTExpr *>); }
  | actual_param_list1 { $$.exprs=$1.exprs; } ;


actual_param_list1 : expr { $$.exprs=VUC_OWN(new ASTNodeList<ASTExpr *>); $$.exprs->Append($1.expr); }
  | actual_param_list1 ',' expr { $$.exprs=$1.exprs; $$.exprs->Append($3.expr); } ;


function_decl : type fun_header_decl block { $$.function=VUC_OWN_AST(new ASTFunctionDecl($1.type,$2.func,$3.stmt)); }
  | type fun_header_decl ';' { $$.function=VUC_OWN_AST(new ASTFunctionDecl($1.type,$2.func,0)); } ;


fn_decl_list : fn_decl_list function_decl { $1.functions->Append($2.function); $$.functions=$1.functions; }
  | { $$.functions=VUC_OWN(new ASTNodeList<ASTDecl *>); } ;


import_list : import_list T_IMPORT T_ID ';' { $1.imports->Append(MLGameString($3.text,false)); $$.imports=$1.imports; }
  | { $$.imports=VUC_OWN(new ASTNodeList<MLGameString>); } ;


const_decl_list : const_decl_list T_CONST type T_ID T_ASSIGN T_INUM ';' { $3.type->isConstant=true; $1.vars->Append(VUC_OWN_AST(new ASTVarDecl(script_line,$3.type,MLGameString($4.text,false),VUC_OWN_AST(new ASTAssignStmt(VUC_OWN_AST(new ASTLValIDExpr(script_line,MLGameString($4.text,false))),VUC_OWN_AST(new ASTConstValExpr(script_line,Type(ASTTypeInt, false),MLGameString($6.text,false))),true))))); $$.vars=$1.vars; }
  | { $$.vars=VUC_OWN(new ASTNodeList<ASTVarDecl *>); } ;
%%
