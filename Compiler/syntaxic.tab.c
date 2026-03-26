
/* A Bison parser, made by GNU Bison 2.4.1.  */

/* Skeleton implementation for Bison's Yacc-like parsers in C
   
      Copyright (C) 1984, 1989, 1990, 2000, 2001, 2002, 2003, 2004, 2005, 2006
   Free Software Foundation, Inc.
   
   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.
   
   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.
   
   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <http://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.
   
   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output.  */
#define YYBISON 1

/* Bison version.  */
#define YYBISON_VERSION "2.4.1"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1

/* Using locations.  */
#define YYLSP_NEEDED 1



/* Copy the first part of user declarations.  */

/* Line 189 of yacc.c  */
#line 9 "syntaxic.y"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "table_Hashage.h"
#include "quad.h"
#include "optimizer.h"
#include "codegen.h"

/* ------- Tables globales ------- */
SymbolTable symtable;
QuadTable   quadtable;

/* ------- Fonctions utilitaires ------- */
extern int  yylex(void);
extern int  yylineno;
extern int  yycolumn;
extern char *yytext;

void yyerror(const char *msg);

static void report_error(const char *type, int line, int col, const char *entity) {
    fprintf(stderr, "%s, ligne %d, colonne %d, entite : '%s'\n",
            type, line, col, entity);
}

static DataType current_type = TYPE_UNKNOWN;

/* Helper : new temp as string (static buffer) */
static char _tmp_buf[MAX_ARG_LEN];
static char *new_temp(void) {
    char *t = qt_new_temp(&quadtable);
    strncpy(_tmp_buf, t, MAX_ARG_LEN - 1);
    return _tmp_buf;
}
static char *new_label(void) {
    return qt_new_label(&quadtable);
}


/* Line 189 of yacc.c  */
#line 114 "syntaxic.tab.c"

/* Enabling traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif

/* Enabling verbose error messages.  */
#ifdef YYERROR_VERBOSE
# undef YYERROR_VERBOSE
# define YYERROR_VERBOSE 1
#else
# define YYERROR_VERBOSE 0
#endif

/* Enabling the token table.  */
#ifndef YYTOKEN_TABLE
# define YYTOKEN_TABLE 0
#endif


/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     T_BEGINPROJECT = 258,
     T_ENDPROJECT = 259,
     T_SETUP = 260,
     T_RUN = 261,
     T_DEFINE = 262,
     T_CONST = 263,
     T_INTEGER = 264,
     T_FLOAT = 265,
     T_IF = 266,
     T_THEN = 267,
     T_ELSE = 268,
     T_ENDIF = 269,
     T_LOOP = 270,
     T_WHILE = 271,
     T_ENDLOOP = 272,
     T_FOR = 273,
     T_IN = 274,
     T_TO = 275,
     T_ENDFOR = 276,
     T_AND = 277,
     T_OR = 278,
     T_NON = 279,
     T_OUT = 280,
     T_IDENT = 281,
     T_STRING = 282,
     T_CONST_INT = 283,
     T_CONST_FLOAT = 284,
     T_ASSIGN = 285,
     T_EQ_INIT = 286,
     T_LE = 287,
     T_GE = 288,
     T_EQ = 289,
     T_NEQ = 290,
     T_LT = 291,
     T_GT = 292,
     T_PLUS = 293,
     T_MINUS = 294,
     T_MUL = 295,
     T_DIV = 296,
     T_SEMI = 297,
     T_COLON = 298,
     T_PIPE = 299,
     T_LBRACE = 300,
     T_RBRACE = 301,
     T_LBRACK = 302,
     T_RBRACK = 303,
     T_LPAREN = 304,
     T_RPAREN = 305,
     T_COMMA = 306
   };
#endif



#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
{

/* Line 214 of yacc.c  */
#line 51 "syntaxic.y"

    int        int_val;
    float      float_val;
    char      *str_val;   /* identificateur ou temporaire alloué par strdup */
    DataType   dtype;



/* Line 214 of yacc.c  */
#line 210 "syntaxic.tab.c"
} YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
#endif

#if ! defined YYLTYPE && ! defined YYLTYPE_IS_DECLARED
typedef struct YYLTYPE
{
  int first_line;
  int first_column;
  int last_line;
  int last_column;
} YYLTYPE;
# define yyltype YYLTYPE /* obsolescent; will be withdrawn */
# define YYLTYPE_IS_DECLARED 1
# define YYLTYPE_IS_TRIVIAL 1
#endif


/* Copy the second part of user declarations.  */


/* Line 264 of yacc.c  */
#line 235 "syntaxic.tab.c"

#ifdef short
# undef short
#endif

#ifdef YYTYPE_UINT8
typedef YYTYPE_UINT8 yytype_uint8;
#else
typedef unsigned char yytype_uint8;
#endif

#ifdef YYTYPE_INT8
typedef YYTYPE_INT8 yytype_int8;
#elif (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
typedef signed char yytype_int8;
#else
typedef short int yytype_int8;
#endif

#ifdef YYTYPE_UINT16
typedef YYTYPE_UINT16 yytype_uint16;
#else
typedef unsigned short int yytype_uint16;
#endif

#ifdef YYTYPE_INT16
typedef YYTYPE_INT16 yytype_int16;
#else
typedef short int yytype_int16;
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif ! defined YYSIZE_T && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned int
# endif
#endif

#define YYSIZE_MAXIMUM ((YYSIZE_T) -1)

#ifndef YY_
# if YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(msgid) dgettext ("bison-runtime", msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(msgid) msgid
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YYUSE(e) ((void) (e))
#else
# define YYUSE(e) /* empty */
#endif

/* Identity function, used to suppress warnings about constant conditions.  */
#ifndef lint
# define YYID(n) (n)
#else
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static int
YYID (int yyi)
#else
static int
YYID (yyi)
    int yyi;
#endif
{
  return yyi;
}
#endif

#if ! defined yyoverflow || YYERROR_VERBOSE

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#     ifndef _STDLIB_H
#      define _STDLIB_H 1
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's `empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (YYID (0))
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined _STDLIB_H \
       && ! ((defined YYMALLOC || defined malloc) \
	     && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef _STDLIB_H
#    define _STDLIB_H 1
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* ! defined yyoverflow || YYERROR_VERBOSE */


#if (! defined yyoverflow \
     && (! defined __cplusplus \
	 || (defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL \
	     && defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yytype_int16 yyss_alloc;
  YYSTYPE yyvs_alloc;
  YYLTYPE yyls_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (sizeof (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (sizeof (yytype_int16) + sizeof (YYSTYPE) + sizeof (YYLTYPE)) \
      + 2 * YYSTACK_GAP_MAXIMUM)

/* Copy COUNT objects from FROM to TO.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(To, From, Count) \
      __builtin_memcpy (To, From, (Count) * sizeof (*(From)))
#  else
#   define YYCOPY(To, From, Count)		\
      do					\
	{					\
	  YYSIZE_T yyi;				\
	  for (yyi = 0; yyi < (Count); yyi++)	\
	    (To)[yyi] = (From)[yyi];		\
	}					\
      while (YYID (0))
#  endif
# endif

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)				\
    do									\
      {									\
	YYSIZE_T yynewbytes;						\
	YYCOPY (&yyptr->Stack_alloc, Stack, yysize);			\
	Stack = &yyptr->Stack_alloc;					\
	yynewbytes = yystacksize * sizeof (*Stack) + YYSTACK_GAP_MAXIMUM; \
	yyptr += yynewbytes / sizeof (*yyptr);				\
      }									\
    while (YYID (0))

#endif

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  4
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   223

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  52
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  25
/* YYNRULES -- Number of rules.  */
#define YYNRULES  61
/* YYNRULES -- Number of states.  */
#define YYNSTATES  172

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   306

#define YYTRANSLATE(YYX)						\
  ((unsigned int) (YYX) <= YYMAXUTOK ? yytranslate[YYX] : YYUNDEFTOK)

/* YYTRANSLATE[YYLEX] -- Bison symbol number corresponding to YYLEX.  */
static const yytype_uint8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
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
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51
};

#if YYDEBUG
/* YYPRHS[YYN] -- Index of the first RHS symbol of rule number YYN in
   YYRHS.  */
static const yytype_uint16 yyprhs[] =
{
       0,     0,     3,    17,    20,    21,    23,    25,    31,    39,
      47,    57,    59,    63,    71,    79,    82,    84,    86,    89,
      90,    92,    94,    96,    98,   100,   102,   105,   110,   118,
     119,   120,   138,   139,   151,   152,   165,   167,   169,   175,
     181,   183,   187,   189,   191,   195,   199,   203,   207,   211,
     213,   218,   220,   222,   226,   230,   234,   238,   242,   246,
     252,   258
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int8 yyrhs[] =
{
      53,     0,    -1,     3,    26,    42,     5,    43,    54,     6,
      43,    45,    60,    46,     4,    42,    -1,    54,    55,    -1,
      -1,    56,    -1,    58,    -1,     7,    57,    43,    59,    42,
      -1,     7,    57,    43,    59,    31,    28,    42,    -1,     7,
      57,    43,    59,    31,    29,    42,    -1,     7,    57,    43,
      47,    59,    42,    28,    48,    42,    -1,    26,    -1,    57,
      44,    26,    -1,     8,    26,    43,     9,    31,    28,    42,
      -1,     8,    26,    43,    10,    31,    29,    42,    -1,     1,
      42,    -1,     9,    -1,    10,    -1,    60,    61,    -1,    -1,
      62,    -1,    63,    -1,    66,    -1,    68,    -1,    71,    -1,
      72,    -1,     1,    42,    -1,    26,    30,    75,    42,    -1,
      26,    47,    75,    48,    30,    75,    42,    -1,    -1,    -1,
      11,    49,    76,    50,    12,    43,    45,    64,    60,    46,
      13,    65,    45,    60,    46,    14,    42,    -1,    -1,    15,
      16,    67,    49,    76,    50,    45,    60,    46,    17,    42,
      -1,    -1,    18,    26,    19,    70,    20,    70,    45,    69,
      60,    46,    21,    42,    -1,    28,    -1,    26,    -1,    19,
      49,    26,    50,    42,    -1,    25,    49,    73,    50,    42,
      -1,    74,    -1,    73,    51,    74,    -1,    27,    -1,    26,
      -1,    75,    38,    75,    -1,    75,    39,    75,    -1,    75,
      40,    75,    -1,    75,    41,    75,    -1,    49,    75,    50,
      -1,    26,    -1,    26,    47,    75,    48,    -1,    28,    -1,
      29,    -1,    75,    37,    75,    -1,    75,    36,    75,    -1,
      75,    33,    75,    -1,    75,    32,    75,    -1,    75,    34,
      75,    -1,    75,    35,    75,    -1,    49,    76,    22,    76,
      50,    -1,    49,    76,    23,    76,    50,    -1,    24,    49,
      76,    50,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,    89,    89,   130,   131,   135,   136,   140,   143,   151,
     154,   159,   171,   186,   202,   217,   222,   223,   231,   232,
     236,   237,   238,   239,   240,   241,   242,   248,   262,   281,
     294,   279,   304,   303,   323,   321,   354,   360,   372,   386,
     390,   391,   395,   400,   417,   424,   431,   438,   445,   447,
     455,   469,   475,   488,   494,   500,   506,   512,   518,   524,
     530,   536
};
#endif

#if YYDEBUG || YYERROR_VERBOSE || YYTOKEN_TABLE
/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "$end", "error", "$undefined", "T_BEGINPROJECT", "T_ENDPROJECT",
  "T_SETUP", "T_RUN", "T_DEFINE", "T_CONST", "T_INTEGER", "T_FLOAT",
  "T_IF", "T_THEN", "T_ELSE", "T_ENDIF", "T_LOOP", "T_WHILE", "T_ENDLOOP",
  "T_FOR", "T_IN", "T_TO", "T_ENDFOR", "T_AND", "T_OR", "T_NON", "T_OUT",
  "T_IDENT", "T_STRING", "T_CONST_INT", "T_CONST_FLOAT", "T_ASSIGN",
  "T_EQ_INIT", "T_LE", "T_GE", "T_EQ", "T_NEQ", "T_LT", "T_GT", "T_PLUS",
  "T_MINUS", "T_MUL", "T_DIV", "T_SEMI", "T_COLON", "T_PIPE", "T_LBRACE",
  "T_RBRACE", "T_LBRACK", "T_RBRACK", "T_LPAREN", "T_RPAREN", "T_COMMA",
  "$accept", "programme", "partie_declarations", "declaration",
  "decl_define", "liste_vars", "decl_constante", "type",
  "partie_instructions", "instruction", "affectation", "condition", "$@1",
  "$@2", "boucle_while", "$@3", "boucle_for", "$@4", "borne_for",
  "lecture", "ecriture", "liste_out", "elem_out", "expression",
  "condition_expr", 0
};
#endif

# ifdef YYPRINT
/* YYTOKNUM[YYLEX-NUM] -- Internal token number corresponding to
   token YYLEX-NUM.  */
static const yytype_uint16 yytoknum[] =
{
       0,   256,   257,   258,   259,   260,   261,   262,   263,   264,
     265,   266,   267,   268,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,   288,   289,   290,   291,   292,   293,   294,
     295,   296,   297,   298,   299,   300,   301,   302,   303,   304,
     305,   306
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_uint8 yyr1[] =
{
       0,    52,    53,    54,    54,    55,    55,    56,    56,    56,
      56,    57,    57,    58,    58,    58,    59,    59,    60,    60,
      61,    61,    61,    61,    61,    61,    61,    62,    62,    64,
      65,    63,    67,    66,    69,    68,    70,    70,    71,    72,
      73,    73,    74,    74,    75,    75,    75,    75,    75,    75,
      75,    75,    75,    76,    76,    76,    76,    76,    76,    76,
      76,    76
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,    13,     2,     0,     1,     1,     5,     7,     7,
       9,     1,     3,     7,     7,     2,     1,     1,     2,     0,
       1,     1,     1,     1,     1,     1,     2,     4,     7,     0,
       0,    17,     0,    11,     0,    12,     1,     1,     5,     5,
       1,     3,     1,     1,     3,     3,     3,     3,     3,     1,
       4,     1,     1,     3,     3,     3,     3,     3,     3,     5,
       5,     4
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
       0,     0,     0,     0,     1,     0,     0,     4,     0,     0,
       0,     0,     0,     3,     5,     6,    15,     0,    11,     0,
       0,    19,     0,     0,     0,     0,    16,    17,     0,     0,
      12,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    18,    20,    21,    22,    23,    24,    25,     0,     0,
       7,     0,     0,    26,     0,    32,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    49,    51,
      52,     0,     0,     0,     0,     0,     0,    43,    42,     0,
      40,     0,     0,     0,     2,     0,     8,     9,    13,    14,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,    36,     0,     0,
       0,     0,     0,    27,     0,     0,     0,     0,    48,     0,
       0,    56,    55,    57,    58,    54,    53,    44,    45,    46,
      47,     0,     0,     0,    38,    39,    41,     0,    10,    61,
      50,     0,     0,     0,     0,     0,     0,    59,    60,    29,
      19,    34,    28,    19,     0,    19,     0,     0,     0,     0,
       0,     0,    30,    33,     0,     0,    35,    19,     0,     0,
       0,    31
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,     2,     8,    13,    14,    19,    15,    29,    25,    41,
      42,    43,   153,   165,    44,    74,    45,   155,   108,    46,
      47,    79,    80,    72,    73
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -101
static const yytype_int16 yypact[] =
{
       3,    -3,    10,     7,  -101,    53,     8,  -101,    67,    14,
      20,    83,   138,  -101,  -101,  -101,  -101,    48,  -101,   -25,
     120,  -101,    -1,   139,    70,     2,  -101,  -101,    92,   -16,
    -101,   135,   136,   126,   122,   153,   144,   123,   124,   -23,
     170,  -101,  -101,  -101,  -101,  -101,  -101,  -101,   133,    79,
    -101,   148,   149,  -101,     5,  -101,   158,   154,    86,   -24,
     -24,   140,   151,   141,   142,   143,   145,   132,   146,  -101,
    -101,     5,   112,   147,   150,   -12,   152,  -101,  -101,    74,
    -101,   -24,   100,    89,  -101,   155,  -101,  -101,  -101,  -101,
       5,   -24,    82,   137,   -24,   -24,   -24,   -24,   -24,   -24,
     -24,   -24,   -24,   -24,   174,     5,  -101,  -101,   168,   156,
     159,    86,    44,  -101,   160,   162,   157,    95,  -101,     5,
       5,    49,    49,    49,    49,    49,    49,   121,   121,  -101,
    -101,   163,   161,   -12,  -101,  -101,  -101,   -24,  -101,  -101,
    -101,   164,   165,   167,   171,   172,   116,  -101,  -101,  -101,
    -101,  -101,  -101,  -101,    46,  -101,    51,   175,    80,   176,
     166,   173,  -101,  -101,   177,   178,  -101,  -101,    85,   181,
     179,  -101
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -101,  -101,  -101,  -101,  -101,  -101,  -101,   182,  -100,  -101,
    -101,  -101,  -101,  -101,  -101,  -101,  -101,  -101,    58,  -101,
    -101,  -101,    94,   -59,   -60
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -1
static const yytype_uint8 yytable[] =
{
      82,    83,    68,    33,    69,    70,     1,    59,    26,    27,
       4,    93,    92,    34,   106,    49,   107,    35,    22,    23,
      36,    37,   112,     3,    60,    81,    50,    38,    39,    67,
     116,    68,   117,    69,    70,   121,   122,   123,   124,   125,
     126,   127,   128,   129,   130,   132,    28,    33,    40,     5,
     154,     7,    33,   156,    71,   158,    16,    34,     6,   141,
     142,    35,    34,    17,    36,    37,    35,   168,     9,    36,
      37,    38,    39,    10,    11,    12,    38,    39,   146,    31,
      32,    33,   100,   101,   102,   103,    33,   100,   101,   102,
     103,    34,   157,    21,   118,    35,    34,   159,    36,    37,
      35,    26,    27,    36,    37,    38,    39,    63,    64,    18,
      38,    39,    77,    78,    94,    95,    96,    97,    98,    99,
     100,   101,   102,   103,   110,   111,   161,   100,   101,   102,
     103,   169,   118,   100,   101,   102,   103,   114,   100,   101,
     102,   103,   113,   140,    94,    95,    96,    97,    98,    99,
     100,   101,   102,   103,   100,   101,   102,   103,   152,   119,
     120,   102,   103,    24,    20,    30,    51,    52,    53,    55,
      56,    54,    57,    58,    61,    62,    65,    75,    66,    85,
      76,    90,    84,    86,    87,    88,   131,    89,   133,   162,
     137,   145,   160,    91,   164,   170,     0,   104,   134,   105,
       0,   135,   109,   115,   138,   136,   143,   139,   163,     0,
      48,   144,   149,     0,   147,   148,   150,   151,     0,   166,
       0,   171,     0,   167
};

static const yytype_int16 yycheck[] =
{
      59,    60,    26,     1,    28,    29,     3,    30,     9,    10,
       0,    71,    71,    11,    26,    31,    28,    15,    43,    44,
      18,    19,    81,    26,    47,    49,    42,    25,    26,    24,
      90,    26,    91,    28,    29,    94,    95,    96,    97,    98,
      99,   100,   101,   102,   103,   105,    47,     1,    46,    42,
     150,    43,     1,   153,    49,   155,    42,    11,     5,   119,
     120,    15,    11,    43,    18,    19,    15,   167,     1,    18,
      19,    25,    26,     6,     7,     8,    25,    26,   137,     9,
      10,     1,    38,    39,    40,    41,     1,    38,    39,    40,
      41,    11,    46,    45,    50,    15,    11,    46,    18,    19,
      15,     9,    10,    18,    19,    25,    26,    28,    29,    26,
      25,    26,    26,    27,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    50,    51,    46,    38,    39,    40,
      41,    46,    50,    38,    39,    40,    41,    48,    38,    39,
      40,    41,    42,    48,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    38,    39,    40,    41,    42,    22,
      23,    40,    41,    43,    26,    26,    31,    31,    42,    16,
      26,    49,    49,    49,     4,    42,    28,    19,    29,    28,
      26,    49,    42,    42,    42,    42,    12,    42,    20,    13,
      30,   133,    17,    47,    21,    14,    -1,    50,    42,    49,
      -1,    42,    50,    48,    42,   111,    43,    50,    42,    -1,
      28,    50,    45,    -1,    50,    50,    45,    45,    -1,    42,
      -1,    42,    -1,    45
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,     3,    53,    26,     0,    42,     5,    43,    54,     1,
       6,     7,     8,    55,    56,    58,    42,    43,    26,    57,
      26,    45,    43,    44,    43,    60,     9,    10,    47,    59,
      26,     9,    10,     1,    11,    15,    18,    19,    25,    26,
      46,    61,    62,    63,    66,    68,    71,    72,    59,    31,
      42,    31,    31,    42,    49,    16,    26,    49,    49,    30,
      47,     4,    42,    28,    29,    28,    29,    24,    26,    28,
      29,    49,    75,    76,    67,    19,    26,    26,    27,    73,
      74,    49,    75,    75,    42,    28,    42,    42,    42,    42,
      49,    47,    75,    76,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    50,    49,    26,    28,    70,    50,
      50,    51,    75,    42,    48,    48,    76,    75,    50,    22,
      23,    75,    75,    75,    75,    75,    75,    75,    75,    75,
      75,    12,    76,    20,    42,    42,    74,    30,    42,    50,
      48,    76,    76,    43,    50,    70,    75,    50,    50,    45,
      45,    45,    42,    64,    60,    69,    60,    46,    60,    46,
      17,    46,    13,    42,    21,    65,    42,    45,    60,    46,
      14,    42
};

#define yyerrok		(yyerrstatus = 0)
#define yyclearin	(yychar = YYEMPTY)
#define YYEMPTY		(-2)
#define YYEOF		0

#define YYACCEPT	goto yyacceptlab
#define YYABORT		goto yyabortlab
#define YYERROR		goto yyerrorlab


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
      yytoken = YYTRANSLATE (yychar);				\
      YYPOPSTACK (1);						\
      goto yybackup;						\
    }								\
  else								\
    {								\
      yyerror (YY_("syntax error: cannot back up")); \
      YYERROR;							\
    }								\
while (YYID (0))


#define YYTERROR	1
#define YYERRCODE	256


/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#define YYRHSLOC(Rhs, K) ((Rhs)[K])
#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)				\
    do									\
      if (YYID (N))                                                    \
	{								\
	  (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;	\
	  (Current).first_column = YYRHSLOC (Rhs, 1).first_column;	\
	  (Current).last_line    = YYRHSLOC (Rhs, N).last_line;		\
	  (Current).last_column  = YYRHSLOC (Rhs, N).last_column;	\
	}								\
      else								\
	{								\
	  (Current).first_line   = (Current).last_line   =		\
	    YYRHSLOC (Rhs, 0).last_line;				\
	  (Current).first_column = (Current).last_column =		\
	    YYRHSLOC (Rhs, 0).last_column;				\
	}								\
    while (YYID (0))
#endif


/* YY_LOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

#ifndef YY_LOCATION_PRINT
# if YYLTYPE_IS_TRIVIAL
#  define YY_LOCATION_PRINT(File, Loc)			\
     fprintf (File, "%d.%d-%d.%d",			\
	      (Loc).first_line, (Loc).first_column,	\
	      (Loc).last_line,  (Loc).last_column)
# else
#  define YY_LOCATION_PRINT(File, Loc) ((void) 0)
# endif
#endif


/* YYLEX -- calling `yylex' with the right arguments.  */

#ifdef YYLEX_PARAM
# define YYLEX yylex (YYLEX_PARAM)
#else
# define YYLEX yylex ()
#endif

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
} while (YYID (0))

# define YY_SYMBOL_PRINT(Title, Type, Value, Location)			  \
do {									  \
  if (yydebug)								  \
    {									  \
      YYFPRINTF (stderr, "%s ", Title);					  \
      yy_symbol_print (stderr,						  \
		  Type, Value, Location); \
      YYFPRINTF (stderr, "\n");						  \
    }									  \
} while (YYID (0))


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_value_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
#else
static void
yy_symbol_value_print (yyoutput, yytype, yyvaluep, yylocationp)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
    YYLTYPE const * const yylocationp;
#endif
{
  if (!yyvaluep)
    return;
  YYUSE (yylocationp);
# ifdef YYPRINT
  if (yytype < YYNTOKENS)
    YYPRINT (yyoutput, yytoknum[yytype], *yyvaluep);
# else
  YYUSE (yyoutput);
# endif
  switch (yytype)
    {
      default:
	break;
    }
}


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
#else
static void
yy_symbol_print (yyoutput, yytype, yyvaluep, yylocationp)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
    YYLTYPE const * const yylocationp;
#endif
{
  if (yytype < YYNTOKENS)
    YYFPRINTF (yyoutput, "token %s (", yytname[yytype]);
  else
    YYFPRINTF (yyoutput, "nterm %s (", yytname[yytype]);

  YY_LOCATION_PRINT (yyoutput, *yylocationp);
  YYFPRINTF (yyoutput, ": ");
  yy_symbol_value_print (yyoutput, yytype, yyvaluep, yylocationp);
  YYFPRINTF (yyoutput, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_stack_print (yytype_int16 *yybottom, yytype_int16 *yytop)
#else
static void
yy_stack_print (yybottom, yytop)
    yytype_int16 *yybottom;
    yytype_int16 *yytop;
#endif
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)				\
do {								\
  if (yydebug)							\
    yy_stack_print ((Bottom), (Top));				\
} while (YYID (0))


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_reduce_print (YYSTYPE *yyvsp, YYLTYPE *yylsp, int yyrule)
#else
static void
yy_reduce_print (yyvsp, yylsp, yyrule)
    YYSTYPE *yyvsp;
    YYLTYPE *yylsp;
    int yyrule;
#endif
{
  int yynrhs = yyr2[yyrule];
  int yyi;
  unsigned long int yylno = yyrline[yyrule];
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %lu):\n",
	     yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr, yyrhs[yyprhs[yyrule] + yyi],
		       &(yyvsp[(yyi + 1) - (yynrhs)])
		       , &(yylsp[(yyi + 1) - (yynrhs)])		       );
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)		\
do {					\
  if (yydebug)				\
    yy_reduce_print (yyvsp, yylsp, Rule); \
} while (YYID (0))

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args)
# define YY_SYMBOL_PRINT(Title, Type, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef	YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif



#if YYERROR_VERBOSE

# ifndef yystrlen
#  if defined __GLIBC__ && defined _STRING_H
#   define yystrlen strlen
#  else
/* Return the length of YYSTR.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static YYSIZE_T
yystrlen (const char *yystr)
#else
static YYSIZE_T
yystrlen (yystr)
    const char *yystr;
#endif
{
  YYSIZE_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
#  endif
# endif

# ifndef yystpcpy
#  if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#   define yystpcpy stpcpy
#  else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static char *
yystpcpy (char *yydest, const char *yysrc)
#else
static char *
yystpcpy (yydest, yysrc)
    char *yydest;
    const char *yysrc;
#endif
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
#  endif
# endif

# ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYSIZE_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYSIZE_T yyn = 0;
      char const *yyp = yystr;

      for (;;)
	switch (*++yyp)
	  {
	  case '\'':
	  case ',':
	    goto do_not_strip_quotes;

	  case '\\':
	    if (*++yyp != '\\')
	      goto do_not_strip_quotes;
	    /* Fall through.  */
	  default:
	    if (yyres)
	      yyres[yyn] = *yyp;
	    yyn++;
	    break;

	  case '"':
	    if (yyres)
	      yyres[yyn] = '\0';
	    return yyn;
	  }
    do_not_strip_quotes: ;
    }

  if (! yyres)
    return yystrlen (yystr);

  return yystpcpy (yyres, yystr) - yyres;
}
# endif

/* Copy into YYRESULT an error message about the unexpected token
   YYCHAR while in state YYSTATE.  Return the number of bytes copied,
   including the terminating null byte.  If YYRESULT is null, do not
   copy anything; just return the number of bytes that would be
   copied.  As a special case, return 0 if an ordinary "syntax error"
   message will do.  Return YYSIZE_MAXIMUM if overflow occurs during
   size calculation.  */
static YYSIZE_T
yysyntax_error (char *yyresult, int yystate, int yychar)
{
  int yyn = yypact[yystate];

  if (! (YYPACT_NINF < yyn && yyn <= YYLAST))
    return 0;
  else
    {
      int yytype = YYTRANSLATE (yychar);
      YYSIZE_T yysize0 = yytnamerr (0, yytname[yytype]);
      YYSIZE_T yysize = yysize0;
      YYSIZE_T yysize1;
      int yysize_overflow = 0;
      enum { YYERROR_VERBOSE_ARGS_MAXIMUM = 5 };
      char const *yyarg[YYERROR_VERBOSE_ARGS_MAXIMUM];
      int yyx;

# if 0
      /* This is so xgettext sees the translatable formats that are
	 constructed on the fly.  */
      YY_("syntax error, unexpected %s");
      YY_("syntax error, unexpected %s, expecting %s");
      YY_("syntax error, unexpected %s, expecting %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s");
# endif
      char *yyfmt;
      char const *yyf;
      static char const yyunexpected[] = "syntax error, unexpected %s";
      static char const yyexpecting[] = ", expecting %s";
      static char const yyor[] = " or %s";
      char yyformat[sizeof yyunexpected
		    + sizeof yyexpecting - 1
		    + ((YYERROR_VERBOSE_ARGS_MAXIMUM - 2)
		       * (sizeof yyor - 1))];
      char const *yyprefix = yyexpecting;

      /* Start YYX at -YYN if negative to avoid negative indexes in
	 YYCHECK.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;

      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yycount = 1;

      yyarg[0] = yytname[yytype];
      yyfmt = yystpcpy (yyformat, yyunexpected);

      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
	if (yycheck[yyx + yyn] == yyx && yyx != YYTERROR)
	  {
	    if (yycount == YYERROR_VERBOSE_ARGS_MAXIMUM)
	      {
		yycount = 1;
		yysize = yysize0;
		yyformat[sizeof yyunexpected - 1] = '\0';
		break;
	      }
	    yyarg[yycount++] = yytname[yyx];
	    yysize1 = yysize + yytnamerr (0, yytname[yyx]);
	    yysize_overflow |= (yysize1 < yysize);
	    yysize = yysize1;
	    yyfmt = yystpcpy (yyfmt, yyprefix);
	    yyprefix = yyor;
	  }

      yyf = YY_(yyformat);
      yysize1 = yysize + yystrlen (yyf);
      yysize_overflow |= (yysize1 < yysize);
      yysize = yysize1;

      if (yysize_overflow)
	return YYSIZE_MAXIMUM;

      if (yyresult)
	{
	  /* Avoid sprintf, as that infringes on the user's name space.
	     Don't have undefined behavior even if the translation
	     produced a string with the wrong number of "%s"s.  */
	  char *yyp = yyresult;
	  int yyi = 0;
	  while ((*yyp = *yyf) != '\0')
	    {
	      if (*yyp == '%' && yyf[1] == 's' && yyi < yycount)
		{
		  yyp += yytnamerr (yyp, yyarg[yyi++]);
		  yyf += 2;
		}
	      else
		{
		  yyp++;
		  yyf++;
		}
	    }
	}
      return yysize;
    }
}
#endif /* YYERROR_VERBOSE */


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yydestruct (const char *yymsg, int yytype, YYSTYPE *yyvaluep, YYLTYPE *yylocationp)
#else
static void
yydestruct (yymsg, yytype, yyvaluep, yylocationp)
    const char *yymsg;
    int yytype;
    YYSTYPE *yyvaluep;
    YYLTYPE *yylocationp;
#endif
{
  YYUSE (yyvaluep);
  YYUSE (yylocationp);

  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yytype, yyvaluep, yylocationp);

  switch (yytype)
    {

      default:
	break;
    }
}

/* Prevent warnings from -Wmissing-prototypes.  */
#ifdef YYPARSE_PARAM
#if defined __STDC__ || defined __cplusplus
int yyparse (void *YYPARSE_PARAM);
#else
int yyparse ();
#endif
#else /* ! YYPARSE_PARAM */
#if defined __STDC__ || defined __cplusplus
int yyparse (void);
#else
int yyparse ();
#endif
#endif /* ! YYPARSE_PARAM */


/* The lookahead symbol.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;

/* Location data for the lookahead symbol.  */
YYLTYPE yylloc;

/* Number of syntax errors so far.  */
int yynerrs;



/*-------------------------.
| yyparse or yypush_parse.  |
`-------------------------*/

#ifdef YYPARSE_PARAM
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void *YYPARSE_PARAM)
#else
int
yyparse (YYPARSE_PARAM)
    void *YYPARSE_PARAM;
#endif
#else /* ! YYPARSE_PARAM */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void)
#else
int
yyparse ()

#endif
#endif
{


    int yystate;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus;

    /* The stacks and their tools:
       `yyss': related to states.
       `yyvs': related to semantic values.
       `yyls': related to locations.

       Refer to the stacks thru separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* The state stack.  */
    yytype_int16 yyssa[YYINITDEPTH];
    yytype_int16 *yyss;
    yytype_int16 *yyssp;

    /* The semantic value stack.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs;
    YYSTYPE *yyvsp;

    /* The location stack.  */
    YYLTYPE yylsa[YYINITDEPTH];
    YYLTYPE *yyls;
    YYLTYPE *yylsp;

    /* The locations where the error started and ended.  */
    YYLTYPE yyerror_range[2];

    YYSIZE_T yystacksize;

  int yyn;
  int yyresult;
  /* Lookahead token as an internal (translated) token number.  */
  int yytoken;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;
  YYLTYPE yyloc;

#if YYERROR_VERBOSE
  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYSIZE_T yymsg_alloc = sizeof yymsgbuf;
#endif

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N), yylsp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  yytoken = 0;
  yyss = yyssa;
  yyvs = yyvsa;
  yyls = yylsa;
  yystacksize = YYINITDEPTH;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yystate = 0;
  yyerrstatus = 0;
  yynerrs = 0;
  yychar = YYEMPTY; /* Cause a token to be read.  */

  /* Initialize stack pointers.
     Waste one element of value and location stack
     so that they stay on the same level as the state stack.
     The wasted elements are never initialized.  */
  yyssp = yyss;
  yyvsp = yyvs;
  yylsp = yyls;

#if YYLTYPE_IS_TRIVIAL
  /* Initialize the default location before parsing starts.  */
  yylloc.first_line   = yylloc.last_line   = 1;
  yylloc.first_column = yylloc.last_column = 1;
#endif

  goto yysetstate;

/*------------------------------------------------------------.
| yynewstate -- Push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
 yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;

 yysetstate:
  *yyssp = yystate;

  if (yyss + yystacksize - 1 <= yyssp)
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYSIZE_T yysize = yyssp - yyss + 1;

#ifdef yyoverflow
      {
	/* Give user a chance to reallocate the stack.  Use copies of
	   these so that the &'s don't force the real ones into
	   memory.  */
	YYSTYPE *yyvs1 = yyvs;
	yytype_int16 *yyss1 = yyss;
	YYLTYPE *yyls1 = yyls;

	/* Each stack pointer address is followed by the size of the
	   data in use in that stack, in bytes.  This used to be a
	   conditional around just the two extra args, but that might
	   be undefined if yyoverflow is a macro.  */
	yyoverflow (YY_("memory exhausted"),
		    &yyss1, yysize * sizeof (*yyssp),
		    &yyvs1, yysize * sizeof (*yyvsp),
		    &yyls1, yysize * sizeof (*yylsp),
		    &yystacksize);

	yyls = yyls1;
	yyss = yyss1;
	yyvs = yyvs1;
      }
#else /* no yyoverflow */
# ifndef YYSTACK_RELOCATE
      goto yyexhaustedlab;
# else
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
	goto yyexhaustedlab;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
	yystacksize = YYMAXDEPTH;

      {
	yytype_int16 *yyss1 = yyss;
	union yyalloc *yyptr =
	  (union yyalloc *) YYSTACK_ALLOC (YYSTACK_BYTES (yystacksize));
	if (! yyptr)
	  goto yyexhaustedlab;
	YYSTACK_RELOCATE (yyss_alloc, yyss);
	YYSTACK_RELOCATE (yyvs_alloc, yyvs);
	YYSTACK_RELOCATE (yyls_alloc, yyls);
#  undef YYSTACK_RELOCATE
	if (yyss1 != yyssa)
	  YYSTACK_FREE (yyss1);
      }
# endif
#endif /* no yyoverflow */

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;
      yylsp = yyls + yysize - 1;

      YYDPRINTF ((stderr, "Stack size increased to %lu\n",
		  (unsigned long int) yystacksize));

      if (yyss + yystacksize - 1 <= yyssp)
	YYABORT;
    }

  YYDPRINTF ((stderr, "Entering state %d\n", yystate));

  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;

/*-----------.
| yybackup.  |
`-----------*/
yybackup:

  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yyn == YYPACT_NINF)
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either YYEMPTY or YYEOF or a valid lookahead symbol.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token: "));
      yychar = YYLEX;
    }

  if (yychar <= YYEOF)
    {
      yychar = yytoken = YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yyn == 0 || yyn == YYTABLE_NINF)
	goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);

  /* Discard the shifted token.  */
  yychar = YYEMPTY;

  yystate = yyn;
  *++yyvsp = yylval;
  *++yylsp = yylloc;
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

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];

  /* Default location.  */
  YYLLOC_DEFAULT (yyloc, (yylsp - yylen), yylen);
  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
        case 2:

/* Line 1455 of yacc.c  */
#line 97 "syntaxic.y"
    {
            /* Émet HALT */
            qt_emit(&quadtable, QOP_HALT, "-", "-", "-");

            /* Affiche table des symboles */
            st_print(&symtable);

            /* Affiche code intermédiaire brut */
            qt_print(&quadtable);

            /* Optimisation */
            opt_run(&quadtable);
            qt_print(&quadtable);

            /* Génération 8086 */
            FILE *asm_fp = fopen("output.asm", "w");
            if (asm_fp) {
                cg_generate(&quadtable, &symtable, asm_fp);
                fclose(asm_fp);
                printf("[CodeGen] Fichier output.asm créé.\n");
            } else {
                perror("output.asm");
            }

            free((yyvsp[(2) - (13)].str_val));
        ;}
    break;

  case 7:

/* Line 1455 of yacc.c  */
#line 141 "syntaxic.y"
    { /* type mis à jour dans liste_vars par current_type */ ;}
    break;

  case 8:

/* Line 1455 of yacc.c  */
#line 144 "syntaxic.y"
    {
            /* Mise à jour de la valeur initiale : simplifiée —
               on parcourt la table pour fixer is_initialized.
               Dans une vraie implémentation, liste_vars retournerait
               la liste des noms. */
        ;}
    break;

  case 9:

/* Line 1455 of yacc.c  */
#line 152 "syntaxic.y"
    { ;}
    break;

  case 10:

/* Line 1455 of yacc.c  */
#line 155 "syntaxic.y"
    { ;}
    break;

  case 11:

/* Line 1455 of yacc.c  */
#line 160 "syntaxic.y"
    {
            if (st_lookup(&symtable, (yyvsp[(1) - (1)].str_val)) != NULL) {
                report_error("Erreur_Semantique : double declaration",
                             (yylsp[(1) - (1)]).first_line, (yylsp[(1) - (1)]).first_column, (yyvsp[(1) - (1)].str_val));
            } else {
                Value empty_val; empty_val.int_val = 0;
                st_insert(&symtable, (yyvsp[(1) - (1)].str_val), NAT_VAR, TYPE_UNKNOWN,
                          0, empty_val, 0, (yylsp[(1) - (1)]).first_line, (yylsp[(1) - (1)]).first_column);
            }
            free((yyvsp[(1) - (1)].str_val));
        ;}
    break;

  case 12:

/* Line 1455 of yacc.c  */
#line 172 "syntaxic.y"
    {
            if (st_lookup(&symtable, (yyvsp[(3) - (3)].str_val)) != NULL) {
                report_error("Erreur_Semantique : double declaration",
                             (yylsp[(3) - (3)]).first_line, (yylsp[(3) - (3)]).first_column, (yyvsp[(3) - (3)].str_val));
            } else {
                Value empty_val; empty_val.int_val = 0;
                st_insert(&symtable, (yyvsp[(3) - (3)].str_val), NAT_VAR, TYPE_UNKNOWN,
                          0, empty_val, 0, (yylsp[(3) - (3)]).first_line, (yylsp[(3) - (3)]).first_column);
            }
            free((yyvsp[(3) - (3)].str_val));
        ;}
    break;

  case 13:

/* Line 1455 of yacc.c  */
#line 187 "syntaxic.y"
    {
            if (st_lookup(&symtable, (yyvsp[(2) - (7)].str_val)) != NULL) {
                report_error("Erreur_Semantique : double declaration",
                             (yylsp[(2) - (7)]).first_line, (yylsp[(2) - (7)]).first_column, (yyvsp[(2) - (7)].str_val));
            } else {
                Value v; v.int_val = (yyvsp[(6) - (7)].int_val);
                st_insert(&symtable, (yyvsp[(2) - (7)].str_val), NAT_CONST, TYPE_INTEGER,
                          1, v, 0, (yylsp[(2) - (7)]).first_line, (yylsp[(2) - (7)]).first_column);
                /* Quadruplet d'initialisation */
                char buf[MAX_ARG_LEN];
                snprintf(buf, MAX_ARG_LEN, "%d", (yyvsp[(6) - (7)].int_val));
                qt_emit(&quadtable, QOP_ASSIGN, buf, "-", (yyvsp[(2) - (7)].str_val));
            }
            free((yyvsp[(2) - (7)].str_val));
        ;}
    break;

  case 14:

/* Line 1455 of yacc.c  */
#line 203 "syntaxic.y"
    {
            if (st_lookup(&symtable, (yyvsp[(2) - (7)].str_val)) != NULL) {
                report_error("Erreur_Semantique : double declaration",
                             (yylsp[(2) - (7)]).first_line, (yylsp[(2) - (7)]).first_column, (yyvsp[(2) - (7)].str_val));
            } else {
                Value v; v.float_val = (yyvsp[(6) - (7)].float_val);
                st_insert(&symtable, (yyvsp[(2) - (7)].str_val), NAT_CONST, TYPE_FLOAT,
                          1, v, 0, (yylsp[(2) - (7)]).first_line, (yylsp[(2) - (7)]).first_column);
                char buf[MAX_ARG_LEN];
                snprintf(buf, MAX_ARG_LEN, "%.6g", (double)(yyvsp[(6) - (7)].float_val));
                qt_emit(&quadtable, QOP_ASSIGN, buf, "-", (yyvsp[(2) - (7)].str_val));
            }
            free((yyvsp[(2) - (7)].str_val));
        ;}
    break;

  case 15:

/* Line 1455 of yacc.c  */
#line 218 "syntaxic.y"
    { yyerror("Erreur_Syntaxique : declaration de constante malformee"); ;}
    break;

  case 16:

/* Line 1455 of yacc.c  */
#line 222 "syntaxic.y"
    { current_type = TYPE_INTEGER; ;}
    break;

  case 17:

/* Line 1455 of yacc.c  */
#line 223 "syntaxic.y"
    { current_type = TYPE_FLOAT;   ;}
    break;

  case 26:

/* Line 1455 of yacc.c  */
#line 243 "syntaxic.y"
    { yyerror("Erreur_Syntaxique : instruction invalide"); ;}
    break;

  case 27:

/* Line 1455 of yacc.c  */
#line 249 "syntaxic.y"
    {
            Symbol *sym = st_lookup(&symtable, (yyvsp[(1) - (4)].str_val));
            if (sym == NULL)
                report_error("Erreur_Semantique : identificateur non declare",
                             (yylsp[(1) - (4)]).first_line, (yylsp[(1) - (4)]).first_column, (yyvsp[(1) - (4)].str_val));
            else if (sym->nature == NAT_CONST)
                report_error("Erreur_Semantique : tentative de modification d une constante",
                             (yylsp[(1) - (4)]).first_line, (yylsp[(1) - (4)]).first_column, (yyvsp[(1) - (4)].str_val));
            else
                qt_emit(&quadtable, QOP_ASSIGN, (yyvsp[(3) - (4)].str_val), "-", (yyvsp[(1) - (4)].str_val));
            free((yyvsp[(1) - (4)].str_val));
            free((yyvsp[(3) - (4)].str_val));
        ;}
    break;

  case 28:

/* Line 1455 of yacc.c  */
#line 263 "syntaxic.y"
    {
            Symbol *sym = st_lookup(&symtable, (yyvsp[(1) - (7)].str_val));
            if (sym == NULL)
                report_error("Erreur_Semantique : identificateur non declare",
                             (yylsp[(1) - (7)]).first_line, (yylsp[(1) - (7)]).first_column, (yyvsp[(1) - (7)].str_val));
            else if (sym->nature != NAT_ARRAY)
                report_error("Erreur_Semantique : indexation d une variable non-tableau",
                             (yylsp[(1) - (7)]).first_line, (yylsp[(1) - (7)]).first_column, (yyvsp[(1) - (7)].str_val));
            else
                qt_emit(&quadtable, QOP_ARR_WRITE, (yyvsp[(3) - (7)].str_val), (yyvsp[(6) - (7)].str_val), (yyvsp[(1) - (7)].str_val));
            free((yyvsp[(1) - (7)].str_val)); free((yyvsp[(3) - (7)].str_val)); free((yyvsp[(6) - (7)].str_val));
        ;}
    break;

  case 29:

/* Line 1455 of yacc.c  */
#line 281 "syntaxic.y"
    {
              /* Génère JF vers label_else (backpatching) */
              char *lbl = new_label();
              int jf_idx = qt_emit(&quadtable, QOP_JF, (yyvsp[(3) - (7)].str_val), "-", lbl);
              /* On stocke l'index dans la pile via une variable globale simplifiée */
              /* NOTE: pour un compilateur complet, utiliser une pile de labels     */
              /* Ici on utilise une variable statique (fonctionne pour 1 niveau)    */
              /* Pour les imbriquées : étendre avec une pile explicite              */
              free((yyvsp[(3) - (7)].str_val));
          ;}
    break;

  case 30:

/* Line 1455 of yacc.c  */
#line 294 "syntaxic.y"
    {
              /* JMP vers label_end, puis label_else: */
          ;}
    break;

  case 32:

/* Line 1455 of yacc.c  */
#line 304 "syntaxic.y"
    {
              /* Label de début de boucle */
              char *lbl_start = strdup(new_label());
              qt_emit(&quadtable, QOP_LABEL, lbl_start, "-", "-");
              /* Stocké pour backpatch — simplification M1 */
              free(lbl_start);
          ;}
    break;

  case 33:

/* Line 1455 of yacc.c  */
#line 314 "syntaxic.y"
    {
            free((yyvsp[(5) - (11)].str_val));
        ;}
    break;

  case 34:

/* Line 1455 of yacc.c  */
#line 323 "syntaxic.y"
    {
              /* Initialisation : idf := val_init */
              Symbol *sym = st_lookup(&symtable, (yyvsp[(2) - (7)].str_val));
              if (sym == NULL)
                  report_error("Erreur_Semantique : identificateur non declare",
                               (yylsp[(2) - (7)]).first_line, (yylsp[(2) - (7)]).first_column, (yyvsp[(2) - (7)].str_val));
              qt_emit(&quadtable, QOP_ASSIGN, (yyvsp[(4) - (7)].str_val), "-", (yyvsp[(2) - (7)].str_val));
              /* Label début boucle */
              char *lbl = strdup(new_label());
              qt_emit(&quadtable, QOP_LABEL, lbl, "-", "-");
              free(lbl);
              free((yyvsp[(4) - (7)].str_val));
          ;}
    break;

  case 35:

/* Line 1455 of yacc.c  */
#line 339 "syntaxic.y"
    {
            /* Incrémente idf et compare à val_limit */
            char *tmp = strdup(new_temp());
            char one[] = "1";
            qt_emit(&quadtable, QOP_ADD, (yyvsp[(2) - (12)].str_val), one, tmp);
            qt_emit(&quadtable, QOP_ASSIGN, tmp, "-", (yyvsp[(2) - (12)].str_val));
            /* Comparaison et saut conditionnel (backpatching simplifié) */
            char *cmp = strdup(new_temp());
            qt_emit(&quadtable, QOP_LE, (yyvsp[(2) - (12)].str_val), (yyvsp[(6) - (12)].str_val), cmp);
            /* JT vers label_debut (label non disponible ici sans pile — à améliorer) */
            free(tmp); free(cmp); free((yyvsp[(2) - (12)].str_val)); free((yyvsp[(6) - (12)].str_val));
        ;}
    break;

  case 36:

/* Line 1455 of yacc.c  */
#line 355 "syntaxic.y"
    {
            char *buf = (char *)malloc(MAX_ARG_LEN);
            snprintf(buf, MAX_ARG_LEN, "%d", (yyvsp[(1) - (1)].int_val));
            (yyval.str_val) = buf;
        ;}
    break;

  case 37:

/* Line 1455 of yacc.c  */
#line 361 "syntaxic.y"
    {
            Symbol *sym = st_lookup(&symtable, (yyvsp[(1) - (1)].str_val));
            if (sym == NULL)
                report_error("Erreur_Semantique : identificateur non declare",
                             (yylsp[(1) - (1)]).first_line, (yylsp[(1) - (1)]).first_column, (yyvsp[(1) - (1)].str_val));
            (yyval.str_val) = (yyvsp[(1) - (1)].str_val); /* $1 est déjà un strdup du lexer */
        ;}
    break;

  case 38:

/* Line 1455 of yacc.c  */
#line 373 "syntaxic.y"
    {
            Symbol *sym = st_lookup(&symtable, (yyvsp[(3) - (5)].str_val));
            if (sym == NULL)
                report_error("Erreur_Semantique : identificateur non declare",
                             (yylsp[(3) - (5)]).first_line, (yylsp[(3) - (5)]).first_column, (yyvsp[(3) - (5)].str_val));
            else
                qt_emit(&quadtable, QOP_IN, "-", "-", (yyvsp[(3) - (5)].str_val));
            free((yyvsp[(3) - (5)].str_val));
        ;}
    break;

  case 42:

/* Line 1455 of yacc.c  */
#line 396 "syntaxic.y"
    {
            qt_emit(&quadtable, QOP_OUT_STR, (yyvsp[(1) - (1)].str_val), "-", "-");
            free((yyvsp[(1) - (1)].str_val));
        ;}
    break;

  case 43:

/* Line 1455 of yacc.c  */
#line 401 "syntaxic.y"
    {
            Symbol *sym = st_lookup(&symtable, (yyvsp[(1) - (1)].str_val));
            if (sym == NULL)
                report_error("Erreur_Semantique : identificateur non declare",
                             (yylsp[(1) - (1)]).first_line, (yylsp[(1) - (1)]).first_column, (yyvsp[(1) - (1)].str_val));
            else
                qt_emit(&quadtable, QOP_OUT_VAR, (yyvsp[(1) - (1)].str_val), "-", "-");
            free((yyvsp[(1) - (1)].str_val));
        ;}
    break;

  case 44:

/* Line 1455 of yacc.c  */
#line 418 "syntaxic.y"
    {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_ADD, (yyvsp[(1) - (3)].str_val), (yyvsp[(3) - (3)].str_val), t);
            free((yyvsp[(1) - (3)].str_val)); free((yyvsp[(3) - (3)].str_val));
            (yyval.str_val) = t;
        ;}
    break;

  case 45:

/* Line 1455 of yacc.c  */
#line 425 "syntaxic.y"
    {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_SUB, (yyvsp[(1) - (3)].str_val), (yyvsp[(3) - (3)].str_val), t);
            free((yyvsp[(1) - (3)].str_val)); free((yyvsp[(3) - (3)].str_val));
            (yyval.str_val) = t;
        ;}
    break;

  case 46:

/* Line 1455 of yacc.c  */
#line 432 "syntaxic.y"
    {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_MUL, (yyvsp[(1) - (3)].str_val), (yyvsp[(3) - (3)].str_val), t);
            free((yyvsp[(1) - (3)].str_val)); free((yyvsp[(3) - (3)].str_val));
            (yyval.str_val) = t;
        ;}
    break;

  case 47:

/* Line 1455 of yacc.c  */
#line 439 "syntaxic.y"
    {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_DIV, (yyvsp[(1) - (3)].str_val), (yyvsp[(3) - (3)].str_val), t);
            free((yyvsp[(1) - (3)].str_val)); free((yyvsp[(3) - (3)].str_val));
            (yyval.str_val) = t;
        ;}
    break;

  case 48:

/* Line 1455 of yacc.c  */
#line 446 "syntaxic.y"
    { (yyval.str_val) = (yyvsp[(2) - (3)].str_val); ;}
    break;

  case 49:

/* Line 1455 of yacc.c  */
#line 448 "syntaxic.y"
    {
            Symbol *sym = st_lookup(&symtable, (yyvsp[(1) - (1)].str_val));
            if (sym == NULL)
                report_error("Erreur_Semantique : identificateur non declare",
                             (yylsp[(1) - (1)]).first_line, (yylsp[(1) - (1)]).first_column, (yyvsp[(1) - (1)].str_val));
            (yyval.str_val) = (yyvsp[(1) - (1)].str_val);
        ;}
    break;

  case 50:

/* Line 1455 of yacc.c  */
#line 456 "syntaxic.y"
    {
            Symbol *sym = st_lookup(&symtable, (yyvsp[(1) - (4)].str_val));
            if (sym == NULL)
                report_error("Erreur_Semantique : identificateur non declare",
                             (yylsp[(1) - (4)]).first_line, (yylsp[(1) - (4)]).first_column, (yyvsp[(1) - (4)].str_val));
            else if (sym->nature != NAT_ARRAY)
                report_error("Erreur_Semantique : indexation d une variable non-tableau",
                             (yylsp[(1) - (4)]).first_line, (yylsp[(1) - (4)]).first_column, (yyvsp[(1) - (4)].str_val));
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_ARR_READ, (yyvsp[(1) - (4)].str_val), (yyvsp[(3) - (4)].str_val), t);
            free((yyvsp[(1) - (4)].str_val)); free((yyvsp[(3) - (4)].str_val));
            (yyval.str_val) = t;
        ;}
    break;

  case 51:

/* Line 1455 of yacc.c  */
#line 470 "syntaxic.y"
    {
            char *buf = (char *)malloc(MAX_ARG_LEN);
            snprintf(buf, MAX_ARG_LEN, "%d", (yyvsp[(1) - (1)].int_val));
            (yyval.str_val) = buf;
        ;}
    break;

  case 52:

/* Line 1455 of yacc.c  */
#line 476 "syntaxic.y"
    {
            char *buf = (char *)malloc(MAX_ARG_LEN);
            snprintf(buf, MAX_ARG_LEN, "%.6g", (double)(yyvsp[(1) - (1)].float_val));
            (yyval.str_val) = buf;
        ;}
    break;

  case 53:

/* Line 1455 of yacc.c  */
#line 489 "syntaxic.y"
    {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_GT, (yyvsp[(1) - (3)].str_val), (yyvsp[(3) - (3)].str_val), t);
            free((yyvsp[(1) - (3)].str_val)); free((yyvsp[(3) - (3)].str_val)); (yyval.str_val) = t;
        ;}
    break;

  case 54:

/* Line 1455 of yacc.c  */
#line 495 "syntaxic.y"
    {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_LT, (yyvsp[(1) - (3)].str_val), (yyvsp[(3) - (3)].str_val), t);
            free((yyvsp[(1) - (3)].str_val)); free((yyvsp[(3) - (3)].str_val)); (yyval.str_val) = t;
        ;}
    break;

  case 55:

/* Line 1455 of yacc.c  */
#line 501 "syntaxic.y"
    {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_GE, (yyvsp[(1) - (3)].str_val), (yyvsp[(3) - (3)].str_val), t);
            free((yyvsp[(1) - (3)].str_val)); free((yyvsp[(3) - (3)].str_val)); (yyval.str_val) = t;
        ;}
    break;

  case 56:

/* Line 1455 of yacc.c  */
#line 507 "syntaxic.y"
    {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_LE, (yyvsp[(1) - (3)].str_val), (yyvsp[(3) - (3)].str_val), t);
            free((yyvsp[(1) - (3)].str_val)); free((yyvsp[(3) - (3)].str_val)); (yyval.str_val) = t;
        ;}
    break;

  case 57:

/* Line 1455 of yacc.c  */
#line 513 "syntaxic.y"
    {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_EQ, (yyvsp[(1) - (3)].str_val), (yyvsp[(3) - (3)].str_val), t);
            free((yyvsp[(1) - (3)].str_val)); free((yyvsp[(3) - (3)].str_val)); (yyval.str_val) = t;
        ;}
    break;

  case 58:

/* Line 1455 of yacc.c  */
#line 519 "syntaxic.y"
    {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_NEQ, (yyvsp[(1) - (3)].str_val), (yyvsp[(3) - (3)].str_val), t);
            free((yyvsp[(1) - (3)].str_val)); free((yyvsp[(3) - (3)].str_val)); (yyval.str_val) = t;
        ;}
    break;

  case 59:

/* Line 1455 of yacc.c  */
#line 525 "syntaxic.y"
    {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_AND, (yyvsp[(2) - (5)].str_val), (yyvsp[(4) - (5)].str_val), t);
            free((yyvsp[(2) - (5)].str_val)); free((yyvsp[(4) - (5)].str_val)); (yyval.str_val) = t;
        ;}
    break;

  case 60:

/* Line 1455 of yacc.c  */
#line 531 "syntaxic.y"
    {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_OR, (yyvsp[(2) - (5)].str_val), (yyvsp[(4) - (5)].str_val), t);
            free((yyvsp[(2) - (5)].str_val)); free((yyvsp[(4) - (5)].str_val)); (yyval.str_val) = t;
        ;}
    break;

  case 61:

/* Line 1455 of yacc.c  */
#line 537 "syntaxic.y"
    {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_NOT, (yyvsp[(3) - (4)].str_val), "-", t);
            free((yyvsp[(3) - (4)].str_val)); (yyval.str_val) = t;
        ;}
    break;



/* Line 1455 of yacc.c  */
#line 2181 "syntaxic.tab.c"
      default: break;
    }
  YY_SYMBOL_PRINT ("-> $$ =", yyr1[yyn], &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);

  *++yyvsp = yyval;
  *++yylsp = yyloc;

  /* Now `shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */

  yyn = yyr1[yyn];

  yystate = yypgoto[yyn - YYNTOKENS] + *yyssp;
  if (0 <= yystate && yystate <= YYLAST && yycheck[yystate] == *yyssp)
    yystate = yytable[yystate];
  else
    yystate = yydefgoto[yyn - YYNTOKENS];

  goto yynewstate;


/*------------------------------------.
| yyerrlab -- here on detecting error |
`------------------------------------*/
yyerrlab:
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
#if ! YYERROR_VERBOSE
      yyerror (YY_("syntax error"));
#else
      {
	YYSIZE_T yysize = yysyntax_error (0, yystate, yychar);
	if (yymsg_alloc < yysize && yymsg_alloc < YYSTACK_ALLOC_MAXIMUM)
	  {
	    YYSIZE_T yyalloc = 2 * yysize;
	    if (! (yysize <= yyalloc && yyalloc <= YYSTACK_ALLOC_MAXIMUM))
	      yyalloc = YYSTACK_ALLOC_MAXIMUM;
	    if (yymsg != yymsgbuf)
	      YYSTACK_FREE (yymsg);
	    yymsg = (char *) YYSTACK_ALLOC (yyalloc);
	    if (yymsg)
	      yymsg_alloc = yyalloc;
	    else
	      {
		yymsg = yymsgbuf;
		yymsg_alloc = sizeof yymsgbuf;
	      }
	  }

	if (0 < yysize && yysize <= yymsg_alloc)
	  {
	    (void) yysyntax_error (yymsg, yystate, yychar);
	    yyerror (yymsg);
	  }
	else
	  {
	    yyerror (YY_("syntax error"));
	    if (yysize != 0)
	      goto yyexhaustedlab;
	  }
      }
#endif
    }

  yyerror_range[0] = yylloc;

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
	 error, discard it.  */

      if (yychar <= YYEOF)
	{
	  /* Return failure if at end of input.  */
	  if (yychar == YYEOF)
	    YYABORT;
	}
      else
	{
	  yydestruct ("Error: discarding",
		      yytoken, &yylval, &yylloc);
	  yychar = YYEMPTY;
	}
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:

  /* Pacify compilers like GCC when the user code never invokes
     YYERROR and the label yyerrorlab therefore never appears in user
     code.  */
  if (/*CONSTCOND*/ 0)
     goto yyerrorlab;

  yyerror_range[0] = yylsp[1-yylen];
  /* Do not reclaim the symbols of the rule which action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;	/* Each real token shifted decrements this.  */

  for (;;)
    {
      yyn = yypact[yystate];
      if (yyn != YYPACT_NINF)
	{
	  yyn += YYTERROR;
	  if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYTERROR)
	    {
	      yyn = yytable[yyn];
	      if (0 < yyn)
		break;
	    }
	}

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
	YYABORT;

      yyerror_range[0] = *yylsp;
      yydestruct ("Error: popping",
		  yystos[yystate], yyvsp, yylsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  *++yyvsp = yylval;

  yyerror_range[1] = yylloc;
  /* Using YYLLOC is tempting, but would change the location of
     the lookahead.  YYLOC is available though.  */
  YYLLOC_DEFAULT (yyloc, (yyerror_range - 1), 2);
  *++yylsp = yyloc;

  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", yystos[yyn], yyvsp, yylsp);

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

#if !defined(yyoverflow) || YYERROR_VERBOSE
/*-------------------------------------------------.
| yyexhaustedlab -- memory exhaustion comes here.  |
`-------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  /* Fall through.  */
#endif

yyreturn:
  if (yychar != YYEMPTY)
     yydestruct ("Cleanup: discarding lookahead",
		 yytoken, &yylval, &yylloc);
  /* Do not reclaim the symbols of the rule which action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
		  yystos[*yyssp], yyvsp, yylsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
#if YYERROR_VERBOSE
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
#endif
  /* Make sure YYID is used.  */
  return YYID (yyresult);
}



/* Line 1675 of yacc.c  */
#line 544 "syntaxic.y"


/* ================================================================== */
void yyerror(const char *msg) {
    fprintf(stderr, "%s, ligne %d, colonne %d, entite : '%s'\n",
            msg, yylineno, yycolumn, yytext ? yytext : "?");
}

int main(int argc, char *argv[]) {
    extern FILE *yyin;

    if (argc > 1) {
        yyin = fopen(argv[1], "r");
        if (!yyin) { perror(argv[1]); return EXIT_FAILURE; }
    } else {
        yyin = stdin;
    }

    st_init(&symtable);
    qt_init(&quadtable);

    int result = yyparse();

    qt_free(&quadtable);
    st_free(&symtable);
    if (yyin != stdin) fclose(yyin);

    if (result == 0)
        printf("Compilation terminee avec succes.\n");
    else
        printf("Compilation terminee avec des erreurs.\n");

    return result;
}

