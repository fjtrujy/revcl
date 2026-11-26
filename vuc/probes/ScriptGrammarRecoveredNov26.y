/* Syntax-only reconstruction; semantic actions not recovered. */
%debug
%start program
%token T_IF
%token T_DO
%token T_FOR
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


























































program : import_list const_decl_list fn_decl_list ;


type : T_INT
  | T_UINT
  | T_BOOL
  | T_VOID
  | T_FLOAT
  | T_FLOAT4 ;


expr : T_FNUM
  | T_BNUM
  | T_INUM
  | lvalue
  | expr T_EQ expr
  | expr T_NEQ expr
  | expr T_AND expr
  | expr T_OR expr
  | expr T_GTE expr
  | expr T_LTE expr
  | expr '>' expr
  | expr '<' expr
  | expr '*' expr
  | expr '/' expr
  | expr '+' expr
  | expr '-' expr
  | expr '&' expr
  | expr '|' expr
  | '-' expr %prec T_UMINUS
  | '!' expr %prec T_NEG
  | T_INT '(' expr ')'
  | T_FLOAT '(' expr ')'
  | T_FLOAT4 '(' expr ')'
  | '(' expr ')'
  | func_call ;


lvalue : T_ID
  | lvalue '[' expr ']'
  | lvalue '.' T_ID ;


stmt : T_IF '(' expr ')' stmt
  | T_IF '(' expr ')' stmt T_ELSE stmt
  | T_WHILE '(' expr ')' stmt
  | T_DO stmt T_WHILE '(' expr ')' ';'
  | assign_stmt ';'
  | for_stmt
  | block
  | func_call ';'
  | var_decl
  | T_RETURN expr ';'
  | T_RETURN ';'
  | T_BREAK ';'
  | T_ASM ;


assign_stmt : lvalue T_ASSIGN expr
  | lvalue T_ADD_ASSIGN expr
  | lvalue T_SUB_ASSIGN expr
  | lvalue T_MUL_ASSIGN expr
  | lvalue T_PLUSPLUS
  | T_PLUSPLUS lvalue
  | lvalue T_MINUSMINUS
  | T_MINUSMINUS lvalue ;


for_init_stmt :
  | simple_var_decl T_ASSIGN expr ;


for_test_expr :
  | expr ;


for_inc_stmt :
  | assign_stmt ;


for_stmt : T_FOR '(' for_init_stmt ';' for_test_expr ';' for_inc_stmt ')' stmt ;


func_call : lvalue '(' actual_param_list ')' ;


stmt_list : stmt_list stmt
  |  ;


block : T_BEGIN stmt_list T_END ;


simple_var_decl : T_CONST type T_ID
  | type T_ID
  | type T_ID '[' T_INUM ']'
  | type T_ID '[' ']' ;


var_decl : simple_var_decl T_ASSIGN expr ';'
  | simple_var_decl ';' ;


fun_header_decl : T_ID '(' formal_param_list ')'
  | T_ID '(' ')' ;


formal_param_list : simple_var_decl
  | formal_param_list ',' simple_var_decl ;


actual_param_list :
  | actual_param_list1 ;


actual_param_list1 : expr
  | actual_param_list1 ',' expr ;


function_decl : type fun_header_decl block
  | type fun_header_decl ';' ;


fn_decl_list : fn_decl_list function_decl
  |  ;


import_list : import_list T_IMPORT T_ID ';'
  |  ;


const_decl_list : const_decl_list T_CONST type T_ID T_ASSIGN T_INUM ';'
  |  ;
%%
