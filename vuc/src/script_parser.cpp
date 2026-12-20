#define VUC_SCRIPT_PARSER_FULL_UNIT 1
#include <iostream>
/* A Bison parser, made from /work/vuc/src/ScriptParserExact.y
   by GNU bison 1.35.  */

#define YYBISON 1  /* Identify Bison output.  */

#define yyparse script_parse
#define yylex script_lex
#define yyerror script_error
#define yylval script_lval
#define yychar script_char
#define yydebug script_debug
#define yynerrs script_nerrs
# define	T_IF	257
# define	T_DO	258
# define	T_FOR	259
# define	T_BEGIN	260
# define	T_END	261
# define	T_ELSE	262
# define	T_THEN	263
# define	T_VAR	264
# define	T_ASSIGN	265
# define	T_ADD_ASSIGN	266
# define	T_SUB_ASSIGN	267
# define	T_MUL_ASSIGN	268
# define	T_FNUM	269
# define	T_BNUM	270
# define	T_INUM	271
# define	T_ID	272
# define	T_FLOAT	273
# define	T_FLOAT4	274
# define	T_INT	275
# define	T_UINT	276
# define	T_BOOL	277
# define	T_VOID	278
# define	T_EOL	279
# define	T_EOF	280
# define	T_WHILE	281
# define	T_RETURN	282
# define	T_IMPORT	283
# define	T_CONST	284
# define	T_BREAK	285
# define	T_PLUSPLUS	286
# define	T_MINUSMINUS	287
# define	T_ASM	288
# define	T_EQ	289
# define	T_NEQ	290
# define	T_OR	291
# define	T_AND	292
# define	T_NEG	293
# define	T_GTE	294
# define	T_LTE	295
# define	T_UMINUS	296

#line 1 "/work/vuc/src/ScriptParserExact.y"

#include "ScriptParserExactHeader.h"
#define YYSTYPE ParserValue
#define YYMAXDEPTH 200
#define YYERROR_VERBOSE 1
#ifndef YYSTYPE
# define YYSTYPE int
# define YYSTYPE_IS_TRIVIAL 1
#endif
#ifndef YYDEBUG
# define YYDEBUG 1
#endif



#define	YYFINAL		180
#define	YYFLAG		-32768
#define	YYNTBASE	59

/* YYTRANSLATE(YYLEX) -- Bison token number corresponding to YYLEX. */
#define YYTRANSLATE(x) ((unsigned)(x) <= 296 ? yytranslate[x] : 82)

/* YYTRANSLATE[YYLEX] -- Bison token number corresponding to YYLEX. */
static const char yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    54,     2,     2,     2,     2,    48,     2,
      55,    56,    46,    44,    58,    45,    51,    47,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,    57,
      41,     2,    40,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    52,     2,    53,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,    49,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     3,     4,     5,
       6,     7,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    42,    43,    50
};

#if YYDEBUG
static const short yyprhs[] =
{
       0,     0,     4,     6,     8,    10,    12,    14,    16,    18,
      20,    22,    24,    28,    32,    36,    40,    44,    48,    52,
      56,    60,    64,    68,    72,    76,    80,    83,    86,    91,
      96,   101,   105,   107,   109,   114,   118,   124,   132,   138,
     146,   149,   151,   153,   156,   158,   162,   165,   168,   170,
     174,   178,   182,   186,   189,   192,   195,   198,   199,   203,
     204,   206,   207,   209,   219,   224,   227,   228,   232,   236,
     239,   245,   250,   255,   258,   263,   267,   269,   273,   274,
     276,   278,   282,   286,   290,   293,   294,   299,   300,   308
};
static const short yyrhs[] =
{
      80,    81,    79,     0,    21,     0,    22,     0,    23,     0,
      24,     0,    19,     0,    20,     0,    15,     0,    16,     0,
      17,     0,    62,     0,    61,    35,    61,     0,    61,    36,
      61,     0,    61,    38,    61,     0,    61,    37,    61,     0,
      61,    42,    61,     0,    61,    43,    61,     0,    61,    40,
      61,     0,    61,    41,    61,     0,    61,    46,    61,     0,
      61,    47,    61,     0,    61,    44,    61,     0,    61,    45,
      61,     0,    61,    48,    61,     0,    61,    49,    61,     0,
      45,    61,     0,    54,    61,     0,    21,    55,    61,    56,
       0,    19,    55,    61,    56,     0,    20,    55,    61,    56,
       0,    55,    61,    56,     0,    69,     0,    18,     0,    62,
      52,    61,    53,     0,    62,    51,    18,     0,     3,    55,
      61,    56,    63,     0,     3,    55,    61,    56,    63,     8,
      63,     0,    27,    55,    61,    56,    63,     0,     4,    63,
      27,    55,    61,    56,    57,     0,    64,    57,     0,    68,
       0,    71,     0,    69,    57,     0,    73,     0,    28,    61,
      57,     0,    28,    57,     0,    31,    57,     0,    34,     0,
      62,    11,    61,     0,    62,    12,    61,     0,    62,    13,
      61,     0,    62,    14,    61,     0,    62,    32,     0,    32,
      62,     0,    62,    33,     0,    33,    62,     0,     0,    72,
      11,    61,     0,     0,    61,     0,     0,    64,     0,     5,
      55,    65,    57,    66,    57,    67,    56,    63,     0,    62,
      55,    76,    56,     0,    70,    63,     0,     0,     6,    70,
       7,     0,    30,    60,    18,     0,    60,    18,     0,    60,
      18,    52,    17,    53,     0,    60,    18,    52,    53,     0,
      72,    11,    61,    57,     0,    72,    57,     0,    18,    55,
      75,    56,     0,    18,    55,    56,     0,    72,     0,    75,
      58,    72,     0,     0,    77,     0,    61,     0,    77,    58,
      61,     0,    60,    74,    71,     0,    60,    74,    57,     0,
      79,    78,     0,     0,    80,    29,    18,    57,     0,     0,
      81,    30,    60,    18,    11,    17,    57,     0,     0
};

#endif

#if YYDEBUG
/* YYRLINE[YYN] -- source line where rule number YYN was defined. */
static const short yyrline[] =
{
       0,   105,   108,   109,   110,   111,   112,   113,   116,   117,
     118,   119,   120,   121,   122,   123,   124,   125,   126,   127,
     128,   129,   130,   131,   132,   133,   134,   135,   136,   137,
     138,   139,   140,   143,   144,   145,   148,   149,   150,   151,
     152,   153,   154,   155,   156,   157,   158,   159,   160,   163,
     164,   165,   166,   167,   168,   169,   170,   173,   174,   177,
     178,   181,   182,   185,   188,   191,   192,   195,   198,   199,
     200,   201,   204,   205,   208,   209,   212,   213,   216,   217,
     220,   221,   224,   225,   228,   229,   232,   233,   236,   237
};
#endif


#if (YYDEBUG) || defined YYERROR_VERBOSE

/* YYTNAME[TOKEN_NUM] -- String name of the token TOKEN_NUM. */
static const char *const yytname[] =
{
  "$", "error", "$undefined.", "T_IF", "T_DO", "T_FOR", "T_BEGIN", "T_END", 
  "T_ELSE", "T_THEN", "T_VAR", "T_ASSIGN", "T_ADD_ASSIGN", "T_SUB_ASSIGN", 
  "T_MUL_ASSIGN", "T_FNUM", "T_BNUM", "T_INUM", "T_ID", "T_FLOAT", 
  "T_FLOAT4", "T_INT", "T_UINT", "T_BOOL", "T_VOID", "T_EOL", "T_EOF", 
  "T_WHILE", "T_RETURN", "T_IMPORT", "T_CONST", "T_BREAK", "T_PLUSPLUS", 
  "T_MINUSMINUS", "T_ASM", "T_EQ", "T_NEQ", "T_OR", "T_AND", "T_NEG", 
  "'>'", "'<'", "T_GTE", "T_LTE", "'+'", "'-'", "'*'", "'/'", "'&'", 
  "'|'", "T_UMINUS", "'.'", "'['", "']'", "'!'", "'('", "')'", "';'", 
  "','", "program", "type", "expr", "lvalue", "stmt", "assign_stmt", 
  "for_init_stmt", "for_test_expr", "for_inc_stmt", "for_stmt", 
  "func_call", "stmt_list", "block", "simple_var_decl", "var_decl", 
  "fun_header_decl", "formal_param_list", "actual_param_list", 
  "actual_param_list1", "function_decl", "fn_decl_list", "import_list", 
  "const_decl_list", 0
};
#endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives. */
static const short yyr1[] =
{
       0,    59,    60,    60,    60,    60,    60,    60,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    62,    62,    62,    63,    63,    63,    63,
      63,    63,    63,    63,    63,    63,    63,    63,    63,    64,
      64,    64,    64,    64,    64,    64,    64,    65,    65,    66,
      66,    67,    67,    68,    69,    70,    70,    71,    72,    72,
      72,    72,    73,    73,    74,    74,    75,    75,    76,    76,
      77,    77,    78,    78,    79,    79,    80,    80,    81,    81
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN. */
static const short yyr2[] =
{
       0,     3,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     2,     2,     4,     4,
       4,     3,     1,     1,     4,     3,     5,     7,     5,     7,
       2,     1,     1,     2,     1,     3,     2,     2,     1,     3,
       3,     3,     3,     2,     2,     2,     2,     0,     3,     0,
       1,     0,     1,     9,     4,     2,     0,     3,     3,     2,
       5,     4,     4,     2,     4,     3,     1,     3,     0,     1,
       1,     3,     3,     3,     2,     0,     4,     0,     7,     0
};

/* YYDEFACT[S] -- default rule to reduce with in state S when YYTABLE
   doesn't specify something else to do.  Zero means the default is an
   error. */
static const short yydefact[] =
{
      87,    89,     0,    85,     0,     0,     1,    86,     6,     7,
       2,     3,     4,     5,     0,     0,    84,     0,     0,     0,
       0,     0,    66,    83,    82,     0,     0,    75,     0,    76,
       0,     0,    88,     0,    69,    74,     0,     0,     0,     0,
      67,    33,     0,     0,     0,     0,     0,    48,     0,    65,
       0,    41,     0,    42,     0,    44,    68,     0,    77,     0,
       0,    57,     0,     8,     9,    10,     0,     0,     0,     0,
       0,     0,    46,     0,    11,    32,    47,    54,    56,     0,
       0,     0,     0,    53,    55,     0,     0,    78,    40,    43,
       0,    73,     0,    71,     0,     0,     0,     0,     0,     0,
       0,     0,    26,    27,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    45,
      49,    50,    51,    52,    35,     0,    80,     0,    79,     0,
      70,     0,     0,    59,     0,     0,     0,     0,     0,    31,
      12,    13,    15,    14,    18,    19,    16,    17,    22,    23,
      20,    21,    24,    25,    34,    64,     0,    72,    36,     0,
      60,     0,    58,    38,    29,    30,    28,    81,     0,     0,
      61,    37,    39,     0,    62,     0,     0,    63,     0,     0,
       0
};

static const short yydefgoto[] =
{
     178,    28,    73,    74,    49,    50,    96,   161,   175,    51,
      75,    31,    53,    54,    55,    19,    30,   127,   128,    16,
       6,     1,     3
};

static const short yypact[] =
{
  -32768,     1,    17,    11,   -21,    70,    70,-32768,-32768,-32768,
  -32768,-32768,-32768,-32768,    53,    78,-32768,    86,    43,    13,
      91,   105,-32768,-32768,-32768,    52,    70,-32768,    97,-32768,
     -33,   145,-32768,    98,    61,-32768,   408,    75,   177,    76,
  -32768,-32768,    79,    57,    96,   115,   115,-32768,    55,-32768,
     101,-32768,   103,-32768,    -8,-32768,-32768,   -13,-32768,   102,
     109,   408,   102,-32768,-32768,-32768,    99,   100,   104,   102,
     102,   102,-32768,   178,    31,-32768,-32768,    33,    33,   102,
     102,   102,   102,-32768,-32768,   152,   102,   102,-32768,-32768,
     102,-32768,   118,-32768,   214,   107,   117,   183,   231,   102,
     102,   102,-32768,   144,   248,   102,   102,   102,   102,   102,
     102,   102,   102,   102,   102,   102,   102,   102,   102,-32768,
     352,   352,   352,   352,-32768,   333,   352,   146,   148,   196,
  -32768,   177,   102,   102,   102,   177,   265,   282,   299,-32768,
     365,   365,   377,   144,   399,   399,   399,   399,    95,    95,
      -5,    -5,-32768,-32768,-32768,-32768,   102,-32768,   195,   316,
     352,   155,   352,-32768,-32768,-32768,-32768,   352,   177,   160,
       6,-32768,-32768,    -1,-32768,   172,   177,-32768,   229,   230,
  -32768
};

static const short yypgoto[] =
{
  -32768,    16,   -53,   -31,   -36,    77,-32768,-32768,-32768,-32768,
     -30,-32768,   227,   -16,-32768,-32768,-32768,-32768,-32768,-32768,
  -32768,-32768,-32768
};


#define	YYLAST		448


static const short yytable[] =
{
      48,    52,    60,    90,    92,    29,    94,    48,    52,    98,
      79,    80,    81,    82,    77,    78,   102,   103,   104,    22,
      58,    14,    15,    35,    41,    36,   120,   121,   122,   123,
       2,    83,    84,   125,   126,     4,     7,   129,    45,    46,
      93,     5,    33,   117,   118,    97,   136,   137,   138,    91,
      85,    86,   140,   141,   142,   143,   144,   145,   146,   147,
     148,   149,   150,   151,   152,   153,    79,    80,    81,    82,
      23,    17,    63,    64,    65,    41,    66,    67,    68,   159,
     160,   162,    85,    86,    85,    86,    87,    83,    84,     8,
       9,    10,    11,    12,    13,   158,    18,    20,    21,   163,
      48,    52,    69,   167,    48,    52,    85,    86,    25,    32,
      87,    70,    71,    57,    72,    34,    56,    63,    64,    65,
      41,    66,    67,    68,     8,     9,    10,    11,    12,    13,
      59,    61,   171,    41,    62,    26,    95,    48,    52,   173,
     177,   115,   116,   117,   118,    48,    52,    69,    37,    38,
      39,    22,    40,    76,    99,   100,    70,    71,    88,   101,
      89,    27,   132,    41,     8,     9,    10,    11,    12,    13,
     124,   130,    42,    43,   133,    26,    44,    45,    46,    47,
      37,    38,    39,    22,   109,   110,   111,   112,   113,   114,
     115,   116,   117,   118,   134,    41,     8,     9,    10,    11,
      12,    13,   155,   168,    42,    43,   156,    26,    44,    45,
      46,    47,   170,   105,   106,   107,   108,   172,   109,   110,
     111,   112,   113,   114,   115,   116,   117,   118,   176,   179,
     180,   105,   106,   107,   108,   119,   109,   110,   111,   112,
     113,   114,   115,   116,   117,   118,    24,   174,     0,   105,
     106,   107,   108,   157,   109,   110,   111,   112,   113,   114,
     115,   116,   117,   118,     0,     0,   105,   106,   107,   108,
     131,   109,   110,   111,   112,   113,   114,   115,   116,   117,
     118,     0,     0,   105,   106,   107,   108,   135,   109,   110,
     111,   112,   113,   114,   115,   116,   117,   118,     0,     0,
     105,   106,   107,   108,   139,   109,   110,   111,   112,   113,
     114,   115,   116,   117,   118,     0,     0,   105,   106,   107,
     108,   164,   109,   110,   111,   112,   113,   114,   115,   116,
     117,   118,     0,     0,   105,   106,   107,   108,   165,   109,
     110,   111,   112,   113,   114,   115,   116,   117,   118,     0,
       0,   105,   106,   107,   108,   166,   109,   110,   111,   112,
     113,   114,   115,   116,   117,   118,     0,     0,   105,   106,
     107,   108,   169,   109,   110,   111,   112,   113,   114,   115,
     116,   117,   118,     0,     0,     0,   154,   105,   106,   107,
     108,     0,   109,   110,   111,   112,   113,   114,   115,   116,
     117,   118,   107,   108,     0,   109,   110,   111,   112,   113,
     114,   115,   116,   117,   118,   108,     0,   109,   110,   111,
     112,   113,   114,   115,   116,   117,   118,     8,     9,    10,
      11,    12,    13,     0,     0,     0,     0,     0,    26,-32768,
  -32768,-32768,-32768,   113,   114,   115,   116,   117,   118
};

static const short yycheck[] =
{
      31,    31,    38,    11,    17,    21,    59,    38,    38,    62,
      11,    12,    13,    14,    45,    46,    69,    70,    71,     6,
      36,     5,     6,    56,    18,    58,    79,    80,    81,    82,
      29,    32,    33,    86,    87,    18,    57,    90,    32,    33,
      53,    30,    26,    48,    49,    61,    99,   100,   101,    57,
      51,    52,   105,   106,   107,   108,   109,   110,   111,   112,
     113,   114,   115,   116,   117,   118,    11,    12,    13,    14,
      57,    18,    15,    16,    17,    18,    19,    20,    21,   132,
     133,   134,    51,    52,    51,    52,    55,    32,    33,    19,
      20,    21,    22,    23,    24,   131,    18,    11,    55,   135,
     131,   131,    45,   156,   135,   135,    51,    52,    17,    57,
      55,    54,    55,    52,    57,    18,    18,    15,    16,    17,
      18,    19,    20,    21,    19,    20,    21,    22,    23,    24,
      55,    55,   168,    18,    55,    30,    27,   168,   168,   170,
     176,    46,    47,    48,    49,   176,   176,    45,     3,     4,
       5,     6,     7,    57,    55,    55,    54,    55,    57,    55,
      57,    56,    55,    18,    19,    20,    21,    22,    23,    24,
      18,    53,    27,    28,    57,    30,    31,    32,    33,    34,
       3,     4,     5,     6,    40,    41,    42,    43,    44,    45,
      46,    47,    48,    49,    11,    18,    19,    20,    21,    22,
      23,    24,    56,     8,    27,    28,    58,    30,    31,    32,
      33,    34,    57,    35,    36,    37,    38,    57,    40,    41,
      42,    43,    44,    45,    46,    47,    48,    49,    56,     0,
       0,    35,    36,    37,    38,    57,    40,    41,    42,    43,
      44,    45,    46,    47,    48,    49,    19,   170,    -1,    35,
      36,    37,    38,    57,    40,    41,    42,    43,    44,    45,
      46,    47,    48,    49,    -1,    -1,    35,    36,    37,    38,
      56,    40,    41,    42,    43,    44,    45,    46,    47,    48,
      49,    -1,    -1,    35,    36,    37,    38,    56,    40,    41,
      42,    43,    44,    45,    46,    47,    48,    49,    -1,    -1,
      35,    36,    37,    38,    56,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    -1,    -1,    35,    36,    37,
      38,    56,    40,    41,    42,    43,    44,    45,    46,    47,
      48,    49,    -1,    -1,    35,    36,    37,    38,    56,    40,
      41,    42,    43,    44,    45,    46,    47,    48,    49,    -1,
      -1,    35,    36,    37,    38,    56,    40,    41,    42,    43,
      44,    45,    46,    47,    48,    49,    -1,    -1,    35,    36,
      37,    38,    56,    40,    41,    42,    43,    44,    45,    46,
      47,    48,    49,    -1,    -1,    -1,    53,    35,    36,    37,
      38,    -1,    40,    41,    42,    43,    44,    45,    46,    47,
      48,    49,    37,    38,    -1,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    38,    -1,    40,    41,    42,
      43,    44,    45,    46,    47,    48,    49,    19,    20,    21,
      22,    23,    24,    -1,    -1,    -1,    -1,    -1,    30,    40,
      41,    42,    43,    44,    45,    46,    47,    48,    49
};
/* -*-C-*-  Note some compilers choke on comments on `#line' lines.  */
#line 3 "/toolchain/bison135/root/usr/share/bison/bison.simple"

/* Skeleton output parser for bison,

   Copyright (C) 1984, 1989, 1990, 2000, 2001, 2002 Free Software
   Foundation, Inc.

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 2, or (at your option)
   any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software
   Foundation, Inc., 59 Temple Place - Suite 330,
   Boston, MA 02111-1307, USA.  */

/* As a special exception, when this file is copied by Bison into a
   Bison output file, you may use that output file without restriction.
   This special exception was added by the Free Software Foundation
   in version 1.24 of Bison.  */

/* This is the parser code that is written into each bison parser when
   the %semantic_parser declaration is not specified in the grammar.
   It was written by Richard Stallman by simplifying the hairy parser
   used when %semantic_parser is specified.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

#if ! defined (yyoverflow) || defined (YYERROR_VERBOSE)

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# if YYSTACK_USE_ALLOCA
#  define YYSTACK_ALLOC alloca
# else
#  ifndef YYSTACK_USE_ALLOCA
#   if defined (alloca) || defined (_ALLOCA_H)
#    define YYSTACK_ALLOC alloca
#   else
#    ifdef __GNUC__
#     define YYSTACK_ALLOC __builtin_alloca
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's `empty if-body' warning. */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
# else
#  if defined (__STDC__) || defined (__cplusplus)
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   define YYSIZE_T size_t
#  endif
#  define YYSTACK_ALLOC malloc
#  define YYSTACK_FREE free
# endif
#endif /* ! defined (yyoverflow) || defined (YYERROR_VERBOSE) */


#if (! defined (yyoverflow) \
     && (! defined (__cplusplus) \
	 || (YYLTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  short yyss;
  YYSTYPE yyvs;
# if YYLSP_NEEDED
  YYLTYPE yyls;
# endif
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAX (sizeof (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# if YYLSP_NEEDED
#  define YYSTACK_BYTES(N) \
     ((N) * (sizeof (short) + sizeof (YYSTYPE) + sizeof (YYLTYPE))	\
      + 2 * YYSTACK_GAP_MAX)
# else
#  define YYSTACK_BYTES(N) \
     ((N) * (sizeof (short) + sizeof (YYSTYPE))				\
      + YYSTACK_GAP_MAX)
# endif

/* Copy COUNT objects from FROM to TO.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if 1 < __GNUC__
#   define YYCOPY(To, From, Count) \
      __builtin_memcpy (To, From, (Count) * sizeof (*(From)))
#  else
#   define YYCOPY(To, From, Count)		\
      do					\
	{					\
	  register YYSIZE_T yyi;		\
	  for (yyi = 0; yyi < (Count); yyi++)	\
	    (To)[yyi] = (From)[yyi];		\
	}					\
      while (0)
#  endif
# endif

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack)					\
    do									\
      {									\
	YYSIZE_T yynewbytes;						\
	YYCOPY (&yyptr->Stack, Stack, yysize);				\
	Stack = &yyptr->Stack;						\
	yynewbytes = yystacksize * sizeof (*Stack) + YYSTACK_GAP_MAX;	\
	yyptr += yynewbytes / sizeof (*yyptr);				\
      }									\
    while (0)

#endif


#if ! defined (YYSIZE_T) && defined (__SIZE_TYPE__)
# define YYSIZE_T __SIZE_TYPE__
#endif
#if ! defined (YYSIZE_T) && defined (size_t)
# define YYSIZE_T size_t
#endif
#if ! defined (YYSIZE_T)
# if defined (__STDC__) || defined (__cplusplus)
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# endif
#endif
#if ! defined (YYSIZE_T)
# define YYSIZE_T unsigned int
#endif

#define yyerrok		(yyerrstatus = 0)
#define yyclearin	(yychar = YYEMPTY)
#define YYEMPTY		-2
#define YYEOF		0
#define YYACCEPT	goto yyacceptlab
#define YYABORT 	goto yyabortlab
#define YYERROR		goto yyerrlab1
/* Like YYERROR except do call yyerror.  This remains here temporarily
   to ease the transition to the new meaning of YYERROR, for GCC.
   Once GCC version 2 has supplanted version 1, this can go.  */
#define YYFAIL		goto yyerrlab
#define YYRECOVERING()  (!!yyerrstatus)
#define YYBACKUP(Token, Value)					\
do								\
  if (yychar == YYEMPTY && yylen == 1)				\
    {								\
      yychar = (Token);						\
      yylval = (Value);						\
      yychar1 = YYTRANSLATE (yychar);				\
      YYPOPSTACK;						\
      goto yybackup;						\
    }								\
  else								\
    { 								\
      yyerror ("syntax error: cannot back up");			\
      YYERROR;							\
    }								\
while (0)

#define YYTERROR	1
#define YYERRCODE	256


/* YYLLOC_DEFAULT -- Compute the default location (before the actions
   are run).

   When YYLLOC_DEFAULT is run, CURRENT is set the location of the
   first token.  By default, to implement support for ranges, extend
   its range to the last symbol.  */

#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)       	\
   Current.last_line   = Rhs[N].last_line;	\
   Current.last_column = Rhs[N].last_column;
#endif


/* YYLEX -- calling `yylex' with the right arguments.  */

#if YYPURE
# if YYLSP_NEEDED
#  ifdef YYLEX_PARAM
#   define YYLEX		yylex (&yylval, &yylloc, YYLEX_PARAM)
#  else
#   define YYLEX		yylex (&yylval, &yylloc)
#  endif
# else /* !YYLSP_NEEDED */
#  ifdef YYLEX_PARAM
#   define YYLEX		yylex (&yylval, YYLEX_PARAM)
#  else
#   define YYLEX		yylex (&yylval)
#  endif
# endif /* !YYLSP_NEEDED */
#else /* !YYPURE */
# define YYLEX			yylex ()
#endif /* !YYPURE */


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)			\
do {						\
  if (yydebug)					\
    YYFPRINTF Args;				\
} while (0)
/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args)
#endif /* !YYDEBUG */

/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef	YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   SIZE_MAX < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#if YYMAXDEPTH == 0
# undef YYMAXDEPTH
#endif

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif

#ifdef YYERROR_VERBOSE

# ifndef yystrlen
#  if defined (__GLIBC__) && defined (_STRING_H)
#   define yystrlen strlen
#  else
/* Return the length of YYSTR.  */
static YYSIZE_T
#   if defined (__STDC__) || defined (__cplusplus)
yystrlen (const char *yystr)
#   else
yystrlen (yystr)
     const char *yystr;
#   endif
{
  register const char *yys = yystr;

  while (*yys++ != '\0')
    continue;

  return yys - yystr - 1;
}
#  endif
# endif

# ifndef yystpcpy
#  if defined (__GLIBC__) && defined (_STRING_H) && defined (_GNU_SOURCE)
#   define yystpcpy stpcpy
#  else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
static char *
#   if defined (__STDC__) || defined (__cplusplus)
yystpcpy (char *yydest, const char *yysrc)
#   else
yystpcpy (yydest, yysrc)
     char *yydest;
     const char *yysrc;
#   endif
{
  register char *yyd = yydest;
  register const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
#  endif
# endif
#endif

#line 315 "/toolchain/bison135/root/usr/share/bison/bison.simple"


/* The user can define YYPARSE_PARAM as the name of an argument to be passed
   into yyparse.  The argument should have type void *.
   It should actually point to an object.
   Grammar actions can access the variable by casting it
   to the proper pointer type.  */

#ifdef YYPARSE_PARAM
# if defined (__STDC__) || defined (__cplusplus)
#  define YYPARSE_PARAM_ARG void *YYPARSE_PARAM
#  define YYPARSE_PARAM_DECL
# else
#  define YYPARSE_PARAM_ARG YYPARSE_PARAM
#  define YYPARSE_PARAM_DECL void *YYPARSE_PARAM;
# endif
#else /* !YYPARSE_PARAM */
# define YYPARSE_PARAM_ARG
# define YYPARSE_PARAM_DECL
#endif /* !YYPARSE_PARAM */

/* Prevent warning if -Wstrict-prototypes.  */
#ifdef __GNUC__
# ifdef YYPARSE_PARAM
int yyparse (void *);
# else
int yyparse (void);
# endif
#endif

/* YY_DECL_VARIABLES -- depending whether we use a pure parser,
   variables are global, or local to YYPARSE.  */

#define YY_DECL_NON_LSP_VARIABLES			\
/* The lookahead symbol.  */				\
int yychar;						\
							\
/* The semantic value of the lookahead symbol. */	\
YYSTYPE yylval;						\
							\
/* Number of parse errors so far.  */			\
int yynerrs;

#if YYLSP_NEEDED
# define YY_DECL_VARIABLES			\
YY_DECL_NON_LSP_VARIABLES			\
						\
/* Location data for the lookahead symbol.  */	\
YYLTYPE yylloc;
#else
# define YY_DECL_VARIABLES			\
YY_DECL_NON_LSP_VARIABLES
#endif


/* If nonreentrant, generate the variables here. */

#if !YYPURE
YY_DECL_VARIABLES
#endif  /* !YYPURE */

int
yyparse (YYPARSE_PARAM_ARG)
     YYPARSE_PARAM_DECL
{
  /* If reentrant, generate the variables here. */
#if YYPURE
  YY_DECL_VARIABLES
#endif  /* !YYPURE */

  register int yystate;
  register int yyn;
  int yyresult;
  /* Number of tokens to shift before error messages enabled.  */
  int yyerrstatus;
  /* Lookahead token as an internal (translated) token number.  */
  int yychar1 = 0;

  /* Three stacks and their tools:
     `yyss': related to states,
     `yyvs': related to semantic values,
     `yyls': related to locations.

     Refer to the stacks thru separate pointers, to allow yyoverflow
     to reallocate them elsewhere.  */

  /* The state stack. */
  short	yyssa[YYINITDEPTH];
  short *yyss = yyssa;
  register short *yyssp;

  /* The semantic value stack.  */
  YYSTYPE yyvsa[YYINITDEPTH];
  YYSTYPE *yyvs = yyvsa;
  register YYSTYPE *yyvsp;

#if YYLSP_NEEDED
  /* The location stack.  */
  YYLTYPE yylsa[YYINITDEPTH];
  YYLTYPE *yyls = yylsa;
  YYLTYPE *yylsp;
#endif

#if YYLSP_NEEDED
# define YYPOPSTACK   (yyvsp--, yyssp--, yylsp--)
#else
# define YYPOPSTACK   (yyvsp--, yyssp--)
#endif

  YYSIZE_T yystacksize = YYINITDEPTH;


  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;
#if YYLSP_NEEDED
  YYLTYPE yyloc;
#endif

  /* When reducing, the number of symbols on the RHS of the reduced
     rule. */
  int yylen;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yystate = 0;
  yyerrstatus = 0;
  yynerrs = 0;
  yychar = YYEMPTY;		/* Cause a token to be read.  */

  /* Initialize stack pointers.
     Waste one element of value and location stack
     so that they stay on the same level as the state stack.
     The wasted elements are never initialized.  */

  yyssp = yyss;
  yyvsp = yyvs;
#if YYLSP_NEEDED
  yylsp = yyls;
#endif
  goto yysetstate;

/*------------------------------------------------------------.
| yynewstate -- Push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
 yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed. so pushing a state here evens the stacks.
     */
  yyssp++;

 yysetstate:
  *yyssp = yystate;

  if (yyssp >= yyss + yystacksize - 1)
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYSIZE_T yysize = yyssp - yyss + 1;

#ifdef yyoverflow
      {
	/* Give user a chance to reallocate the stack. Use copies of
	   these so that the &'s don't force the real ones into
	   memory.  */
	YYSTYPE *yyvs1 = yyvs;
	short *yyss1 = yyss;

	/* Each stack pointer address is followed by the size of the
	   data in use in that stack, in bytes.  */
# if YYLSP_NEEDED
	YYLTYPE *yyls1 = yyls;
	/* This used to be a conditional around just the two extra args,
	   but that might be undefined if yyoverflow is a macro.  */
	yyoverflow ("parser stack overflow",
		    &yyss1, yysize * sizeof (*yyssp),
		    &yyvs1, yysize * sizeof (*yyvsp),
		    &yyls1, yysize * sizeof (*yylsp),
		    &yystacksize);
	yyls = yyls1;
# else
	yyoverflow ("parser stack overflow",
		    &yyss1, yysize * sizeof (*yyssp),
		    &yyvs1, yysize * sizeof (*yyvsp),
		    &yystacksize);
# endif
	yyss = yyss1;
	yyvs = yyvs1;
      }
#else /* no yyoverflow */
# ifndef YYSTACK_RELOCATE
      goto yyoverflowlab;
# else
      /* Extend the stack our own way.  */
      if (yystacksize >= YYMAXDEPTH)
	goto yyoverflowlab;
      yystacksize *= 2;
      if (yystacksize > YYMAXDEPTH)
	yystacksize = YYMAXDEPTH;

      {
	short *yyss1 = yyss;
	union yyalloc *yyptr =
	  (union yyalloc *) YYSTACK_ALLOC (YYSTACK_BYTES (yystacksize));
	if (! yyptr)
	  goto yyoverflowlab;
	YYSTACK_RELOCATE (yyss);
	YYSTACK_RELOCATE (yyvs);
# if YYLSP_NEEDED
	YYSTACK_RELOCATE (yyls);
# endif
# undef YYSTACK_RELOCATE
	if (yyss1 != yyssa)
	  YYSTACK_FREE (yyss1);
      }
# endif
#endif /* no yyoverflow */

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;
#if YYLSP_NEEDED
      yylsp = yyls + yysize - 1;
#endif

      YYDPRINTF ((stderr, "Stack size increased to %lu\n",
		  (unsigned long int) yystacksize));

      if (yyssp >= yyss + yystacksize - 1)
	YYABORT;
    }

  YYDPRINTF ((stderr, "Entering state %d\n", yystate));

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:

/* Do appropriate processing given the current state.  */
/* Read a lookahead token if we need one and don't already have one.  */
/* yyresume: */

  /* First try to decide what to do without reference to lookahead token.  */

  yyn = yypact[yystate];
  if (yyn == YYFLAG)
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* yychar is either YYEMPTY or YYEOF
     or a valid token in external form.  */

  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token: "));
      yychar = YYLEX;
    }

  /* Convert token to internal form (in yychar1) for indexing tables with */

  if (yychar <= 0)		/* This means end of input. */
    {
      yychar1 = 0;
      yychar = YYEOF;		/* Don't call YYLEX any more */

      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else
    {
      yychar1 = YYTRANSLATE (yychar);

#if YYDEBUG
     /* We have to keep this `#if YYDEBUG', since we use variables
	which are defined only if `YYDEBUG' is set.  */
      if (yydebug)
	{
	  YYFPRINTF (stderr, "Next token is %d (%s",
		     yychar, yytname[yychar1]);
	  /* Give the individual parser a way to print the precise
	     meaning of a token, for further debugging info.  */
# ifdef YYPRINT
	  YYPRINT (stderr, yychar, yylval);
# endif
	  YYFPRINTF (stderr, ")\n");
	}
#endif
    }

  yyn += yychar1;
  if (yyn < 0 || yyn > YYLAST || yycheck[yyn] != yychar1)
    goto yydefault;

  yyn = yytable[yyn];

  /* yyn is what to do for this token type in this state.
     Negative => reduce, -yyn is rule number.
     Positive => shift, yyn is new state.
       New state is final state => don't bother to shift,
       just return success.
     0, or most negative number => error.  */

  if (yyn < 0)
    {
      if (yyn == YYFLAG)
	goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }
  else if (yyn == 0)
    goto yyerrlab;

  if (yyn == YYFINAL)
    YYACCEPT;

  /* Shift the lookahead token.  */
  YYDPRINTF ((stderr, "Shifting token %d (%s), ",
	      yychar, yytname[yychar1]));

  /* Discard the token being shifted unless it is eof.  */
  if (yychar != YYEOF)
    yychar = YYEMPTY;

  *++yyvsp = yylval;
#if YYLSP_NEEDED
  *++yylsp = yylloc;
#endif

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  yystate = yyn;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- Do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     `$$ = $1'.

     Otherwise, the following line sets YYVAL to the semantic value of
     the lookahead token.  This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];

#if YYLSP_NEEDED
  /* Similarly for the default location.  Let the user run additional
     commands if for instance locations are ranges.  */
  yyloc = yylsp[1-yylen];
  YYLLOC_DEFAULT (yyloc, (yylsp - yylen), yylen);
#endif

#if YYDEBUG
  /* We have to keep this `#if YYDEBUG', since we use variables which
     are defined only if `YYDEBUG' is set.  */
  if (yydebug)
    {
      int yyi;

      YYFPRINTF (stderr, "Reducing via rule %d (line %d), ",
		 yyn, yyrline[yyn]);

      /* Print the symbols being reduced, and their result.  */
      for (yyi = yyprhs[yyn]; yyrhs[yyi] > 0; yyi++)
	YYFPRINTF (stderr, "%s ", yytname[yyrhs[yyi]]);
      YYFPRINTF (stderr, " -> %s\n", yytname[yyr1[yyn]]);
    }
#endif

  switch (yyn) {

case 1:
#line 105 "/work/vuc/src/ScriptParserExact.y"
{ result = VUC_OWN_AST(new ASTModule(*yyvsp[-2].imports, *yyvsp[-1].vars, *yyvsp[0].functions)); ;
    break;}
case 2:
#line 108 "/work/vuc/src/ScriptParserExact.y"
{ yyval.type=VUC_OWN(new Type(ASTTypeInt, false)); ;
    break;}
case 3:
#line 109 "/work/vuc/src/ScriptParserExact.y"
{ yyval.type=VUC_OWN(new Type(ASTTypeInt, false)); yyval.type->isUnsigned=true; ;
    break;}
case 4:
#line 110 "/work/vuc/src/ScriptParserExact.y"
{ yyval.type=VUC_OWN(new Type(ASTTypeBool, false)); ;
    break;}
case 5:
#line 111 "/work/vuc/src/ScriptParserExact.y"
{ yyval.type=VUC_OWN(new Type(ASTTypeVoid, false)); ;
    break;}
case 6:
#line 112 "/work/vuc/src/ScriptParserExact.y"
{ yyval.type=VUC_OWN(new Type(ASTTypeFloat, false)); ;
    break;}
case 7:
#line 113 "/work/vuc/src/ScriptParserExact.y"
{ yyval.type=VUC_OWN(new Type(ASTTypeFloat4, false)); ;
    break;}
case 8:
#line 116 "/work/vuc/src/ScriptParserExact.y"
{ yyval.expr=VUC_OWN_AST(new ASTConstValExpr(script_line,Type(ASTTypeFloat, false),MLGameString(yyvsp[0].text,false))); ;
    break;}
case 9:
#line 117 "/work/vuc/src/ScriptParserExact.y"
{ yyval.expr=VUC_OWN_AST(new ASTConstValExpr(script_line,Type(ASTTypeBool, false),MLGameString(yyvsp[0].text,false))); ;
    break;}
case 10:
#line 118 "/work/vuc/src/ScriptParserExact.y"
{ yyval.expr=VUC_OWN_AST(new ASTConstValExpr(script_line,Type(ASTTypeInt, false),MLGameString(yyvsp[0].text,false))); ;
    break;}
case 11:
#line 119 "/work/vuc/src/ScriptParserExact.y"
{ yyval.expr=yyvsp[0].lval; ;
    break;}
case 12:
#line 120 "/work/vuc/src/ScriptParserExact.y"
{ yyval.expr=VUC_OWN_AST(new ASTBinExpr(yyvsp[-2].expr,yyvsp[0].expr,ASTBinExpr::Equal)); ;
    break;}
case 13:
#line 121 "/work/vuc/src/ScriptParserExact.y"
{ yyval.expr=VUC_OWN_AST(new ASTBinExpr(yyvsp[-2].expr,yyvsp[0].expr,ASTBinExpr::NEq)); ;
    break;}
case 14:
#line 122 "/work/vuc/src/ScriptParserExact.y"
{ yyval.expr=VUC_OWN_AST(new ASTBinExpr(yyvsp[-2].expr,yyvsp[0].expr,ASTBinExpr::And)); ;
    break;}
case 15:
#line 123 "/work/vuc/src/ScriptParserExact.y"
{ yyval.expr=VUC_OWN_AST(new ASTBinExpr(yyvsp[-2].expr,yyvsp[0].expr,ASTBinExpr::LogicalOr)); ;
    break;}
case 16:
#line 124 "/work/vuc/src/ScriptParserExact.y"
{ yyval.expr=VUC_OWN_AST(new ASTBinExpr(yyvsp[-2].expr,yyvsp[0].expr,ASTBinExpr::Gte)); ;
    break;}
case 17:
#line 125 "/work/vuc/src/ScriptParserExact.y"
{ yyval.expr=VUC_OWN_AST(new ASTBinExpr(yyvsp[-2].expr,yyvsp[0].expr,ASTBinExpr::Lte)); ;
    break;}
case 18:
#line 126 "/work/vuc/src/ScriptParserExact.y"
{ yyval.expr=VUC_OWN_AST(new ASTBinExpr(yyvsp[-2].expr,yyvsp[0].expr,ASTBinExpr::GreaterThan)); ;
    break;}
case 19:
#line 127 "/work/vuc/src/ScriptParserExact.y"
{ yyval.expr=VUC_OWN_AST(new ASTBinExpr(yyvsp[-2].expr,yyvsp[0].expr,ASTBinExpr::LessThan)); ;
    break;}
case 20:
#line 128 "/work/vuc/src/ScriptParserExact.y"
{ yyval.expr=VUC_OWN_AST(new ASTBinExpr(yyvsp[-2].expr,yyvsp[0].expr,ASTBinExpr::Mul)); ;
    break;}
case 21:
#line 129 "/work/vuc/src/ScriptParserExact.y"
{ yyval.expr=VUC_OWN_AST(new ASTBinExpr(yyvsp[-2].expr,yyvsp[0].expr,ASTBinExpr::Div)); ;
    break;}
case 22:
#line 130 "/work/vuc/src/ScriptParserExact.y"
{ yyval.expr=VUC_OWN_AST(new ASTBinExpr(yyvsp[-2].expr,yyvsp[0].expr,ASTBinExpr::Add)); ;
    break;}
case 23:
#line 131 "/work/vuc/src/ScriptParserExact.y"
{ yyval.expr=VUC_OWN_AST(new ASTBinExpr(yyvsp[-2].expr,yyvsp[0].expr,ASTBinExpr::Sub)); ;
    break;}
case 24:
#line 132 "/work/vuc/src/ScriptParserExact.y"
{ yyval.expr=VUC_OWN_AST(new ASTBinExpr(yyvsp[-2].expr,yyvsp[0].expr,ASTBinExpr::BitwiseAnd)); ;
    break;}
case 25:
#line 133 "/work/vuc/src/ScriptParserExact.y"
{ yyval.expr=VUC_OWN_AST(new ASTBinExpr(yyvsp[-2].expr,yyvsp[0].expr,ASTBinExpr::BitwiseOr)); ;
    break;}
case 26:
#line 134 "/work/vuc/src/ScriptParserExact.y"
{ yyval.expr=VUC_OWN_AST(new ASTUnExpr(yyvsp[0].expr,ASTUnExpr::Negate)); ;
    break;}
case 27:
#line 135 "/work/vuc/src/ScriptParserExact.y"
{ yyval.expr=VUC_OWN_AST(new ASTUnExpr(yyvsp[0].expr,ASTUnExpr::Not)); ;
    break;}
case 28:
#line 136 "/work/vuc/src/ScriptParserExact.y"
{ yyval.expr=VUC_OWN_AST(new ASTUnExpr(yyvsp[-1].expr,ASTUnExpr::ToInt)); ;
    break;}
case 29:
#line 137 "/work/vuc/src/ScriptParserExact.y"
{ yyval.expr=VUC_OWN_AST(new ASTUnExpr(yyvsp[-1].expr,ASTUnExpr::ToFloat)); ;
    break;}
case 30:
#line 138 "/work/vuc/src/ScriptParserExact.y"
{ yyval.expr=VUC_OWN_AST(new ASTUnExpr(yyvsp[-1].expr,ASTUnExpr::ToFloat4)); ;
    break;}
case 31:
#line 139 "/work/vuc/src/ScriptParserExact.y"
{ yyval.expr=yyvsp[-1].expr; ;
    break;}
case 32:
#line 140 "/work/vuc/src/ScriptParserExact.y"
{ yyval.expr=VUC_OWN_AST(new ASTFunCallExpr(yyvsp[0].call)); ;
    break;}
case 33:
#line 143 "/work/vuc/src/ScriptParserExact.y"
{ yyval.lval=VUC_OWN_AST(new ASTLValIDExpr(script_line,MLGameString(yyvsp[0].text,false))); ;
    break;}
case 34:
#line 144 "/work/vuc/src/ScriptParserExact.y"
{ yyval.lval=VUC_OWN_AST(new ASTLValArrayExpr(yyvsp[-3].lval,yyvsp[-1].expr)); ;
    break;}
case 35:
#line 145 "/work/vuc/src/ScriptParserExact.y"
{ yyval.lval=VUC_OWN_AST(new ASTLValMemExpr(yyvsp[-2].lval,VUC_OWN_AST(new ASTLValIDExpr(script_line,MLGameString(yyvsp[0].text,false))))); ;
    break;}
case 36:
#line 148 "/work/vuc/src/ScriptParserExact.y"
{ yyval.stmt=VUC_OWN_AST(new ASTIfStmt(yyvsp[-2].expr,yyvsp[0].stmt)); ;
    break;}
case 37:
#line 149 "/work/vuc/src/ScriptParserExact.y"
{ yyval.stmt=VUC_OWN_AST(new ASTIfStmt(yyvsp[-4].expr,yyvsp[-2].stmt,yyvsp[0].stmt)); ;
    break;}
case 38:
#line 150 "/work/vuc/src/ScriptParserExact.y"
{ yyval.stmt=VUC_OWN_AST(new ASTForStmt(0,yyvsp[-2].expr,0,yyvsp[0].stmt)); ;
    break;}
case 39:
#line 151 "/work/vuc/src/ScriptParserExact.y"
{ yyval.stmt=VUC_OWN_AST(new ASTDoStmt(yyvsp[-2].expr,yyvsp[-5].stmt)); ;
    break;}
case 40:
#line 152 "/work/vuc/src/ScriptParserExact.y"
{ yyval.stmt=yyvsp[-1].stmt; ;
    break;}
case 41:
#line 153 "/work/vuc/src/ScriptParserExact.y"
{ yyval.stmt=yyvsp[0].stmt; ;
    break;}
case 42:
#line 154 "/work/vuc/src/ScriptParserExact.y"
{ yyval.stmt=yyvsp[0].stmt; ;
    break;}
case 43:
#line 155 "/work/vuc/src/ScriptParserExact.y"
{ yyval.stmt=VUC_OWN_AST(new ASTFunCallStmt(yyvsp[-1].call)); ;
    break;}
case 44:
#line 156 "/work/vuc/src/ScriptParserExact.y"
{ yyval.stmt=VUC_OWN_AST(new ASTVarDeclStmt(yyvsp[0].var)); ;
    break;}
case 45:
#line 157 "/work/vuc/src/ScriptParserExact.y"
{ yyval.stmt=VUC_OWN_AST(new ASTReturnStmt(script_line,VUC_OWN_AST(new ASTAssignStmt(VUC_OWN_AST(new ASTLValIDExpr(script_line,ASTReturnStmt::regName)),yyvsp[-1].expr)))); ;
    break;}
case 46:
#line 158 "/work/vuc/src/ScriptParserExact.y"
{ yyval.stmt=VUC_OWN_AST(new ASTReturnStmt(script_line)); ;
    break;}
case 47:
#line 159 "/work/vuc/src/ScriptParserExact.y"
{ yyval.stmt=VUC_OWN_AST(new ASTBreakStmt(script_line)); ;
    break;}
case 48:
#line 160 "/work/vuc/src/ScriptParserExact.y"
{ yyval.stmt=VUC_OWN_AST(new ASTAsmStmt(script_line,asmBuffer)); ;
    break;}
case 49:
#line 163 "/work/vuc/src/ScriptParserExact.y"
{ yyval.stmt=VUC_OWN_AST(new ASTAssignStmt(yyvsp[-2].lval,yyvsp[0].expr)); ;
    break;}
case 50:
#line 164 "/work/vuc/src/ScriptParserExact.y"
{ yyval.stmt=VUC_OWN_AST(new ASTAssignStmt(yyvsp[-2].lval,VUC_OWN_AST(new ASTBinExpr(yyvsp[-2].lval,yyvsp[0].expr,ASTBinExpr::Add)))); ;
    break;}
case 51:
#line 165 "/work/vuc/src/ScriptParserExact.y"
{ yyval.stmt=VUC_OWN_AST(new ASTAssignStmt(yyvsp[-2].lval,VUC_OWN_AST(new ASTBinExpr(yyvsp[-2].lval,yyvsp[0].expr,ASTBinExpr::Sub)))); ;
    break;}
case 52:
#line 166 "/work/vuc/src/ScriptParserExact.y"
{ yyval.stmt=VUC_OWN_AST(new ASTAssignStmt(yyvsp[-2].lval,VUC_OWN_AST(new ASTBinExpr(yyvsp[-2].lval,yyvsp[0].expr,ASTBinExpr::Mul)))); ;
    break;}
case 53:
#line 167 "/work/vuc/src/ScriptParserExact.y"
{ yyval.stmt=VUC_OWN_AST(new ASTAssignStmt(yyvsp[-1].lval,VUC_OWN_AST(new ASTBinExpr(yyvsp[-1].lval,VUC_OWN_AST(new ASTConstValExpr(script_line,Type(ASTTypeInt, false),MLGameString("1",false))),ASTBinExpr::Add)))); ;
    break;}
case 54:
#line 168 "/work/vuc/src/ScriptParserExact.y"
{ yyval.stmt=VUC_OWN_AST(new ASTAssignStmt(yyvsp[0].lval,VUC_OWN_AST(new ASTBinExpr(yyvsp[0].lval,VUC_OWN_AST(new ASTConstValExpr(script_line,Type(ASTTypeInt, false),MLGameString("1",false))),ASTBinExpr::Add)))); ;
    break;}
case 55:
#line 169 "/work/vuc/src/ScriptParserExact.y"
{ yyval.stmt=VUC_OWN_AST(new ASTAssignStmt(yyvsp[-1].lval,VUC_OWN_AST(new ASTBinExpr(yyvsp[-1].lval,VUC_OWN_AST(new ASTConstValExpr(script_line,Type(ASTTypeInt, false),MLGameString("1",false))),ASTBinExpr::Sub)))); ;
    break;}
case 56:
#line 170 "/work/vuc/src/ScriptParserExact.y"
{ yyval.stmt=VUC_OWN_AST(new ASTAssignStmt(yyvsp[0].lval,VUC_OWN_AST(new ASTBinExpr(yyvsp[0].lval,VUC_OWN_AST(new ASTConstValExpr(script_line,Type(ASTTypeInt, false),MLGameString("1",false))),ASTBinExpr::Sub)))); ;
    break;}
case 57:
#line 173 "/work/vuc/src/ScriptParserExact.y"
{ yyval.var=0; ;
    break;}
case 58:
#line 174 "/work/vuc/src/ScriptParserExact.y"
{ yyval.var=yyvsp[-2].var; yyval.var->initializer=VUC_OWN_AST(new ASTAssignStmt(VUC_OWN_AST(new ASTLValIDExpr(script_line,yyvsp[-2].var->name)),yyvsp[0].expr)); ;
    break;}
case 59:
#line 177 "/work/vuc/src/ScriptParserExact.y"
{ yyval.expr=0; ;
    break;}
case 60:
#line 178 "/work/vuc/src/ScriptParserExact.y"
{ yyval.expr=yyvsp[0].expr; ;
    break;}
case 61:
#line 181 "/work/vuc/src/ScriptParserExact.y"
{ yyval.stmt=0; ;
    break;}
case 62:
#line 182 "/work/vuc/src/ScriptParserExact.y"
{ yyval.stmt=yyvsp[0].stmt; ;
    break;}
case 63:
#line 185 "/work/vuc/src/ScriptParserExact.y"
{ yyval.stmt=VUC_OWN_AST(new ASTForStmt(yyvsp[-6].var,yyvsp[-4].expr,yyvsp[-2].stmt,yyvsp[0].stmt)); ;
    break;}
case 64:
#line 188 "/work/vuc/src/ScriptParserExact.y"
{ yyval.call=VUC_OWN_AST(new ASTFunCall(yyvsp[-3].lval->line,yyvsp[-3].lval,*yyvsp[-1].exprs)); ;
    break;}
case 65:
#line 191 "/work/vuc/src/ScriptParserExact.y"
{ yyval.stmts=yyvsp[-1].stmts; yyvsp[-1].stmts->Append(yyvsp[0].stmt); ;
    break;}
case 66:
#line 192 "/work/vuc/src/ScriptParserExact.y"
{ yyval.stmts=VUC_OWN(new ASTNodeList<ASTStmt *>); ;
    break;}
case 67:
#line 195 "/work/vuc/src/ScriptParserExact.y"
{ yyval.stmt=VUC_OWN_AST(new ASTBlockStmt(*yyvsp[-1].stmts,script_line)); ;
    break;}
case 68:
#line 198 "/work/vuc/src/ScriptParserExact.y"
{ yyvsp[-1].type->isConstant=true; yyval.var=VUC_OWN_AST(new ASTVarDecl(script_line,yyvsp[-1].type,MLGameString(yyvsp[0].text,false))); ;
    break;}
case 69:
#line 199 "/work/vuc/src/ScriptParserExact.y"
{ yyval.var=VUC_OWN_AST(new ASTVarDecl(script_line,yyvsp[-1].type,MLGameString(yyvsp[0].text,false))); ;
    break;}
case 70:
#line 200 "/work/vuc/src/ScriptParserExact.y"
{ yyvsp[-4].type->arrayLength=ParserArrayLength(yyvsp[-1].text); yyvsp[-4].type->unsizedArray=false; yyvsp[-4].type->flags|=TypeArrayFlag; yyval.var=VUC_OWN_AST(new ASTArrayVarDecl(script_line,yyvsp[-4].type,MLGameString(yyvsp[-3].text,false),MLGameString(yyvsp[-1].text,false))); ;
    break;}
case 71:
#line 201 "/work/vuc/src/ScriptParserExact.y"
{ yyvsp[-3].type->arrayLength=0; yyvsp[-3].type->unsizedArray=true; yyvsp[-3].type->flags|=TypeArrayFlag; yyval.var=VUC_OWN_AST(new ASTArrayVarDecl(script_line,yyvsp[-3].type,MLGameString(yyvsp[-2].text,false),MLGameString("",false))); ;
    break;}
case 72:
#line 204 "/work/vuc/src/ScriptParserExact.y"
{ yyval.var=yyvsp[-3].var; yyval.var->initializer=VUC_OWN_AST(new ASTAssignStmt(VUC_OWN_AST(new ASTLValIDExpr(script_line,yyvsp[-3].var->name)),yyvsp[-1].expr,true)); ;
    break;}
case 73:
#line 205 "/work/vuc/src/ScriptParserExact.y"
{ yyval.var=yyvsp[-1].var; ;
    break;}
case 74:
#line 208 "/work/vuc/src/ScriptParserExact.y"
{ yyval.func=VUC_OWN_AST(new ASTFuncDecl(script_line,MLGameString(yyvsp[-3].text,false),*yyvsp[-1].vars)); ;
    break;}
case 75:
#line 209 "/work/vuc/src/ScriptParserExact.y"
{ yyval.func=VUC_OWN_AST(new ASTFuncDecl(script_line,MLGameString(yyvsp[-2].text,false),ASTNodeList<ASTVarDecl *>())); ;
    break;}
case 76:
#line 212 "/work/vuc/src/ScriptParserExact.y"
{ yyval.vars=VUC_OWN(new ASTNodeList<ASTVarDecl *>); yyval.vars->Append(yyvsp[0].var); ;
    break;}
case 77:
#line 213 "/work/vuc/src/ScriptParserExact.y"
{ yyval.vars=yyvsp[-2].vars; yyvsp[-2].vars->Append(yyvsp[0].var); ;
    break;}
case 78:
#line 216 "/work/vuc/src/ScriptParserExact.y"
{ yyval.exprs=VUC_OWN(new ASTNodeList<ASTExpr *>); ;
    break;}
case 79:
#line 217 "/work/vuc/src/ScriptParserExact.y"
{ yyval.exprs=yyvsp[0].exprs; ;
    break;}
case 80:
#line 220 "/work/vuc/src/ScriptParserExact.y"
{ yyval.exprs=VUC_OWN(new ASTNodeList<ASTExpr *>); yyval.exprs->Append(yyvsp[0].expr); ;
    break;}
case 81:
#line 221 "/work/vuc/src/ScriptParserExact.y"
{ yyval.exprs=yyvsp[-2].exprs; yyval.exprs->Append(yyvsp[0].expr); ;
    break;}
case 82:
#line 224 "/work/vuc/src/ScriptParserExact.y"
{ yyval.function=VUC_OWN_AST(new ASTFunctionDecl(yyvsp[-2].type,yyvsp[-1].func,yyvsp[0].stmt)); ;
    break;}
case 83:
#line 225 "/work/vuc/src/ScriptParserExact.y"
{ yyval.function=VUC_OWN_AST(new ASTFunctionDecl(yyvsp[-2].type,yyvsp[-1].func,0)); ;
    break;}
case 84:
#line 228 "/work/vuc/src/ScriptParserExact.y"
{ yyvsp[-1].functions->Append(yyvsp[0].function); yyval.functions=yyvsp[-1].functions; ;
    break;}
case 85:
#line 229 "/work/vuc/src/ScriptParserExact.y"
{ yyval.functions=VUC_OWN(new ASTNodeList<ASTDecl *>); ;
    break;}
case 86:
#line 232 "/work/vuc/src/ScriptParserExact.y"
{ yyvsp[-3].imports->Append(MLGameString(yyvsp[-1].text,false)); yyval.imports=yyvsp[-3].imports; ;
    break;}
case 87:
#line 233 "/work/vuc/src/ScriptParserExact.y"
{ yyval.imports=VUC_OWN(new ASTNodeList<MLGameString>); ;
    break;}
case 88:
#line 236 "/work/vuc/src/ScriptParserExact.y"
{ yyvsp[-4].type->isConstant=true; yyvsp[-6].vars->Append(VUC_OWN_AST(new ASTVarDecl(script_line,yyvsp[-4].type,MLGameString(yyvsp[-3].text,false),VUC_OWN_AST(new ASTAssignStmt(VUC_OWN_AST(new ASTLValIDExpr(script_line,MLGameString(yyvsp[-3].text,false))),VUC_OWN_AST(new ASTConstValExpr(script_line,Type(ASTTypeInt, false),MLGameString(yyvsp[-1].text,false))),true))))); yyval.vars=yyvsp[-6].vars; ;
    break;}
case 89:
#line 237 "/work/vuc/src/ScriptParserExact.y"
{ yyval.vars=VUC_OWN(new ASTNodeList<ASTVarDecl *>); ;
    break;}
}

#line 705 "/toolchain/bison135/root/usr/share/bison/bison.simple"


  yyvsp -= yylen;
  yyssp -= yylen;
#if YYLSP_NEEDED
  yylsp -= yylen;
#endif

#if YYDEBUG
  if (yydebug)
    {
      short *yyssp1 = yyss - 1;
      YYFPRINTF (stderr, "state stack now");
      while (yyssp1 != yyssp)
	YYFPRINTF (stderr, " %d", *++yyssp1);
      YYFPRINTF (stderr, "\n");
    }
#endif

  *++yyvsp = yyval;
#if YYLSP_NEEDED
  *++yylsp = yyloc;
#endif

  /* Now `shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */

  yyn = yyr1[yyn];

  yystate = yypgoto[yyn - YYNTBASE] + *yyssp;
  if (yystate >= 0 && yystate <= YYLAST && yycheck[yystate] == *yyssp)
    yystate = yytable[yystate];
  else
    yystate = yydefgoto[yyn - YYNTBASE];

  goto yynewstate;


/*------------------------------------.
| yyerrlab -- here on detecting error |
`------------------------------------*/
yyerrlab:
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;

#ifdef YYERROR_VERBOSE
      yyn = yypact[yystate];

      if (yyn > YYFLAG && yyn < YYLAST)
	{
	  YYSIZE_T yysize = 0;
	  char *yymsg;
	  int yyx, yycount;

	  yycount = 0;
	  /* Start YYX at -YYN if negative to avoid negative indexes in
	     YYCHECK.  */
	  for (yyx = yyn < 0 ? -yyn : 0;
	       yyx < (int) (sizeof (yytname) / sizeof (char *)); yyx++)
	    if (yycheck[yyx + yyn] == yyx)
	      yysize += yystrlen (yytname[yyx]) + 15, yycount++;
	  yysize += yystrlen ("parse error, unexpected ") + 1;
	  yysize += yystrlen (yytname[YYTRANSLATE (yychar)]);
	  yymsg = (char *) YYSTACK_ALLOC (yysize);
	  if (yymsg != 0)
	    {
	      char *yyp = yystpcpy (yymsg, "parse error, unexpected ");
	      yyp = yystpcpy (yyp, yytname[YYTRANSLATE (yychar)]);

	      if (yycount < 5)
		{
		  yycount = 0;
		  for (yyx = yyn < 0 ? -yyn : 0;
		       yyx < (int) (sizeof (yytname) / sizeof (char *));
		       yyx++)
		    if (yycheck[yyx + yyn] == yyx)
		      {
			const char *yyq = ! yycount ? ", expecting " : " or ";
			yyp = yystpcpy (yyp, yyq);
			yyp = yystpcpy (yyp, yytname[yyx]);
			yycount++;
		      }
		}
	      yyerror (yymsg);
	      YYSTACK_FREE (yymsg);
	    }
	  else
	    yyerror ("parse error; also virtual memory exhausted");
	}
      else
#endif /* defined (YYERROR_VERBOSE) */
	yyerror ("parse error");
    }
  goto yyerrlab1;


/*--------------------------------------------------.
| yyerrlab1 -- error raised explicitly by an action |
`--------------------------------------------------*/
yyerrlab1:
  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
	 error, discard it.  */

      /* return failure if at end of input */
      if (yychar == YYEOF)
	YYABORT;
      YYDPRINTF ((stderr, "Discarding token %d (%s).\n",
		  yychar, yytname[yychar1]));
      yychar = YYEMPTY;
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */

  yyerrstatus = 3;		/* Each real token shifted decrements this */

  goto yyerrhandle;


/*-------------------------------------------------------------------.
| yyerrdefault -- current state does not do anything special for the |
| error token.                                                       |
`-------------------------------------------------------------------*/
yyerrdefault:
#if 0
  /* This is wrong; only states that explicitly want error tokens
     should shift them.  */

  /* If its default is to accept any token, ok.  Otherwise pop it.  */
  yyn = yydefact[yystate];
  if (yyn)
    goto yydefault;
#endif


/*---------------------------------------------------------------.
| yyerrpop -- pop the current state because it cannot handle the |
| error token                                                    |
`---------------------------------------------------------------*/
yyerrpop:
  if (yyssp == yyss)
    YYABORT;
  yyvsp--;
  yystate = *--yyssp;
#if YYLSP_NEEDED
  yylsp--;
#endif

#if YYDEBUG
  if (yydebug)
    {
      short *yyssp1 = yyss - 1;
      YYFPRINTF (stderr, "Error: state stack now");
      while (yyssp1 != yyssp)
	YYFPRINTF (stderr, " %d", *++yyssp1);
      YYFPRINTF (stderr, "\n");
    }
#endif

/*--------------.
| yyerrhandle.  |
`--------------*/
yyerrhandle:
  yyn = yypact[yystate];
  if (yyn == YYFLAG)
    goto yyerrdefault;

  yyn += YYTERROR;
  if (yyn < 0 || yyn > YYLAST || yycheck[yyn] != YYTERROR)
    goto yyerrdefault;

  yyn = yytable[yyn];
  if (yyn < 0)
    {
      if (yyn == YYFLAG)
	goto yyerrpop;
      yyn = -yyn;
      goto yyreduce;
    }
  else if (yyn == 0)
    goto yyerrpop;

  if (yyn == YYFINAL)
    YYACCEPT;

  YYDPRINTF ((stderr, "Shifting error token, "));

  *++yyvsp = yylval;
#if YYLSP_NEEDED
  *++yylsp = yylloc;
#endif

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturn;

/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturn;

/*---------------------------------------------.
| yyoverflowab -- parser overflow comes here.  |
`---------------------------------------------*/
yyoverflowlab:
  yyerror ("parser stack overflow");
  yyresult = 2;
  /* Fall through.  */

yyreturn:
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
  return yyresult;
}
#line 238 "/work/vuc/src/ScriptParserExact.y"

