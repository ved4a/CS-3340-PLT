/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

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

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 1 "Vedaa_Anand_PA4.y"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Vedaa_Anand_PA4_translator.h"

extern int yylex();
extern int yylineno;
void yyerror(const char *s);

symbolTable *globalST = NULL;
symbolTable *currentST = NULL;
quad **quadArray = NULL;
int quadIndex = 0;
int quadCapacity = 1000;
int tempCount = 0;
int labelCount = 0;

char *currentFunction = NULL;
symbol *currentFunctionSymbol = NULL;
int currentParamIndex = 0;

static IdList makeIdList(void);
static void appendId(IdList *list, const char *name, int line);
static void freeIdList(IdList *list);
static void declareIdentifierList(IdList *list, DataType dtype);
static void declareParameterList(IdList *list, DataType dtype);
static ArgList makeArgList(void);
static void appendArg(ArgList *list, const char *addr, DataType type);
static void freeArgList(ArgList *list);
static symbol *findParameterByIndex(symbolTable *st, int index);
static void ensureComparable(DataType left, DataType right, const char *context, int line);
static void ensureNumeric(DataType type, const char *context, int line);

#line 106 "Vedaa_Anand_PA4.tab.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "Vedaa_Anand_PA4.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_PROGRAM = 3,                    /* PROGRAM  */
  YYSYMBOL_FUNCTION = 4,                   /* FUNCTION  */
  YYSYMBOL_VAR = 5,                        /* VAR  */
  YYSYMBOL_INTEGER = 6,                    /* INTEGER  */
  YYSYMBOL_STRING = 7,                     /* STRING  */
  YYSYMBOL_WHILE = 8,                      /* WHILE  */
  YYSYMBOL_DO = 9,                         /* DO  */
  YYSYMBOL_IF = 10,                        /* IF  */
  YYSYMBOL_THEN = 11,                      /* THEN  */
  YYSYMBOL_ELSE = 12,                      /* ELSE  */
  YYSYMBOL_BEGIN_KW = 13,                  /* BEGIN_KW  */
  YYSYMBOL_END = 14,                       /* END  */
  YYSYMBOL_ID = 15,                        /* ID  */
  YYSYMBOL_NUM = 16,                       /* NUM  */
  YYSYMBOL_STR = 17,                       /* STR  */
  YYSYMBOL_MULOP = 18,                     /* MULOP  */
  YYSYMBOL_DIVOP = 19,                     /* DIVOP  */
  YYSYMBOL_ADDOP = 20,                     /* ADDOP  */
  YYSYMBOL_SUBOP = 21,                     /* SUBOP  */
  YYSYMBOL_LT = 22,                        /* LT  */
  YYSYMBOL_GT = 23,                        /* GT  */
  YYSYMBOL_LE = 24,                        /* LE  */
  YYSYMBOL_GE = 25,                        /* GE  */
  YYSYMBOL_EQ = 26,                        /* EQ  */
  YYSYMBOL_NE = 27,                        /* NE  */
  YYSYMBOL_ASSIGN = 28,                    /* ASSIGN  */
  YYSYMBOL_LPAREN = 29,                    /* LPAREN  */
  YYSYMBOL_RPAREN = 30,                    /* RPAREN  */
  YYSYMBOL_COMMA = 31,                     /* COMMA  */
  YYSYMBOL_SEMICOLON = 32,                 /* SEMICOLON  */
  YYSYMBOL_PERIOD = 33,                    /* PERIOD  */
  YYSYMBOL_COLON = 34,                     /* COLON  */
  YYSYMBOL_YYACCEPT = 35,                  /* $accept  */
  YYSYMBOL_program = 36,                   /* program  */
  YYSYMBOL_37_1 = 37,                      /* $@1  */
  YYSYMBOL_program_name = 38,              /* program_name  */
  YYSYMBOL_declaration_list_opt = 39,      /* declaration_list_opt  */
  YYSYMBOL_declaration_list = 40,          /* declaration_list  */
  YYSYMBOL_variable_list = 41,             /* variable_list  */
  YYSYMBOL_type = 42,                      /* type  */
  YYSYMBOL_function_declaration_list_opt = 43, /* function_declaration_list_opt  */
  YYSYMBOL_function_declaration_list = 44, /* function_declaration_list  */
  YYSYMBOL_function_declaration = 45,      /* function_declaration  */
  YYSYMBOL_46_2 = 46,                      /* $@2  */
  YYSYMBOL_function_header = 47,           /* function_header  */
  YYSYMBOL_48_3 = 48,                      /* $@3  */
  YYSYMBOL_49_4 = 49,                      /* $@4  */
  YYSYMBOL_parameter_list_opt = 50,        /* parameter_list_opt  */
  YYSYMBOL_parameter_list = 51,            /* parameter_list  */
  YYSYMBOL_parameter_declaration = 52,     /* parameter_declaration  */
  YYSYMBOL_variable_list_params = 53,      /* variable_list_params  */
  YYSYMBOL_compound_statement = 54,        /* compound_statement  */
  YYSYMBOL_M = 55,                         /* M  */
  YYSYMBOL_N = 56,                         /* N  */
  YYSYMBOL_statement_list = 57,            /* statement_list  */
  YYSYMBOL_statement = 58,                 /* statement  */
  YYSYMBOL_selection_statement = 59,       /* selection_statement  */
  YYSYMBOL_iteration_statement = 60,       /* iteration_statement  */
  YYSYMBOL_expression_list = 61,           /* expression_list  */
  YYSYMBOL_expression_list_opt = 62,       /* expression_list_opt  */
  YYSYMBOL_expression = 63,                /* expression  */
  YYSYMBOL_simple_expression = 64,         /* simple_expression  */
  YYSYMBOL_term = 65,                      /* term  */
  YYSYMBOL_factor = 66                     /* factor  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_int8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if !defined yyoverflow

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
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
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
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  5
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   94

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  35
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  32
/* YYNRULES -- Number of rules.  */
#define YYNRULES  62
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  122

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   289


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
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
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,    78,    78,    78,    89,    93,    94,    98,   102,   109,
     114,   121,   122,   126,   127,   131,   132,   136,   136,   158,
     185,   158,   209,   210,   214,   215,   219,   226,   231,   238,
     247,   253,   260,   263,   270,   304,   307,   310,   316,   330,
     343,   365,   370,   377,   378,   384,   388,   400,   412,   424,
     436,   448,   463,   467,   478,   492,   496,   507,   521,   538,
     545,   552,   555
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "PROGRAM", "FUNCTION",
  "VAR", "INTEGER", "STRING", "WHILE", "DO", "IF", "THEN", "ELSE",
  "BEGIN_KW", "END", "ID", "NUM", "STR", "MULOP", "DIVOP", "ADDOP",
  "SUBOP", "LT", "GT", "LE", "GE", "EQ", "NE", "ASSIGN", "LPAREN",
  "RPAREN", "COMMA", "SEMICOLON", "PERIOD", "COLON", "$accept", "program",
  "$@1", "program_name", "declaration_list_opt", "declaration_list",
  "variable_list", "type", "function_declaration_list_opt",
  "function_declaration_list", "function_declaration", "$@2",
  "function_header", "$@3", "$@4", "parameter_list_opt", "parameter_list",
  "parameter_declaration", "variable_list_params", "compound_statement",
  "M", "N", "statement_list", "statement", "selection_statement",
  "iteration_statement", "expression_list", "expression_list_opt",
  "expression", "simple_expression", "term", "factor", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-84)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-32)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int8 yypact[] =
{
       4,    -2,    31,   -84,     2,   -84,   -84,    47,    41,    58,
      60,   -84,   -23,    51,    54,    58,    37,   -84,    41,    53,
      16,   -84,   -84,    39,    42,   -84,    47,   -22,   -84,   -84,
     -84,    43,    44,    20,   -84,   -84,    54,    16,   -84,    55,
     -84,     0,    48,   -84,    -8,   -84,   -84,   -84,   -84,    45,
     -84,    50,    46,   -84,   -13,     0,    52,   -84,   -84,     0,
     -84,    18,    36,   -84,     0,   -84,   -84,   -84,    49,    55,
      56,    16,   -84,     0,    57,    71,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   -84,    20,    16,   -84,
     -84,   -84,    75,    59,    61,   -84,   -84,    20,    36,    36,
      38,    38,    38,    38,    38,    38,   -84,   -84,   -84,   -84,
      20,     0,   -84,    73,    62,   -84,   -84,    74,   -84,   -84,
      20,   -84
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,     0,     4,     0,     1,     2,     6,     0,    14,
       5,     9,     0,     0,     0,    13,     0,    17,     0,     0,
       0,    19,    30,     0,     0,    16,     6,     0,    10,    11,
      12,     0,     0,     0,     3,    15,     0,     0,     8,    23,
      30,     0,     0,    35,     0,    32,    36,    37,    18,     0,
      27,     0,    22,    24,     0,     0,    58,    59,    60,     0,
      30,    45,    52,    55,     0,    29,    30,     7,     0,     0,
       0,     0,    30,    44,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    34,     0,     0,    25,
      28,    26,     0,    43,     0,    41,    61,     0,    53,    54,
      46,    47,    48,    49,    50,    51,    56,    57,    33,    20,
       0,     0,    62,    39,     0,    40,    42,     0,    21,    30,
       0,    38
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -84,   -84,   -84,   -84,    63,   -84,    70,   -35,   -84,   -84,
      77,   -84,   -84,   -84,   -84,   -84,   -84,    24,   -84,   -11,
     -40,   -84,   -84,   -83,   -84,   -84,   -84,   -84,   -54,   -32,
     -16,   -21
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,     2,     7,     4,     9,    10,    12,    31,    14,    15,
      16,    26,    17,    32,   114,    51,    52,    53,    54,    43,
      33,   117,    44,    45,    46,    47,    93,    94,    60,    61,
      62,    63
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int8 yytable[] =
{
      55,    72,    49,    23,   108,    74,    65,     1,    19,    19,
      86,    20,    37,     3,   113,    56,    57,    58,    70,    95,
      75,    71,    29,    30,    66,    48,    87,   115,    40,    59,
      41,     5,    92,    22,     6,    42,    91,   121,    76,    77,
      78,    79,    80,    81,    82,    83,   100,   101,   102,   103,
     104,   105,     8,   109,    84,    85,    11,   116,    76,    77,
      98,    99,    13,   106,   107,    18,    21,    22,    28,    25,
      50,    90,    34,    39,    35,    38,    64,    67,    69,   120,
      68,    73,    97,    88,   110,   -31,   119,    96,    27,    36,
     111,   112,    24,    89,   118
};

static const yytype_int8 yycheck[] =
{
      40,    55,    37,    14,    87,    59,    14,     3,    31,    31,
      64,    34,    34,    15,    97,    15,    16,    17,    31,    73,
      60,    34,     6,     7,    32,    36,    66,   110,     8,    29,
      10,     0,    72,    13,    32,    15,    71,   120,    20,    21,
      22,    23,    24,    25,    26,    27,    78,    79,    80,    81,
      82,    83,     5,    88,    18,    19,    15,   111,    20,    21,
      76,    77,     4,    84,    85,     5,    15,    13,    15,    32,
      15,    15,    33,    29,    32,    32,    28,    32,    32,   119,
      30,    29,    11,    34,     9,    12,    12,    30,    18,    26,
      31,    30,    15,    69,    32
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     3,    36,    15,    38,     0,    32,    37,     5,    39,
      40,    15,    41,     4,    43,    44,    45,    47,     5,    31,
      34,    15,    13,    54,    45,    32,    46,    41,    15,     6,
       7,    42,    48,    55,    33,    32,    39,    34,    32,    29,
       8,    10,    15,    54,    57,    58,    59,    60,    54,    42,
      15,    50,    51,    52,    53,    55,    15,    16,    17,    29,
      63,    64,    65,    66,    28,    14,    32,    32,    30,    32,
      31,    34,    63,    29,    63,    55,    20,    21,    22,    23,
      24,    25,    26,    27,    18,    19,    63,    55,    34,    52,
      15,    42,    55,    61,    62,    63,    30,    11,    65,    65,
      64,    64,    64,    64,    64,    64,    66,    66,    58,    42,
       9,    31,    30,    58,    49,    58,    63,    56,    32,    12,
      55,    58
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    35,    37,    36,    38,    39,    39,    40,    40,    41,
      41,    42,    42,    43,    43,    44,    44,    46,    45,    48,
      49,    47,    50,    50,    51,    51,    52,    53,    53,    54,
      55,    56,    57,    57,    58,    58,    58,    58,    59,    59,
      60,    61,    61,    62,    62,    63,    63,    63,    63,    63,
      63,    63,    64,    64,    64,    65,    65,    65,    66,    66,
      66,    66,    66
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     0,     8,     1,     1,     0,     6,     5,     1,
       3,     1,     1,     1,     0,     3,     2,     0,     4,     0,
       0,    10,     1,     0,     1,     3,     3,     1,     3,     4,
       0,     0,     1,     4,     3,     1,     1,     1,     9,     5,
       6,     1,     3,     1,     0,     1,     3,     3,     3,     3,
       3,     3,     1,     3,     3,     1,     3,     3,     1,     1,
       1,     3,     4
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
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






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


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
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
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
      if (yytable_value_is_error (yyn))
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
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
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
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* $@1: %empty  */
#line 78 "Vedaa_Anand_PA4.y"
                                   {
        globalST = createSymbolTable("global", NULL);
        currentST = globalST;
    }
#line 1240 "Vedaa_Anand_PA4.tab.c"
    break;

  case 3: /* program: PROGRAM program_name SEMICOLON $@1 declaration_list_opt function_declaration_list_opt compound_statement PERIOD  */
#line 83 "Vedaa_Anand_PA4.y"
                              {
        addQuad(OP_STOP, NULL, NULL, NULL);
    }
#line 1248 "Vedaa_Anand_PA4.tab.c"
    break;

  case 4: /* program_name: ID  */
#line 89 "Vedaa_Anand_PA4.y"
       { (yyval.str) = (yyvsp[0].str); }
#line 1254 "Vedaa_Anand_PA4.tab.c"
    break;

  case 7: /* declaration_list: declaration_list VAR variable_list COLON type SEMICOLON  */
#line 98 "Vedaa_Anand_PA4.y"
                                                            {
        declareIdentifierList(&(yyvsp[-3].idlist), (yyvsp[-1].dtype));
        freeIdList(&(yyvsp[-3].idlist));
    }
#line 1263 "Vedaa_Anand_PA4.tab.c"
    break;

  case 8: /* declaration_list: VAR variable_list COLON type SEMICOLON  */
#line 102 "Vedaa_Anand_PA4.y"
                                             {
        declareIdentifierList(&(yyvsp[-3].idlist), (yyvsp[-1].dtype));
        freeIdList(&(yyvsp[-3].idlist));
    }
#line 1272 "Vedaa_Anand_PA4.tab.c"
    break;

  case 9: /* variable_list: ID  */
#line 109 "Vedaa_Anand_PA4.y"
       {
        IdList list = makeIdList();
        appendId(&list, (yyvsp[0].str), yylineno);
        (yyval.idlist) = list;
    }
#line 1282 "Vedaa_Anand_PA4.tab.c"
    break;

  case 10: /* variable_list: variable_list COMMA ID  */
#line 114 "Vedaa_Anand_PA4.y"
                             {
        appendId(&(yyvsp[-2].idlist), (yyvsp[0].str), yylineno);
        (yyval.idlist) = (yyvsp[-2].idlist);
    }
#line 1291 "Vedaa_Anand_PA4.tab.c"
    break;

  case 11: /* type: INTEGER  */
#line 121 "Vedaa_Anand_PA4.y"
            { (yyval.dtype) = TYPE_INTEGER; }
#line 1297 "Vedaa_Anand_PA4.tab.c"
    break;

  case 12: /* type: STRING  */
#line 122 "Vedaa_Anand_PA4.y"
             { (yyval.dtype) = TYPE_STRING; }
#line 1303 "Vedaa_Anand_PA4.tab.c"
    break;

  case 17: /* $@2: %empty  */
#line 136 "Vedaa_Anand_PA4.y"
                    {
        if (currentFunctionSymbol && currentFunctionSymbol->nestedTable)
        {
            currentST = currentFunctionSymbol->nestedTable;
        }
    }
#line 1314 "Vedaa_Anand_PA4.tab.c"
    break;

  case 18: /* function_declaration: function_header $@2 declaration_list_opt compound_statement  */
#line 142 "Vedaa_Anand_PA4.y"
                                            {
        addQuad(OP_RETURN, "retVal", NULL, NULL);
        if (currentST != NULL)
        {
            currentST = currentST->parent;
        }
        if (currentFunction) {
            free(currentFunction);
            currentFunction = NULL;
        }
        currentFunctionSymbol = NULL;
        currentParamIndex = 0;
    }
#line 1332 "Vedaa_Anand_PA4.tab.c"
    break;

  case 19: /* $@3: %empty  */
#line 158 "Vedaa_Anand_PA4.y"
                {
        if (currentFunction)
        {
            free(currentFunction);
        }
        currentFunction = strdup((yyvsp[0].str));
        currentFunctionSymbol = insertSymbol(currentST, (yyvsp[0].str), TYPE_FUNCTION, yylineno);
        if (currentFunctionSymbol && currentFunctionSymbol->nestedTable == NULL)
        {
            symbolTable *funcTable = createSymbolTable((yyvsp[0].str), currentST);
            currentFunctionSymbol->nestedTable = funcTable;
        }
        if (currentFunctionSymbol && currentFunctionSymbol->nestedTable)
        {
            symbol *retSym = lookupSymbol(currentFunctionSymbol->nestedTable, "retVal");
            if (retSym == NULL)
            {
                insertSymbol(currentFunctionSymbol->nestedTable, "retVal", TYPE_VOID, yylineno);
            }
        }
        currentParamIndex = 0;
        if (currentFunctionSymbol)
        {
            currentFunctionSymbol->paramCount = 0;
            currentFunctionSymbol->returnType = TYPE_VOID;
        }
    }
#line 1364 "Vedaa_Anand_PA4.tab.c"
    break;

  case 20: /* $@4: %empty  */
#line 185 "Vedaa_Anand_PA4.y"
                                                {
        if (currentFunctionSymbol)
        {
            currentFunctionSymbol->returnType = (yyvsp[0].dtype);
            if (currentFunctionSymbol->nestedTable)
            {
                symbol *retSym = lookupSymbol(currentFunctionSymbol->nestedTable, "retVal");
                if (retSym)
                {
                    retSym->type = (yyvsp[0].dtype);
                    int newSize = (retSym->type == TYPE_STRING) ? 8 : 4;
                    if (retSym->size != newSize)
                    {
                        currentFunctionSymbol->nestedTable->currentOffset += newSize;
                        retSym->size = newSize;
                        retSym->offset = -currentFunctionSymbol->nestedTable->currentOffset;
                    }
                }
            }
        }
    }
#line 1390 "Vedaa_Anand_PA4.tab.c"
    break;

  case 26: /* parameter_declaration: variable_list_params COLON type  */
#line 219 "Vedaa_Anand_PA4.y"
                                    {
        declareParameterList(&(yyvsp[-2].idlist), (yyvsp[0].dtype));
        freeIdList(&(yyvsp[-2].idlist));
    }
#line 1399 "Vedaa_Anand_PA4.tab.c"
    break;

  case 27: /* variable_list_params: ID  */
#line 226 "Vedaa_Anand_PA4.y"
       {
        IdList list = makeIdList();
        appendId(&list, (yyvsp[0].str), yylineno);
        (yyval.idlist) = list;
    }
#line 1409 "Vedaa_Anand_PA4.tab.c"
    break;

  case 28: /* variable_list_params: variable_list_params COMMA ID  */
#line 231 "Vedaa_Anand_PA4.y"
                                    {
        appendId(&(yyvsp[-2].idlist), (yyvsp[0].str), yylineno);
        (yyval.idlist) = (yyvsp[-2].idlist);
    }
#line 1418 "Vedaa_Anand_PA4.tab.c"
    break;

  case 29: /* compound_statement: BEGIN_KW M statement_list END  */
#line 238 "Vedaa_Anand_PA4.y"
                                  {
        (yyval.stmt).nextlist = (yyvsp[-1].stmt).nextlist;
        if ((yyvsp[-1].stmt).nextlist != NULL) {
            backPatch((yyvsp[-1].stmt).nextlist, (yyvsp[-2].quad_index));
        }
    }
#line 1429 "Vedaa_Anand_PA4.tab.c"
    break;

  case 30: /* M: %empty  */
#line 247 "Vedaa_Anand_PA4.y"
                {
        (yyval.quad_index) = quadIndex;
    }
#line 1437 "Vedaa_Anand_PA4.tab.c"
    break;

  case 31: /* N: %empty  */
#line 253 "Vedaa_Anand_PA4.y"
                {
        (yyval.quad_index) = quadIndex;
        addQuad(OP_GOTO, NULL, NULL, NULL);
    }
#line 1446 "Vedaa_Anand_PA4.tab.c"
    break;

  case 32: /* statement_list: statement  */
#line 260 "Vedaa_Anand_PA4.y"
              {
        (yyval.stmt).nextlist = (yyvsp[0].stmt).nextlist;
    }
#line 1454 "Vedaa_Anand_PA4.tab.c"
    break;

  case 33: /* statement_list: statement_list SEMICOLON M statement  */
#line 263 "Vedaa_Anand_PA4.y"
                                           {
        backPatch((yyvsp[-3].stmt).nextlist, (yyvsp[-1].quad_index));
        (yyval.stmt).nextlist = (yyvsp[0].stmt).nextlist;
    }
#line 1463 "Vedaa_Anand_PA4.tab.c"
    break;

  case 34: /* statement: ID ASSIGN expression  */
#line 270 "Vedaa_Anand_PA4.y"
                         {
        const char *targetName = (yyvsp[-2].str);
        symbol *lhsSym = lookupSymbolRecursive(currentST, (yyvsp[-2].str));

        if (currentFunctionSymbol && strcmp((yyvsp[-2].str), currentFunctionSymbol->name) == 0 && currentFunctionSymbol->nestedTable)
        {
            symbol *retSym = lookupSymbol(currentFunctionSymbol->nestedTable, "retVal");
            if (retSym)
            {
                lhsSym = retSym;
                targetName = retSym->name;
            }
        }

        if (lhsSym == NULL)
        {
            reportSemanticError(yylineno, "assignment to undeclared identifier '%s'", (yyvsp[-2].str));
        }
        else
        {
            if (lhsSym->type == TYPE_INTEGER && (yyvsp[0].expr).type != TYPE_INTEGER)
            {
                reportSemanticError(yylineno, "type mismatch assigning to integer '%s'", (yyvsp[-2].str));
            }
            else if (lhsSym->type == TYPE_STRING && (yyvsp[0].expr).type != TYPE_STRING)
            {
                reportSemanticError(yylineno, "type mismatch assigning to string '%s'", (yyvsp[-2].str));
            }

            addQuad(OP_ASSIGN, (yyvsp[0].expr).addr, NULL, targetName);
        }

        (yyval.stmt).nextlist = NULL;
    }
#line 1502 "Vedaa_Anand_PA4.tab.c"
    break;

  case 35: /* statement: compound_statement  */
#line 304 "Vedaa_Anand_PA4.y"
                         {
        (yyval.stmt).nextlist = (yyvsp[0].stmt).nextlist;
    }
#line 1510 "Vedaa_Anand_PA4.tab.c"
    break;

  case 36: /* statement: selection_statement  */
#line 307 "Vedaa_Anand_PA4.y"
                          {
        (yyval.stmt).nextlist = (yyvsp[0].stmt).nextlist;
    }
#line 1518 "Vedaa_Anand_PA4.tab.c"
    break;

  case 37: /* statement: iteration_statement  */
#line 310 "Vedaa_Anand_PA4.y"
                          {
        (yyval.stmt).nextlist = (yyvsp[0].stmt).nextlist;
    }
#line 1526 "Vedaa_Anand_PA4.tab.c"
    break;

  case 38: /* selection_statement: IF expression M THEN statement N ELSE M statement  */
#line 316 "Vedaa_Anand_PA4.y"
                                                      {
        if ((yyvsp[-7].expr).type != TYPE_INTEGER)
        {
            reportSemanticError(yylineno, "non-integer condition in if statement");
        }
        if ((yyvsp[-7].expr).truelist != NULL) {
            backPatch((yyvsp[-7].expr).truelist, (yyvsp[-6].quad_index));
        }
        if ((yyvsp[-7].expr).falselist != NULL) {
            backPatch((yyvsp[-7].expr).falselist, (yyvsp[-1].quad_index));
        }
        list *temp = mergeLists((yyvsp[-4].stmt).nextlist, makeList((yyvsp[-3].quad_index)));
        (yyval.stmt).nextlist = mergeLists(temp, (yyvsp[0].stmt).nextlist);
    }
#line 1545 "Vedaa_Anand_PA4.tab.c"
    break;

  case 39: /* selection_statement: IF expression M THEN statement  */
#line 330 "Vedaa_Anand_PA4.y"
                                     {
        if ((yyvsp[-3].expr).type != TYPE_INTEGER)
        {
            reportSemanticError(yylineno, "non-integer condition in if statement");
        }
        if ((yyvsp[-3].expr).truelist != NULL) {
            backPatch((yyvsp[-3].expr).truelist, (yyvsp[-2].quad_index));
        }
        (yyval.stmt).nextlist = mergeLists((yyvsp[-3].expr).falselist, (yyvsp[0].stmt).nextlist);
    }
#line 1560 "Vedaa_Anand_PA4.tab.c"
    break;

  case 40: /* iteration_statement: WHILE M expression M DO statement  */
#line 343 "Vedaa_Anand_PA4.y"
                                      {
        if ((yyvsp[-3].expr).type != TYPE_INTEGER)
        {
            reportSemanticError(yylineno, "non-integer condition in while statement");
        }
        if ((yyvsp[0].stmt).nextlist != NULL) {
            backPatch((yyvsp[0].stmt).nextlist, (yyvsp[-4].quad_index));
        }
        if ((yyvsp[-3].expr).truelist != NULL) {
            backPatch((yyvsp[-3].expr).truelist, (yyvsp[-2].quad_index));
        }
        (yyval.stmt).nextlist = (yyvsp[-3].expr).falselist;
        addQuad(OP_GOTO, NULL, NULL, NULL);
        char buf[20];
        sprintf(buf, "%d", (yyvsp[-4].quad_index));
        if (quadIndex > 0 && quadArray[quadIndex-1] != NULL) {
            quadArray[quadIndex-1]->result = strdup(buf);
        }
    }
#line 1584 "Vedaa_Anand_PA4.tab.c"
    break;

  case 41: /* expression_list: expression  */
#line 365 "Vedaa_Anand_PA4.y"
               {
        ArgList list = makeArgList();
        appendArg(&list, (yyvsp[0].expr).addr, (yyvsp[0].expr).type);
        (yyval.arglist) = list;
    }
#line 1594 "Vedaa_Anand_PA4.tab.c"
    break;

  case 42: /* expression_list: expression_list COMMA expression  */
#line 370 "Vedaa_Anand_PA4.y"
                                       {
        appendArg(&(yyvsp[-2].arglist), (yyvsp[0].expr).addr, (yyvsp[0].expr).type);
        (yyval.arglist) = (yyvsp[-2].arglist);
    }
#line 1603 "Vedaa_Anand_PA4.tab.c"
    break;

  case 44: /* expression_list_opt: %empty  */
#line 378 "Vedaa_Anand_PA4.y"
                  {
        (yyval.arglist) = makeArgList();
    }
#line 1611 "Vedaa_Anand_PA4.tab.c"
    break;

  case 45: /* expression: simple_expression  */
#line 384 "Vedaa_Anand_PA4.y"
                      {
        (yyval.expr) = (yyvsp[0].expr);
        (yyval.expr).type = (yyvsp[0].expr).type;
    }
#line 1620 "Vedaa_Anand_PA4.tab.c"
    break;

  case 46: /* expression: simple_expression LT simple_expression  */
#line 388 "Vedaa_Anand_PA4.y"
                                             {
        ensureComparable((yyvsp[-2].expr).type, (yyvsp[0].expr).type, "comparison", yylineno);
        int idx = quadIndex;
        addQuad(OP_IF_GOTO, (yyvsp[-2].expr).addr, (yyvsp[0].expr).addr, NULL);
        setQuadRelOp(idx, "<");
        (yyval.expr).truelist = makeList(idx);
        (yyval.expr).falselist = makeList(quadIndex);
        addQuad(OP_GOTO, NULL, NULL, NULL);
        (yyval.expr).addr = NULL;
        (yyval.expr).nextlist = NULL;
        (yyval.expr).type = TYPE_INTEGER;
    }
#line 1637 "Vedaa_Anand_PA4.tab.c"
    break;

  case 47: /* expression: simple_expression GT simple_expression  */
#line 400 "Vedaa_Anand_PA4.y"
                                             {
        ensureComparable((yyvsp[-2].expr).type, (yyvsp[0].expr).type, "comparison", yylineno);
        int idx = quadIndex;
        addQuad(OP_IF_GOTO, (yyvsp[-2].expr).addr, (yyvsp[0].expr).addr, NULL);
        setQuadRelOp(idx, ">");
        (yyval.expr).truelist = makeList(idx);
        (yyval.expr).falselist = makeList(quadIndex);
        addQuad(OP_GOTO, NULL, NULL, NULL);
        (yyval.expr).addr = NULL;
        (yyval.expr).nextlist = NULL;
        (yyval.expr).type = TYPE_INTEGER;
    }
#line 1654 "Vedaa_Anand_PA4.tab.c"
    break;

  case 48: /* expression: simple_expression LE simple_expression  */
#line 412 "Vedaa_Anand_PA4.y"
                                             {
        ensureComparable((yyvsp[-2].expr).type, (yyvsp[0].expr).type, "comparison", yylineno);
        int idx = quadIndex;
        addQuad(OP_IF_GOTO, (yyvsp[-2].expr).addr, (yyvsp[0].expr).addr, NULL);
        setQuadRelOp(idx, "<=");
        (yyval.expr).truelist = makeList(idx);
        (yyval.expr).falselist = makeList(quadIndex);
        addQuad(OP_GOTO, NULL, NULL, NULL);
        (yyval.expr).addr = NULL;
        (yyval.expr).nextlist = NULL;
        (yyval.expr).type = TYPE_INTEGER;
    }
#line 1671 "Vedaa_Anand_PA4.tab.c"
    break;

  case 49: /* expression: simple_expression GE simple_expression  */
#line 424 "Vedaa_Anand_PA4.y"
                                             {
        ensureComparable((yyvsp[-2].expr).type, (yyvsp[0].expr).type, "comparison", yylineno);
        int idx = quadIndex;
        addQuad(OP_IF_GOTO, (yyvsp[-2].expr).addr, (yyvsp[0].expr).addr, NULL);
        setQuadRelOp(idx, ">=");
        (yyval.expr).truelist = makeList(idx);
        (yyval.expr).falselist = makeList(quadIndex);
        addQuad(OP_GOTO, NULL, NULL, NULL);
        (yyval.expr).addr = NULL;
        (yyval.expr).nextlist = NULL;
        (yyval.expr).type = TYPE_INTEGER;
    }
#line 1688 "Vedaa_Anand_PA4.tab.c"
    break;

  case 50: /* expression: simple_expression EQ simple_expression  */
#line 436 "Vedaa_Anand_PA4.y"
                                             {
        ensureComparable((yyvsp[-2].expr).type, (yyvsp[0].expr).type, "comparison", yylineno);
        int idx = quadIndex;
        addQuad(OP_IF_GOTO, (yyvsp[-2].expr).addr, (yyvsp[0].expr).addr, NULL);
        setQuadRelOp(idx, "=");
        (yyval.expr).truelist = makeList(idx);
        (yyval.expr).falselist = makeList(quadIndex);
        addQuad(OP_GOTO, NULL, NULL, NULL);
        (yyval.expr).addr = NULL;
        (yyval.expr).nextlist = NULL;
        (yyval.expr).type = TYPE_INTEGER;
    }
#line 1705 "Vedaa_Anand_PA4.tab.c"
    break;

  case 51: /* expression: simple_expression NE simple_expression  */
#line 448 "Vedaa_Anand_PA4.y"
                                             {
        ensureComparable((yyvsp[-2].expr).type, (yyvsp[0].expr).type, "comparison", yylineno);
        int idx = quadIndex;
        addQuad(OP_IF_GOTO, (yyvsp[-2].expr).addr, (yyvsp[0].expr).addr, NULL);
        setQuadRelOp(idx, "<>");
        (yyval.expr).truelist = makeList(idx);
        (yyval.expr).falselist = makeList(quadIndex);
        addQuad(OP_GOTO, NULL, NULL, NULL);
        (yyval.expr).addr = NULL;
        (yyval.expr).nextlist = NULL;
        (yyval.expr).type = TYPE_INTEGER;
    }
#line 1722 "Vedaa_Anand_PA4.tab.c"
    break;

  case 52: /* simple_expression: term  */
#line 463 "Vedaa_Anand_PA4.y"
         {
        (yyval.expr) = (yyvsp[0].expr);
        (yyval.expr).type = (yyvsp[0].expr).type;
    }
#line 1731 "Vedaa_Anand_PA4.tab.c"
    break;

  case 53: /* simple_expression: simple_expression ADDOP term  */
#line 467 "Vedaa_Anand_PA4.y"
                                   {
        ensureNumeric((yyvsp[-2].expr).type, "addition", yylineno);
        ensureNumeric((yyvsp[0].expr).type, "addition", yylineno);
        symbol *temp = genTemp(TYPE_INTEGER);
        (yyval.expr).addr = temp ? temp->name : NULL;
        addQuad(OP_ADD, (yyvsp[-2].expr).addr, (yyvsp[0].expr).addr, (yyval.expr).addr);
        (yyval.expr).truelist = NULL;
        (yyval.expr).falselist = NULL;
        (yyval.expr).nextlist = NULL;
        (yyval.expr).type = TYPE_INTEGER;
    }
#line 1747 "Vedaa_Anand_PA4.tab.c"
    break;

  case 54: /* simple_expression: simple_expression SUBOP term  */
#line 478 "Vedaa_Anand_PA4.y"
                                   {
        ensureNumeric((yyvsp[-2].expr).type, "subtraction", yylineno);
        ensureNumeric((yyvsp[0].expr).type, "subtraction", yylineno);
        symbol *temp = genTemp(TYPE_INTEGER);
        (yyval.expr).addr = temp ? temp->name : NULL;
        addQuad(OP_SUB, (yyvsp[-2].expr).addr, (yyvsp[0].expr).addr, (yyval.expr).addr);
        (yyval.expr).truelist = NULL;
        (yyval.expr).falselist = NULL;
        (yyval.expr).nextlist = NULL;
        (yyval.expr).type = TYPE_INTEGER;
    }
#line 1763 "Vedaa_Anand_PA4.tab.c"
    break;

  case 55: /* term: factor  */
#line 492 "Vedaa_Anand_PA4.y"
           {
        (yyval.expr) = (yyvsp[0].expr);
        (yyval.expr).type = (yyvsp[0].expr).type;
    }
#line 1772 "Vedaa_Anand_PA4.tab.c"
    break;

  case 56: /* term: term MULOP factor  */
#line 496 "Vedaa_Anand_PA4.y"
                        {
        ensureNumeric((yyvsp[-2].expr).type, "multiplication", yylineno);
        ensureNumeric((yyvsp[0].expr).type, "multiplication", yylineno);
        symbol *temp = genTemp(TYPE_INTEGER);
        (yyval.expr).addr = temp ? temp->name : NULL;
        addQuad(OP_MUL, (yyvsp[-2].expr).addr, (yyvsp[0].expr).addr, (yyval.expr).addr);
        (yyval.expr).truelist = NULL;
        (yyval.expr).falselist = NULL;
        (yyval.expr).nextlist = NULL;
        (yyval.expr).type = TYPE_INTEGER;
    }
#line 1788 "Vedaa_Anand_PA4.tab.c"
    break;

  case 57: /* term: term DIVOP factor  */
#line 507 "Vedaa_Anand_PA4.y"
                        {
        ensureNumeric((yyvsp[-2].expr).type, "division", yylineno);
        ensureNumeric((yyvsp[0].expr).type, "division", yylineno);
        symbol *temp = genTemp(TYPE_INTEGER);
        (yyval.expr).addr = temp ? temp->name : NULL;
        addQuad(OP_DIV, (yyvsp[-2].expr).addr, (yyvsp[0].expr).addr, (yyval.expr).addr);
        (yyval.expr).truelist = NULL;
        (yyval.expr).falselist = NULL;
        (yyval.expr).nextlist = NULL;
        (yyval.expr).type = TYPE_INTEGER;
    }
#line 1804 "Vedaa_Anand_PA4.tab.c"
    break;

  case 58: /* factor: ID  */
#line 521 "Vedaa_Anand_PA4.y"
       {
        symbol *sym = lookupSymbolRecursive(currentST, (yyvsp[0].str));
        if (sym == NULL)
        {
            reportSemanticError(yylineno, "undeclared identifier '%s'", (yyvsp[0].str));
            (yyval.expr).addr = (yyvsp[0].str);
            (yyval.expr).type = TYPE_VOID;
        }
        else
        {
            (yyval.expr).addr = (yyvsp[0].str);
            (yyval.expr).type = sym->type;
        }
        (yyval.expr).truelist = NULL;
        (yyval.expr).falselist = NULL;
        (yyval.expr).nextlist = NULL;
    }
#line 1826 "Vedaa_Anand_PA4.tab.c"
    break;

  case 59: /* factor: NUM  */
#line 538 "Vedaa_Anand_PA4.y"
          {
        (yyval.expr).addr = (yyvsp[0].str);
        (yyval.expr).type = TYPE_INTEGER;
        (yyval.expr).truelist = NULL;
        (yyval.expr).falselist = NULL;
        (yyval.expr).nextlist = NULL;
    }
#line 1838 "Vedaa_Anand_PA4.tab.c"
    break;

  case 60: /* factor: STR  */
#line 545 "Vedaa_Anand_PA4.y"
          {
        (yyval.expr).addr = (yyvsp[0].str);
        (yyval.expr).type = TYPE_STRING;
        (yyval.expr).truelist = NULL;
        (yyval.expr).falselist = NULL;
        (yyval.expr).nextlist = NULL;
    }
#line 1850 "Vedaa_Anand_PA4.tab.c"
    break;

  case 61: /* factor: LPAREN expression RPAREN  */
#line 552 "Vedaa_Anand_PA4.y"
                               {
        (yyval.expr) = (yyvsp[-1].expr);
    }
#line 1858 "Vedaa_Anand_PA4.tab.c"
    break;

  case 62: /* factor: ID LPAREN expression_list_opt RPAREN  */
#line 555 "Vedaa_Anand_PA4.y"
                                           {
        ArgList args = (yyvsp[-1].arglist);
        symbol *funcSym = lookupSymbolRecursive(currentST, (yyvsp[-3].str));
        if (funcSym == NULL || funcSym->type != TYPE_FUNCTION)
        {
            reportSemanticError(yylineno, "call to undeclared function '%s'", (yyvsp[-3].str));
            (yyval.expr).addr = NULL;
            (yyval.expr).type = TYPE_VOID;
        }
        else
        {
            if (funcSym->paramCount != (int)args.count)
            {
                reportSemanticError(yylineno, "function '%s' expects %d arguments but %zu provided", (yyvsp[-3].str), funcSym->paramCount, args.count);
            }

            symbolTable *paramTable = funcSym->nestedTable;
            for (size_t i = 0; i < args.count; ++i)
            {
                symbol *paramSym = findParameterByIndex(paramTable, (int)i);
                if (paramSym && paramSym->type != args.types[i])
                {
                    reportSemanticError(yylineno, "argument %zu to '%s' has incompatible type", i + 1, (yyvsp[-3].str));
                }
            }

            for (int i = (int)args.count - 1; i >= 0; --i)
            {
                addQuad(OP_PARAM, args.addrs[i], NULL, NULL);
            }

            symbol *temp = genTemp(funcSym->returnType);
            (yyval.expr).addr = temp ? temp->name : NULL;
            (yyval.expr).type = funcSym->returnType;
            addQuad(OP_CALL, (yyvsp[-3].str), NULL, (yyval.expr).addr);
        }
        freeArgList(&args);
        (yyval.expr).truelist = NULL;
        (yyval.expr).falselist = NULL;
        (yyval.expr).nextlist = NULL;
    }
#line 1904 "Vedaa_Anand_PA4.tab.c"
    break;


#line 1908 "Vedaa_Anand_PA4.tab.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      yyerror (YY_("syntax error"));
    }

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
                      yytoken, &yylval);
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
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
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
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 598 "Vedaa_Anand_PA4.y"


void yyerror(const char *s) {
    fprintf(stderr, "Error: %s at line %d\n", s, yylineno);
}

char *newLabel() {
    char *label = (char*)malloc(20);
    sprintf(label, "L%d", labelCount++);
    return label;
}

static IdList makeIdList(void)
{
    IdList list;
    list.names = NULL;
    list.lines = NULL;
    list.count = 0;
    list.capacity = 0;
    return list;
}

static void appendId(IdList *list, const char *name, int line)
{
    if (list->capacity == list->count)
    {
        size_t newCap = list->capacity == 0 ? 4 : list->capacity * 2;
        list->names = (char **)realloc(list->names, newCap * sizeof(char *));
        list->lines = (int *)realloc(list->lines, newCap * sizeof(int));
        list->capacity = newCap;
    }

    list->names[list->count] = strdup(name);
    list->lines[list->count] = line;
    list->count++;
}

static void freeIdList(IdList *list)
{
    for (size_t i = 0; i < list->count; ++i)
    {
        free(list->names[i]);
    }
    free(list->names);
    free(list->lines);
    list->names = NULL;
    list->lines = NULL;
    list->count = 0;
    list->capacity = 0;
}

static void declareIdentifierList(IdList *list, DataType dtype)
{
    for (size_t i = 0; i < list->count; ++i)
    {
        insertSymbol(currentST, list->names[i], dtype, list->lines[i]);
    }
}

static void declareParameterList(IdList *list, DataType dtype)
{
    symbolTable *paramTable = (currentFunctionSymbol && currentFunctionSymbol->nestedTable)
                                  ? currentFunctionSymbol->nestedTable
                                  : currentST;

    for (size_t i = 0; i < list->count; ++i)
    {
        symbol *paramSym = insertSymbol(paramTable, list->names[i], dtype, list->lines[i]);
        if (paramSym)
        {
            paramSym->isParam = 1;
            paramSym->paramIndex = currentParamIndex++;
            if (paramSym->owner)
            {
                paramSym->owner->currentOffset -= paramSym->size;
            }
            paramSym->offset = 16 + (paramSym->paramIndex * 8);
        }
    }

    if (currentFunctionSymbol)
    {
        currentFunctionSymbol->paramCount += (int)list->count;
    }
}

static ArgList makeArgList(void)
{
    ArgList list;
    list.addrs = NULL;
    list.types = NULL;
    list.count = 0;
    list.capacity = 0;
    return list;
}

static void appendArg(ArgList *list, const char *addr, DataType type)
{
    if (list->capacity == list->count)
    {
        size_t newCap = list->capacity == 0 ? 4 : list->capacity * 2;
        list->addrs = (char **)realloc(list->addrs, newCap * sizeof(char *));
        list->types = (DataType *)realloc(list->types, newCap * sizeof(DataType));
        list->capacity = newCap;
    }

    list->addrs[list->count] = addr ? strdup(addr) : NULL;
    list->types[list->count] = type;
    list->count++;
}

static void freeArgList(ArgList *list)
{
    for (size_t i = 0; i < list->count; ++i)
    {
        free(list->addrs[i]);
    }
    free(list->addrs);
    free(list->types);
    list->addrs = NULL;
    list->types = NULL;
    list->count = 0;
    list->capacity = 0;
}

static symbol *findParameterByIndex(symbolTable *st, int index)
{
    if (st == NULL)
    {
        return NULL;
    }

    symbol *curr = st->head;
    while (curr != NULL)
    {
        if (curr->isParam && curr->paramIndex == index)
        {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

static void ensureNumeric(DataType type, const char *context, int line)
{
    if (type != TYPE_INTEGER)
    {
        reportSemanticError(line, "%s requires integer operands", context);
    }
}

static void ensureComparable(DataType left, DataType right, const char *context, int line)
{
    if (left != right)
    {
        reportSemanticError(line, "%s requires operands of the same type", context);
        return;
    }

    if (left != TYPE_INTEGER)
    {
        reportSemanticError(line, "%s currently supports only integer operands", context);
    }
}
