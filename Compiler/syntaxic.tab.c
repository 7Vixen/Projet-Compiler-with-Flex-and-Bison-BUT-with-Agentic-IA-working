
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

/* --- Liste temporaire des variables en attente de type --- */
#define MAX_PENDING_VARS 64
static char pending_vars[MAX_PENDING_VARS][MAX_NAME_LEN];
static int  pending_count = 0;

static void pending_reset(void) { pending_count = 0; }
static void pending_add(const char *name) {
    if (pending_count < MAX_PENDING_VARS) {
        strncpy(pending_vars[pending_count], name, MAX_NAME_LEN - 1);
        pending_vars[pending_count][MAX_NAME_LEN - 1] = '\0';
        pending_count++;
    }
}

/* ExprInfo est defini dans table_Hashage.h */

/* Helper : new temp as string (static buffer) */
static char _tmp_buf[MAX_ARG_LEN];
static char *new_temp(void) {
    char *t = qt_new_temp(&quadtable);
    strncpy(_tmp_buf, t, MAX_ARG_LEN - 1);
    return _tmp_buf;
}

/* Helper : resoudre le type d'une operation binaire (mode strict) */
static DataType check_binop_types(DataType left, DataType right,
                                   int line, int col, const char *op) {
    if (left == TYPE_UNKNOWN || right == TYPE_UNKNOWN)
        return TYPE_UNKNOWN;
    if (left != right) {
        fprintf(stderr,
            "Erreur_Semantique : incompatibilite de types dans l operation '%s'"
            " (integer vs float), ligne %d, colonne %d\n", op, line, col);
        return TYPE_UNKNOWN;
    }
    return left;
}


/* Line 189 of yacc.c  */
#line 141 "syntaxic.tab.c"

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
     T_FOR_IN = 274,
     T_TO = 275,
     T_ENDFOR = 276,
     T_INPUT = 277,
     T_AND = 278,
     T_OR = 279,
     T_NON = 280,
     T_OUT = 281,
     T_IDENT = 282,
     T_STRING = 283,
     T_CONST_INT = 284,
     T_CONST_FLOAT = 285,
     T_ASSIGN = 286,
     T_EQ_INIT = 287,
     T_LE = 288,
     T_GE = 289,
     T_EQ = 290,
     T_NEQ = 291,
     T_LT = 292,
     T_GT = 293,
     T_PLUS = 294,
     T_MINUS = 295,
     T_MUL = 296,
     T_DIV = 297,
     T_SEMI = 298,
     T_COLON = 299,
     T_PIPE = 300,
     T_LBRACE = 301,
     T_RBRACE = 302,
     T_LBRACK = 303,
     T_RBRACK = 304,
     T_LPAREN = 305,
     T_RPAREN = 306,
     T_COMMA = 307
   };
#endif



#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
{

/* Line 214 of yacc.c  */
#line 78 "syntaxic.y"

    int        int_val;
    float      float_val;
    char      *str_val;   /* identificateur ou temporaire alloue par strdup */
    DataType   dtype;
    ExprInfo   expr;      /* expression avec type propage */



/* Line 214 of yacc.c  */
#line 239 "syntaxic.tab.c"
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
#line 264 "syntaxic.tab.c"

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
#define YYNTOKENS  53
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  26
/* YYNRULES -- Number of rules.  */
#define YYNRULES  63
/* YYNRULES -- Number of states.  */
#define YYNSTATES  172

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   307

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
      45,    46,    47,    48,    49,    50,    51,    52
};

#if YYDEBUG
/* YYPRHS[YYN] -- Index of the first RHS symbol of rule number YYN in
   YYRHS.  */
static const yytype_uint16 yyprhs[] =
{
       0,     0,     3,    17,    20,    21,    23,    25,    31,    39,
      47,    57,    59,    63,    71,    79,    82,    84,    86,    89,
      90,    92,    94,    96,    98,   100,   102,   105,   110,   118,
     119,   120,   138,   139,   140,   153,   154,   167,   169,   171,
     177,   183,   185,   189,   191,   193,   197,   201,   205,   209,
     213,   215,   220,   222,   224,   228,   232,   236,   240,   244,
     248,   252,   256,   261
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int8 yyrhs[] =
{
      54,     0,    -1,     3,    27,    43,     5,    44,    55,     6,
      44,    46,    61,    47,     4,    43,    -1,    55,    56,    -1,
      -1,    57,    -1,    59,    -1,     7,    58,    44,    60,    43,
      -1,     7,    58,    44,    60,    32,    29,    43,    -1,     7,
      58,    44,    60,    32,    30,    43,    -1,     7,    58,    44,
      48,    60,    43,    29,    49,    43,    -1,    27,    -1,    58,
      45,    27,    -1,     8,    27,    44,     9,    32,    29,    43,
      -1,     8,    27,    44,    10,    32,    30,    43,    -1,     1,
      43,    -1,     9,    -1,    10,    -1,    61,    62,    -1,    -1,
      63,    -1,    64,    -1,    67,    -1,    70,    -1,    73,    -1,
      74,    -1,     1,    43,    -1,    27,    31,    77,    43,    -1,
      27,    48,    77,    49,    31,    77,    43,    -1,    -1,    -1,
      11,    50,    78,    51,    12,    44,    46,    65,    61,    47,
      13,    66,    46,    61,    47,    14,    43,    -1,    -1,    -1,
      15,    16,    68,    50,    78,    51,    69,    46,    61,    47,
      17,    43,    -1,    -1,    18,    27,    19,    72,    20,    72,
      46,    71,    61,    47,    21,    43,    -1,    29,    -1,    27,
      -1,    22,    50,    27,    51,    43,    -1,    26,    50,    75,
      51,    43,    -1,    76,    -1,    75,    52,    76,    -1,    28,
      -1,    27,    -1,    77,    39,    77,    -1,    77,    40,    77,
      -1,    77,    41,    77,    -1,    77,    42,    77,    -1,    50,
      77,    51,    -1,    27,    -1,    27,    48,    77,    49,    -1,
      29,    -1,    30,    -1,    77,    38,    77,    -1,    77,    37,
      77,    -1,    77,    34,    77,    -1,    77,    33,    77,    -1,
      77,    35,    77,    -1,    77,    36,    77,    -1,    78,    23,
      78,    -1,    78,    24,    78,    -1,    25,    50,    78,    51,
      -1,    50,    78,    51,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,   119,   119,   160,   161,   165,   166,   170,   181,   203,
     225,   242,   255,   271,   287,   302,   307,   308,   316,   317,
     321,   322,   323,   324,   325,   326,   327,   333,   358,   392,
     403,   390,   425,   430,   424,   454,   452,   491,   497,   509,
     523,   527,   528,   532,   537,   554,   564,   574,   584,   602,
     604,   613,   632,   639,   653,   660,   667,   674,   681,   688,
     695,   701,   707,   713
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
  "T_FOR", "T_FOR_IN", "T_TO", "T_ENDFOR", "T_INPUT", "T_AND", "T_OR",
  "T_NON", "T_OUT", "T_IDENT", "T_STRING", "T_CONST_INT", "T_CONST_FLOAT",
  "T_ASSIGN", "T_EQ_INIT", "T_LE", "T_GE", "T_EQ", "T_NEQ", "T_LT", "T_GT",
  "T_PLUS", "T_MINUS", "T_MUL", "T_DIV", "T_SEMI", "T_COLON", "T_PIPE",
  "T_LBRACE", "T_RBRACE", "T_LBRACK", "T_RBRACK", "T_LPAREN", "T_RPAREN",
  "T_COMMA", "$accept", "programme", "partie_declarations", "declaration",
  "decl_define", "liste_vars", "decl_constante", "type",
  "partie_instructions", "instruction", "affectation", "condition", "@1",
  "@2", "boucle_while", "@3", "@4", "boucle_for", "@5", "borne_for",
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
     305,   306,   307
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_uint8 yyr1[] =
{
       0,    53,    54,    55,    55,    56,    56,    57,    57,    57,
      57,    58,    58,    59,    59,    59,    60,    60,    61,    61,
      62,    62,    62,    62,    62,    62,    62,    63,    63,    65,
      66,    64,    68,    69,    67,    71,    70,    72,    72,    73,
      74,    75,    75,    76,    76,    77,    77,    77,    77,    77,
      77,    77,    77,    77,    78,    78,    78,    78,    78,    78,
      78,    78,    78,    78
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,    13,     2,     0,     1,     1,     5,     7,     7,
       9,     1,     3,     7,     7,     2,     1,     1,     2,     0,
       1,     1,     1,     1,     1,     1,     2,     4,     7,     0,
       0,    17,     0,     0,    12,     0,    12,     1,     1,     5,
       5,     1,     3,     1,     1,     3,     3,     3,     3,     3,
       1,     4,     1,     1,     3,     3,     3,     3,     3,     3,
       3,     3,     4,     3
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
       0,     0,     0,     0,     0,     0,     0,     0,    50,    52,
      53,     0,     0,     0,     0,     0,     0,    44,    43,     0,
      41,     0,     0,     0,     2,     0,     8,     9,    13,    14,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    38,    37,
       0,     0,     0,     0,     0,    27,     0,     0,     0,     0,
      49,    63,    57,    56,    58,    59,    55,    54,    45,    46,
      47,    48,    60,    61,     0,     0,     0,    39,    40,    42,
       0,    10,    62,    51,     0,    33,     0,     0,    29,     0,
      35,    28,    19,    19,    19,     0,     0,     0,     0,     0,
       0,    30,     0,     0,     0,    34,    36,    19,     0,     0,
       0,    31
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,     2,     8,    13,    14,    19,    15,    29,    25,    41,
      42,    43,   152,   164,    44,    74,   149,    45,   154,   110,
      46,    47,    79,    80,    72,    73
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -60
static const yytype_int16 yypact[] =
{
       8,    -9,    23,   -22,   -60,    20,   -10,   -60,   116,     5,
      12,    31,    33,   -60,   -60,   -60,   -60,    17,   -60,   -35,
      30,   -60,    -2,    38,    21,     2,   -60,   -60,    41,   -28,
     -60,    35,    50,    59,    34,    90,    82,    60,    63,   -29,
     148,   -60,   -60,   -60,   -60,   -60,   -60,   -60,    77,    58,
     -60,   157,   158,   -60,    78,   -60,   168,   162,    71,    89,
      89,   147,   163,   150,   151,   152,   153,   149,   154,   -60,
     -60,    78,   132,   -18,   155,   -13,   140,   -60,   -60,    94,
     -60,    89,   120,   109,   -60,   159,   -60,   -60,   -60,   -60,
      78,    89,    96,     3,    89,    89,    89,    89,    89,    89,
      89,    89,    89,    89,    78,    78,   185,    78,   -60,   -60,
     178,   160,   161,    71,   102,   -60,   169,   164,    29,   115,
     -60,   -60,   141,   141,   141,   141,   141,   141,   143,   143,
     -60,   -60,   177,   -60,   165,    53,   -13,   -60,   -60,   -60,
      89,   -60,   -60,   -60,   166,   -60,   167,   136,   -60,   170,
     -60,   -60,   -60,   -60,   -60,    44,    46,    68,   193,   194,
     189,   -60,   171,   172,   173,   -60,   -60,   -60,    74,   203,
     175,   -60
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
     -60,   -60,   -60,   -60,   -60,   -60,   -60,   192,   -27,   -60,
     -60,   -60,   -60,   -60,   -60,   -60,   -60,   -60,   -60,    85,
     -60,   -60,   -60,   110,   -59,     7
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -1
static const yytype_uint8 yytable[] =
{
      82,    83,    59,    33,    49,   104,   105,    26,    27,    22,
      23,     1,    92,    34,   108,    50,   109,    35,     3,    60,
      36,     5,   114,     4,    37,     6,   104,   105,    38,    39,
      31,    32,   119,   106,     7,   122,   123,   124,   125,   126,
     127,   128,   129,   130,   131,    33,    28,    33,    16,    40,
      26,    27,   104,   105,   121,    34,    17,    34,    18,    35,
      20,    35,    36,    21,    36,    30,    37,    51,    37,    33,
      38,    39,    38,    39,    24,    33,   104,   105,    93,    34,
     142,   147,    52,    35,    54,    34,    36,    63,    64,    35,
      37,   158,    36,   159,    38,    39,    37,   118,    77,    78,
      38,    39,    53,    67,   145,    68,    55,    69,    70,    56,
      57,   132,   133,    58,   135,   160,    68,     9,    69,    70,
      62,   169,    10,    11,    12,   155,   156,   157,    71,    94,
      95,    96,    97,    98,    99,   100,   101,   102,   103,    81,
     168,   100,   101,   102,   103,   112,   113,   120,   100,   101,
     102,   103,    61,   120,   100,   101,   102,   103,   116,   100,
     101,   102,   103,   115,   143,    94,    95,    96,    97,    98,
      99,   100,   101,   102,   103,   100,   101,   102,   103,   151,
     100,   101,   102,   103,   102,   103,    65,    75,    66,    76,
      84,   111,    85,    86,    87,    88,    89,   134,   136,    90,
     140,   105,    91,   137,   138,   107,   161,   141,   117,   144,
     163,   162,   148,   150,   165,   166,   153,   170,   171,   167,
      48,   146,     0,   139
};

static const yytype_int16 yycheck[] =
{
      59,    60,    31,     1,    32,    23,    24,     9,    10,    44,
      45,     3,    71,    11,    27,    43,    29,    15,    27,    48,
      18,    43,    81,     0,    22,     5,    23,    24,    26,    27,
       9,    10,    91,    51,    44,    94,    95,    96,    97,    98,
      99,   100,   101,   102,   103,     1,    48,     1,    43,    47,
       9,    10,    23,    24,    51,    11,    44,    11,    27,    15,
      27,    15,    18,    46,    18,    27,    22,    32,    22,     1,
      26,    27,    26,    27,    44,     1,    23,    24,    71,    11,
      51,   140,    32,    15,    50,    11,    18,    29,    30,    15,
      22,    47,    18,    47,    26,    27,    22,    90,    27,    28,
      26,    27,    43,    25,    51,    27,    16,    29,    30,    27,
      50,   104,   105,    50,   107,    47,    27,     1,    29,    30,
      43,    47,     6,     7,     8,   152,   153,   154,    50,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    50,
     167,    39,    40,    41,    42,    51,    52,    51,    39,    40,
      41,    42,     4,    51,    39,    40,    41,    42,    49,    39,
      40,    41,    42,    43,    49,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    39,    40,    41,    42,    43,
      39,    40,    41,    42,    41,    42,    29,    19,    30,    27,
      43,    51,    29,    43,    43,    43,    43,    12,    20,    50,
      31,    24,    48,    43,    43,    50,    13,    43,    49,    44,
      21,    17,    46,    46,    43,    43,    46,    14,    43,    46,
      28,   136,    -1,   113
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,     3,    54,    27,     0,    43,     5,    44,    55,     1,
       6,     7,     8,    56,    57,    59,    43,    44,    27,    58,
      27,    46,    44,    45,    44,    61,     9,    10,    48,    60,
      27,     9,    10,     1,    11,    15,    18,    22,    26,    27,
      47,    62,    63,    64,    67,    70,    73,    74,    60,    32,
      43,    32,    32,    43,    50,    16,    27,    50,    50,    31,
      48,     4,    43,    29,    30,    29,    30,    25,    27,    29,
      30,    50,    77,    78,    68,    19,    27,    27,    28,    75,
      76,    50,    77,    77,    43,    29,    43,    43,    43,    43,
      50,    48,    77,    78,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    23,    24,    51,    50,    27,    29,
      72,    51,    51,    52,    77,    43,    49,    49,    78,    77,
      51,    51,    77,    77,    77,    77,    77,    77,    77,    77,
      77,    77,    78,    78,    12,    78,    20,    43,    43,    76,
      31,    43,    51,    49,    44,    51,    72,    77,    46,    69,
      46,    43,    65,    46,    71,    61,    61,    61,    47,    47,
      47,    13,    17,    21,    66,    43,    43,    46,    61,    47,
      14,    43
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
#line 127 "syntaxic.y"
    {
            /* Émet HALT */
            qt_emit(&quadtable, QOP_HALT, "vide", "vide", "vide");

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
#line 171 "syntaxic.y"
    {
            /* Mise à jour rétroactive du type pour toutes les vars en attente */
            int i;
            for (i = 0; i < pending_count; i++) {
                Symbol *sym = st_lookup(&symtable, pending_vars[i]);
                if (sym) sym->type = current_type;
            }
            pending_reset();
        ;}
    break;

  case 8:

/* Line 1455 of yacc.c  */
#line 182 "syntaxic.y"
    {
            /* Mise à jour du type + valeur initiale entière */
            int i;
            for (i = 0; i < pending_count; i++) {
                Symbol *sym = st_lookup(&symtable, pending_vars[i]);
                if (sym) {
                    sym->type = current_type;
                    sym->is_initialized = 1;
                    if (current_type == TYPE_INTEGER)
                        sym->value.int_val = (yyvsp[(6) - (7)].int_val);
                    else
                        sym->value.float_val = (float)(yyvsp[(6) - (7)].int_val);
                    /* Quadruplet d'initialisation */
                    char buf[MAX_ARG_LEN];
                    snprintf(buf, MAX_ARG_LEN, "%d", (yyvsp[(6) - (7)].int_val));
                    qt_emit(&quadtable, QOP_ASSIGN, buf, "vide", pending_vars[i]);
                }
            }
            pending_reset();
        ;}
    break;

  case 9:

/* Line 1455 of yacc.c  */
#line 204 "syntaxic.y"
    {
            /* Mise à jour du type + valeur initiale flottante */
            int i;
            for (i = 0; i < pending_count; i++) {
                Symbol *sym = st_lookup(&symtable, pending_vars[i]);
                if (sym) {
                    sym->type = current_type;
                    sym->is_initialized = 1;
                    if (current_type == TYPE_FLOAT)
                        sym->value.float_val = (yyvsp[(6) - (7)].float_val);
                    else
                        sym->value.int_val = (int)(yyvsp[(6) - (7)].float_val);
                    /* Quadruplet d'initialisation */
                    char buf[MAX_ARG_LEN];
                    snprintf(buf, MAX_ARG_LEN, "%.6g", (double)(yyvsp[(6) - (7)].float_val));
                    qt_emit(&quadtable, QOP_ASSIGN, buf, "vide", pending_vars[i]);
                }
            }
            pending_reset();
        ;}
    break;

  case 10:

/* Line 1455 of yacc.c  */
#line 226 "syntaxic.y"
    {
            /* Mise à jour : nature ARRAY + type + taille */
            int i;
            for (i = 0; i < pending_count; i++) {
                Symbol *sym = st_lookup(&symtable, pending_vars[i]);
                if (sym) {
                    sym->type = current_type;
                    sym->nature = NAT_ARRAY;
                    sym->array_size = (yyvsp[(7) - (9)].int_val);
                }
            }
            pending_reset();
        ;}
    break;

  case 11:

/* Line 1455 of yacc.c  */
#line 243 "syntaxic.y"
    {
            if (st_lookup(&symtable, (yyvsp[(1) - (1)].str_val)) != NULL) {
                report_error("Erreur_Semantique : double declaration",
                             (yylsp[(1) - (1)]).first_line, (yylsp[(1) - (1)]).first_column, (yyvsp[(1) - (1)].str_val));
            } else {
                Value empty_val; empty_val.int_val = 0;
                st_insert(&symtable, (yyvsp[(1) - (1)].str_val), NAT_VAR, TYPE_UNKNOWN,
                          0, empty_val, 0, (yylsp[(1) - (1)]).first_line, (yylsp[(1) - (1)]).first_column);
                pending_add((yyvsp[(1) - (1)].str_val));
            }
            free((yyvsp[(1) - (1)].str_val));
        ;}
    break;

  case 12:

/* Line 1455 of yacc.c  */
#line 256 "syntaxic.y"
    {
            if (st_lookup(&symtable, (yyvsp[(3) - (3)].str_val)) != NULL) {
                report_error("Erreur_Semantique : double declaration",
                             (yylsp[(3) - (3)]).first_line, (yylsp[(3) - (3)]).first_column, (yyvsp[(3) - (3)].str_val));
            } else {
                Value empty_val; empty_val.int_val = 0;
                st_insert(&symtable, (yyvsp[(3) - (3)].str_val), NAT_VAR, TYPE_UNKNOWN,
                          0, empty_val, 0, (yylsp[(3) - (3)]).first_line, (yylsp[(3) - (3)]).first_column);
                pending_add((yyvsp[(3) - (3)].str_val));
            }
            free((yyvsp[(3) - (3)].str_val));
        ;}
    break;

  case 13:

/* Line 1455 of yacc.c  */
#line 272 "syntaxic.y"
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
                qt_emit(&quadtable, QOP_ASSIGN, buf, "vide", (yyvsp[(2) - (7)].str_val));
            }
            free((yyvsp[(2) - (7)].str_val));
        ;}
    break;

  case 14:

/* Line 1455 of yacc.c  */
#line 288 "syntaxic.y"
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
                qt_emit(&quadtable, QOP_ASSIGN, buf, "vide", (yyvsp[(2) - (7)].str_val));
            }
            free((yyvsp[(2) - (7)].str_val));
        ;}
    break;

  case 15:

/* Line 1455 of yacc.c  */
#line 303 "syntaxic.y"
    { yyerror("Erreur_Syntaxique : declaration de constante malformee"); ;}
    break;

  case 16:

/* Line 1455 of yacc.c  */
#line 307 "syntaxic.y"
    { current_type = TYPE_INTEGER; ;}
    break;

  case 17:

/* Line 1455 of yacc.c  */
#line 308 "syntaxic.y"
    { current_type = TYPE_FLOAT;   ;}
    break;

  case 26:

/* Line 1455 of yacc.c  */
#line 328 "syntaxic.y"
    { yyerror("Erreur_Syntaxique : instruction invalide"); ;}
    break;

  case 27:

/* Line 1455 of yacc.c  */
#line 334 "syntaxic.y"
    {
            Symbol *sym = st_lookup(&symtable, (yyvsp[(1) - (4)].str_val));
            if (sym == NULL)
                report_error("Erreur_Semantique : identificateur non declare",
                             (yylsp[(1) - (4)]).first_line, (yylsp[(1) - (4)]).first_column, (yyvsp[(1) - (4)].str_val));
            else if (sym->nature == NAT_CONST)
                report_error("Erreur_Semantique : tentative de modification d une constante",
                             (yylsp[(1) - (4)]).first_line, (yylsp[(1) - (4)]).first_column, (yyvsp[(1) - (4)].str_val));
            else {
                /* Verification incompatibilite de types dans l'affectation */
                if (sym->type != TYPE_UNKNOWN && (yyvsp[(3) - (4)].expr).type != TYPE_UNKNOWN
                    && sym->type != (yyvsp[(3) - (4)].expr).type) {
                    fprintf(stderr,
                        "Erreur_Semantique : incompatibilite de types dans l affectation"
                        " (%s <- %s), ligne %d, colonne %d, entite : '%s'\n",
                        sym->type == TYPE_INTEGER ? "integer" : "float",
                        (yyvsp[(3) - (4)].expr).type == TYPE_INTEGER ? "integer" : "float",
                        (yylsp[(1) - (4)]).first_line, (yylsp[(1) - (4)]).first_column, (yyvsp[(1) - (4)].str_val));
                }
                qt_emit(&quadtable, QOP_ASSIGN, (yyvsp[(3) - (4)].expr).place, "vide", (yyvsp[(1) - (4)].str_val));
            }
            free((yyvsp[(1) - (4)].str_val));
            free((yyvsp[(3) - (4)].expr).place);
        ;}
    break;

  case 28:

/* Line 1455 of yacc.c  */
#line 359 "syntaxic.y"
    {
            Symbol *sym = st_lookup(&symtable, (yyvsp[(1) - (7)].str_val));
            if (sym == NULL)
                report_error("Erreur_Semantique : identificateur non declare",
                             (yylsp[(1) - (7)]).first_line, (yylsp[(1) - (7)]).first_column, (yyvsp[(1) - (7)].str_val));
            else if (sym->nature != NAT_ARRAY)
                report_error("Erreur_Semantique : indexation d une variable non-tableau",
                             (yylsp[(1) - (7)]).first_line, (yylsp[(1) - (7)]).first_column, (yyvsp[(1) - (7)].str_val));
            else {
                /* Verification indice flottant */
                if ((yyvsp[(3) - (7)].expr).type == TYPE_FLOAT)
                    report_error("Erreur_Semantique : indice de tableau de type reel (entier requis)",
                                 (yylsp[(3) - (7)]).first_line, (yylsp[(3) - (7)]).first_column, (yyvsp[(1) - (7)].str_val));
                /* Verification incompatibilite de types */
                if (sym->type != TYPE_UNKNOWN && (yyvsp[(6) - (7)].expr).type != TYPE_UNKNOWN
                    && sym->type != (yyvsp[(6) - (7)].expr).type) {
                    fprintf(stderr,
                        "Erreur_Semantique : incompatibilite de types dans l affectation"
                        " (%s <- %s), ligne %d, colonne %d, entite : '%s'\n",
                        sym->type == TYPE_INTEGER ? "integer" : "float",
                        (yyvsp[(6) - (7)].expr).type == TYPE_INTEGER ? "integer" : "float",
                        (yylsp[(1) - (7)]).first_line, (yylsp[(1) - (7)]).first_column, (yyvsp[(1) - (7)].str_val));
                }
                qt_emit(&quadtable, QOP_ARR_WRITE, (yyvsp[(3) - (7)].expr).place, (yyvsp[(6) - (7)].expr).place, (yyvsp[(1) - (7)].str_val));
            }
            free((yyvsp[(1) - (7)].str_val)); free((yyvsp[(3) - (7)].expr).place); free((yyvsp[(6) - (7)].expr).place);
        ;}
    break;

  case 29:

/* Line 1455 of yacc.c  */
#line 392 "syntaxic.y"
    {
              /* BZ : si la condition est fausse, sauter vers le bloc else */
              /* arg1 = index cible (inconnu, sera patché par backpatching) */
              /* arg2 = variable contenant le résultat de la condition     */
              int bz_idx = qt_emit(&quadtable, QOP_BZ, "vide", (yyvsp[(3) - (7)].str_val), "vide");
              free((yyvsp[(3) - (7)].str_val));
              (yyval.int_val) = bz_idx; /* sauvegarde index BZ pour backpatching */
          ;}
    break;

  case 30:

/* Line 1455 of yacc.c  */
#line 403 "syntaxic.y"
    {
              /* BR : saut inconditionnel pour éviter le bloc else */
              int br_idx = qt_emit(&quadtable, QOP_BR, "vide", "vide", "vide");
              /* Backpatch du BZ : il saute ici (début du bloc else) */
              char idx_buf[MAX_ARG_LEN];
              snprintf(idx_buf, MAX_ARG_LEN, "%d", quadtable.count);
              qt_patch_arg1(&quadtable, (yyvsp[(8) - (11)].int_val), idx_buf);
              (yyval.int_val) = br_idx; /* sauvegarde index BR pour backpatching */
          ;}
    break;

  case 31:

/* Line 1455 of yacc.c  */
#line 414 "syntaxic.y"
    {
              /* Backpatch du BR : il saute ici (après le bloc else) */
              char idx_buf[MAX_ARG_LEN];
              snprintf(idx_buf, MAX_ARG_LEN, "%d", quadtable.count);
              qt_patch_arg1(&quadtable, (yyvsp[(12) - (17)].int_val), idx_buf);
          ;}
    break;

  case 32:

/* Line 1455 of yacc.c  */
#line 425 "syntaxic.y"
    {
              /* Sauvegarde l'index de début (où la condition sera évaluée) */
              (yyval.int_val) = quadtable.count;
          ;}
    break;

  case 33:

/* Line 1455 of yacc.c  */
#line 430 "syntaxic.y"
    {
              /* BZ : si condition fausse, sortir de la boucle */
              int bz_idx = qt_emit(&quadtable, QOP_BZ, "vide", (yyvsp[(5) - (6)].str_val), "vide");
              free((yyvsp[(5) - (6)].str_val));
              (yyval.int_val) = bz_idx; /* sauvegarde index BZ pour backpatching */
          ;}
    break;

  case 34:

/* Line 1455 of yacc.c  */
#line 438 "syntaxic.y"
    {
            /* BR : retour au début de la boucle (réévaluer la condition) */
            char start_buf[MAX_ARG_LEN];
            snprintf(start_buf, MAX_ARG_LEN, "%d", (yyvsp[(3) - (12)].int_val));
            qt_emit(&quadtable, QOP_BR, start_buf, "vide", "vide");
            /* Backpatch du BZ : il saute ici (après la boucle) */
            char end_buf[MAX_ARG_LEN];
            snprintf(end_buf, MAX_ARG_LEN, "%d", quadtable.count);
            qt_patch_arg1(&quadtable, (yyvsp[(7) - (12)].int_val), end_buf);
        ;}
    break;

  case 35:

/* Line 1455 of yacc.c  */
#line 454 "syntaxic.y"
    {
              /* Initialisation : idf = val_init */
              Symbol *sym = st_lookup(&symtable, (yyvsp[(2) - (7)].str_val));
              if (sym == NULL)
                  report_error("Erreur_Semantique : identificateur non declare",
                               (yylsp[(2) - (7)]).first_line, (yylsp[(2) - (7)]).first_column, (yyvsp[(2) - (7)].str_val));
              qt_emit(&quadtable, QOP_ASSIGN, (yyvsp[(4) - (7)].str_val), "vide", (yyvsp[(2) - (7)].str_val));
              free((yyvsp[(4) - (7)].str_val));
              /* Sauvegarde l'index de début du corps de boucle */
              (yyval.int_val) = quadtable.count;
          ;}
    break;

  case 36:

/* Line 1455 of yacc.c  */
#line 468 "syntaxic.y"
    {
            /* Incrémente idf */
            char *tmp = strdup(new_temp());
            qt_emit(&quadtable, QOP_ADD, (yyvsp[(2) - (12)].str_val), "1", tmp);
            qt_emit(&quadtable, QOP_ASSIGN, tmp, "vide", (yyvsp[(2) - (12)].str_val));
            /* Comparaison i <= limite */
            char *cmp = strdup(new_temp());
            qt_emit(&quadtable, QOP_LE, (yyvsp[(2) - (12)].str_val), (yyvsp[(6) - (12)].str_val), cmp);
            /* BZ : si condition fausse (i > limite), sortir */
            int bz_idx = qt_emit(&quadtable, QOP_BZ, "vide", cmp, "vide");
            /* BR : retour au début du corps de boucle */
            char start_buf[MAX_ARG_LEN];
            snprintf(start_buf, MAX_ARG_LEN, "%d", (yyvsp[(8) - (12)].int_val));
            qt_emit(&quadtable, QOP_BR, start_buf, "vide", "vide");
            /* Backpatch du BZ : il saute ici (après la boucle) */
            char exit_buf[MAX_ARG_LEN];
            snprintf(exit_buf, MAX_ARG_LEN, "%d", quadtable.count);
            qt_patch_arg1(&quadtable, bz_idx, exit_buf);
            free(tmp); free(cmp); free((yyvsp[(2) - (12)].str_val)); free((yyvsp[(6) - (12)].str_val));
        ;}
    break;

  case 37:

/* Line 1455 of yacc.c  */
#line 492 "syntaxic.y"
    {
            char *buf = (char *)malloc(MAX_ARG_LEN);
            snprintf(buf, MAX_ARG_LEN, "%d", (yyvsp[(1) - (1)].int_val));
            (yyval.str_val) = buf;
        ;}
    break;

  case 38:

/* Line 1455 of yacc.c  */
#line 498 "syntaxic.y"
    {
            Symbol *sym = st_lookup(&symtable, (yyvsp[(1) - (1)].str_val));
            if (sym == NULL)
                report_error("Erreur_Semantique : identificateur non declare",
                             (yylsp[(1) - (1)]).first_line, (yylsp[(1) - (1)]).first_column, (yyvsp[(1) - (1)].str_val));
            (yyval.str_val) = (yyvsp[(1) - (1)].str_val); /* $1 est déjà un strdup du lexer */
        ;}
    break;

  case 39:

/* Line 1455 of yacc.c  */
#line 510 "syntaxic.y"
    {
            Symbol *sym = st_lookup(&symtable, (yyvsp[(3) - (5)].str_val));
            if (sym == NULL)
                report_error("Erreur_Semantique : identificateur non declare",
                             (yylsp[(3) - (5)]).first_line, (yylsp[(3) - (5)]).first_column, (yyvsp[(3) - (5)].str_val));
            else
                qt_emit(&quadtable, QOP_IN, "vide", "vide", (yyvsp[(3) - (5)].str_val));
            free((yyvsp[(3) - (5)].str_val));
        ;}
    break;

  case 43:

/* Line 1455 of yacc.c  */
#line 533 "syntaxic.y"
    {
            qt_emit(&quadtable, QOP_OUT_STR, (yyvsp[(1) - (1)].str_val), "vide", "vide");
            free((yyvsp[(1) - (1)].str_val));
        ;}
    break;

  case 44:

/* Line 1455 of yacc.c  */
#line 538 "syntaxic.y"
    {
            Symbol *sym = st_lookup(&symtable, (yyvsp[(1) - (1)].str_val));
            if (sym == NULL)
                report_error("Erreur_Semantique : identificateur non declare",
                             (yylsp[(1) - (1)]).first_line, (yylsp[(1) - (1)]).first_column, (yyvsp[(1) - (1)].str_val));
            else
                qt_emit(&quadtable, QOP_OUT_VAR, (yyvsp[(1) - (1)].str_val), "vide", "vide");
            free((yyvsp[(1) - (1)].str_val));
        ;}
    break;

  case 45:

/* Line 1455 of yacc.c  */
#line 555 "syntaxic.y"
    {
            char *t = strdup(new_temp());
            DataType rt = check_binop_types((yyvsp[(1) - (3)].expr).type, (yyvsp[(3) - (3)].expr).type,
                              (yylsp[(2) - (3)]).first_line, (yylsp[(2) - (3)]).first_column, "+");
            qt_emit(&quadtable, QOP_ADD, (yyvsp[(1) - (3)].expr).place, (yyvsp[(3) - (3)].expr).place, t);
            free((yyvsp[(1) - (3)].expr).place); free((yyvsp[(3) - (3)].expr).place);
            (yyval.expr).place = t;
            (yyval.expr).type  = rt;
        ;}
    break;

  case 46:

/* Line 1455 of yacc.c  */
#line 565 "syntaxic.y"
    {
            char *t = strdup(new_temp());
            DataType rt = check_binop_types((yyvsp[(1) - (3)].expr).type, (yyvsp[(3) - (3)].expr).type,
                              (yylsp[(2) - (3)]).first_line, (yylsp[(2) - (3)]).first_column, "-");
            qt_emit(&quadtable, QOP_SUB, (yyvsp[(1) - (3)].expr).place, (yyvsp[(3) - (3)].expr).place, t);
            free((yyvsp[(1) - (3)].expr).place); free((yyvsp[(3) - (3)].expr).place);
            (yyval.expr).place = t;
            (yyval.expr).type  = rt;
        ;}
    break;

  case 47:

/* Line 1455 of yacc.c  */
#line 575 "syntaxic.y"
    {
            char *t = strdup(new_temp());
            DataType rt = check_binop_types((yyvsp[(1) - (3)].expr).type, (yyvsp[(3) - (3)].expr).type,
                              (yylsp[(2) - (3)]).first_line, (yylsp[(2) - (3)]).first_column, "*");
            qt_emit(&quadtable, QOP_MUL, (yyvsp[(1) - (3)].expr).place, (yyvsp[(3) - (3)].expr).place, t);
            free((yyvsp[(1) - (3)].expr).place); free((yyvsp[(3) - (3)].expr).place);
            (yyval.expr).place = t;
            (yyval.expr).type  = rt;
        ;}
    break;

  case 48:

/* Line 1455 of yacc.c  */
#line 585 "syntaxic.y"
    {
            /* Verification division par zero (constantes connues) */
            if ((yyvsp[(3) - (3)].expr).type == TYPE_INTEGER && strcmp((yyvsp[(3) - (3)].expr).place, "0") == 0)
                report_error("Erreur_Semantique : division par zero",
                             (yylsp[(3) - (3)]).first_line, (yylsp[(3) - (3)]).first_column, (yyvsp[(3) - (3)].expr).place);
            else if ((yyvsp[(3) - (3)].expr).type == TYPE_FLOAT && atof((yyvsp[(3) - (3)].expr).place) == 0.0)
                report_error("Erreur_Semantique : division par zero",
                             (yylsp[(3) - (3)]).first_line, (yylsp[(3) - (3)]).first_column, (yyvsp[(3) - (3)].expr).place);

            char *t = strdup(new_temp());
            DataType rt = check_binop_types((yyvsp[(1) - (3)].expr).type, (yyvsp[(3) - (3)].expr).type,
                              (yylsp[(2) - (3)]).first_line, (yylsp[(2) - (3)]).first_column, "/");
            qt_emit(&quadtable, QOP_DIV, (yyvsp[(1) - (3)].expr).place, (yyvsp[(3) - (3)].expr).place, t);
            free((yyvsp[(1) - (3)].expr).place); free((yyvsp[(3) - (3)].expr).place);
            (yyval.expr).place = t;
            (yyval.expr).type  = rt;
        ;}
    break;

  case 49:

/* Line 1455 of yacc.c  */
#line 603 "syntaxic.y"
    { (yyval.expr) = (yyvsp[(2) - (3)].expr); ;}
    break;

  case 50:

/* Line 1455 of yacc.c  */
#line 605 "syntaxic.y"
    {
            Symbol *sym = st_lookup(&symtable, (yyvsp[(1) - (1)].str_val));
            if (sym == NULL)
                report_error("Erreur_Semantique : identificateur non declare",
                             (yylsp[(1) - (1)]).first_line, (yylsp[(1) - (1)]).first_column, (yyvsp[(1) - (1)].str_val));
            (yyval.expr).place = (yyvsp[(1) - (1)].str_val);
            (yyval.expr).type  = (sym != NULL) ? sym->type : TYPE_UNKNOWN;
        ;}
    break;

  case 51:

/* Line 1455 of yacc.c  */
#line 614 "syntaxic.y"
    {
            Symbol *sym = st_lookup(&symtable, (yyvsp[(1) - (4)].str_val));
            if (sym == NULL)
                report_error("Erreur_Semantique : identificateur non declare",
                             (yylsp[(1) - (4)]).first_line, (yylsp[(1) - (4)]).first_column, (yyvsp[(1) - (4)].str_val));
            else if (sym->nature != NAT_ARRAY)
                report_error("Erreur_Semantique : indexation d une variable non-tableau",
                             (yylsp[(1) - (4)]).first_line, (yylsp[(1) - (4)]).first_column, (yyvsp[(1) - (4)].str_val));
            /* Verification indice flottant */
            if ((yyvsp[(3) - (4)].expr).type == TYPE_FLOAT)
                report_error("Erreur_Semantique : indice de tableau de type reel (entier requis)",
                             (yylsp[(3) - (4)]).first_line, (yylsp[(3) - (4)]).first_column, (yyvsp[(1) - (4)].str_val));
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_ARR_READ, (yyvsp[(1) - (4)].str_val), (yyvsp[(3) - (4)].expr).place, t);
            free((yyvsp[(1) - (4)].str_val)); free((yyvsp[(3) - (4)].expr).place);
            (yyval.expr).place = t;
            (yyval.expr).type  = (sym != NULL) ? sym->type : TYPE_UNKNOWN;
        ;}
    break;

  case 52:

/* Line 1455 of yacc.c  */
#line 633 "syntaxic.y"
    {
            char *buf = (char *)malloc(MAX_ARG_LEN);
            snprintf(buf, MAX_ARG_LEN, "%d", (yyvsp[(1) - (1)].int_val));
            (yyval.expr).place = buf;
            (yyval.expr).type  = TYPE_INTEGER;
        ;}
    break;

  case 53:

/* Line 1455 of yacc.c  */
#line 640 "syntaxic.y"
    {
            char *buf = (char *)malloc(MAX_ARG_LEN);
            snprintf(buf, MAX_ARG_LEN, "%.6g", (double)(yyvsp[(1) - (1)].float_val));
            (yyval.expr).place = buf;
            (yyval.expr).type  = TYPE_FLOAT;
        ;}
    break;

  case 54:

/* Line 1455 of yacc.c  */
#line 654 "syntaxic.y"
    {
            char *t = strdup(new_temp());
            check_binop_types((yyvsp[(1) - (3)].expr).type, (yyvsp[(3) - (3)].expr).type, (yylsp[(2) - (3)]).first_line, (yylsp[(2) - (3)]).first_column, ">");
            qt_emit(&quadtable, QOP_GT, (yyvsp[(1) - (3)].expr).place, (yyvsp[(3) - (3)].expr).place, t);
            free((yyvsp[(1) - (3)].expr).place); free((yyvsp[(3) - (3)].expr).place); (yyval.str_val) = t;
        ;}
    break;

  case 55:

/* Line 1455 of yacc.c  */
#line 661 "syntaxic.y"
    {
            char *t = strdup(new_temp());
            check_binop_types((yyvsp[(1) - (3)].expr).type, (yyvsp[(3) - (3)].expr).type, (yylsp[(2) - (3)]).first_line, (yylsp[(2) - (3)]).first_column, "<");
            qt_emit(&quadtable, QOP_LT, (yyvsp[(1) - (3)].expr).place, (yyvsp[(3) - (3)].expr).place, t);
            free((yyvsp[(1) - (3)].expr).place); free((yyvsp[(3) - (3)].expr).place); (yyval.str_val) = t;
        ;}
    break;

  case 56:

/* Line 1455 of yacc.c  */
#line 668 "syntaxic.y"
    {
            char *t = strdup(new_temp());
            check_binop_types((yyvsp[(1) - (3)].expr).type, (yyvsp[(3) - (3)].expr).type, (yylsp[(2) - (3)]).first_line, (yylsp[(2) - (3)]).first_column, ">=");
            qt_emit(&quadtable, QOP_GE, (yyvsp[(1) - (3)].expr).place, (yyvsp[(3) - (3)].expr).place, t);
            free((yyvsp[(1) - (3)].expr).place); free((yyvsp[(3) - (3)].expr).place); (yyval.str_val) = t;
        ;}
    break;

  case 57:

/* Line 1455 of yacc.c  */
#line 675 "syntaxic.y"
    {
            char *t = strdup(new_temp());
            check_binop_types((yyvsp[(1) - (3)].expr).type, (yyvsp[(3) - (3)].expr).type, (yylsp[(2) - (3)]).first_line, (yylsp[(2) - (3)]).first_column, "<=");
            qt_emit(&quadtable, QOP_LE, (yyvsp[(1) - (3)].expr).place, (yyvsp[(3) - (3)].expr).place, t);
            free((yyvsp[(1) - (3)].expr).place); free((yyvsp[(3) - (3)].expr).place); (yyval.str_val) = t;
        ;}
    break;

  case 58:

/* Line 1455 of yacc.c  */
#line 682 "syntaxic.y"
    {
            char *t = strdup(new_temp());
            check_binop_types((yyvsp[(1) - (3)].expr).type, (yyvsp[(3) - (3)].expr).type, (yylsp[(2) - (3)]).first_line, (yylsp[(2) - (3)]).first_column, "==");
            qt_emit(&quadtable, QOP_EQ, (yyvsp[(1) - (3)].expr).place, (yyvsp[(3) - (3)].expr).place, t);
            free((yyvsp[(1) - (3)].expr).place); free((yyvsp[(3) - (3)].expr).place); (yyval.str_val) = t;
        ;}
    break;

  case 59:

/* Line 1455 of yacc.c  */
#line 689 "syntaxic.y"
    {
            char *t = strdup(new_temp());
            check_binop_types((yyvsp[(1) - (3)].expr).type, (yyvsp[(3) - (3)].expr).type, (yylsp[(2) - (3)]).first_line, (yylsp[(2) - (3)]).first_column, "!=");
            qt_emit(&quadtable, QOP_NEQ, (yyvsp[(1) - (3)].expr).place, (yyvsp[(3) - (3)].expr).place, t);
            free((yyvsp[(1) - (3)].expr).place); free((yyvsp[(3) - (3)].expr).place); (yyval.str_val) = t;
        ;}
    break;

  case 60:

/* Line 1455 of yacc.c  */
#line 696 "syntaxic.y"
    {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_AND, (yyvsp[(1) - (3)].str_val), (yyvsp[(3) - (3)].str_val), t);
            free((yyvsp[(1) - (3)].str_val)); free((yyvsp[(3) - (3)].str_val)); (yyval.str_val) = t;
        ;}
    break;

  case 61:

/* Line 1455 of yacc.c  */
#line 702 "syntaxic.y"
    {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_OR, (yyvsp[(1) - (3)].str_val), (yyvsp[(3) - (3)].str_val), t);
            free((yyvsp[(1) - (3)].str_val)); free((yyvsp[(3) - (3)].str_val)); (yyval.str_val) = t;
        ;}
    break;

  case 62:

/* Line 1455 of yacc.c  */
#line 708 "syntaxic.y"
    {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_NOT, (yyvsp[(3) - (4)].str_val), "vide", t);
            free((yyvsp[(3) - (4)].str_val)); (yyval.str_val) = t;
        ;}
    break;

  case 63:

/* Line 1455 of yacc.c  */
#line 714 "syntaxic.y"
    { (yyval.str_val) = (yyvsp[(2) - (3)].str_val); ;}
    break;



/* Line 1455 of yacc.c  */
#line 2370 "syntaxic.tab.c"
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
#line 717 "syntaxic.y"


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

