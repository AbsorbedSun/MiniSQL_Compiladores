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
#line 1 "sql.y"

/* sql.y  --  MiniSQL: gramatica + generacion de codigo + analizador lexico.
 *
 * Mismo esquema que hoc6.y:
 *   1) yyparse() reconoce UNA sentencia terminada en ';'
 *   2) mientras la reconoce, las acciones GENERAN CODIGO para la maquina
 *      de pila (arreglo prog[]), llamando a code()
 *   3) al llegar al ';' se devuelve 1 y run() EJECUTA ese codigo
 */
#include "sql.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <setjmp.h>
#include <unistd.h>

#define code2(c1,c2)        code(c1); code(c2)
#define code3(c1,c2,c3)     code(c1); code(c2); code(c3)
#define code4(c1,c2,c3,c4)  code(c1); code(c2); code(c3); code(c4)

int  yylex(void);
void yyerror(char *s);
void init(void);
void nueva_sentencia(void);
extern int lexerr, hubo_error;   /* banderas de error (se definen abajo) */

#line 99 "y.tab.c"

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

/* Use api.header.include to #include this header
   instead of duplicating it here.  */
#ifndef YY_YY_Y_TAB_H_INCLUDED
# define YY_YY_Y_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    NUMBER = 258,                  /* NUMBER  */
    STRING = 259,                  /* STRING  */
    IDENT = 260,                   /* IDENT  */
    TABNAME = 261,                 /* TABNAME  */
    CREATE = 262,                  /* CREATE  */
    TABLE = 263,                   /* TABLE  */
    DROP = 264,                    /* DROP  */
    INSERT = 265,                  /* INSERT  */
    INTO = 266,                    /* INTO  */
    VALUES = 267,                  /* VALUES  */
    SELECT = 268,                  /* SELECT  */
    FROM = 269,                    /* FROM  */
    WHERE = 270,                   /* WHERE  */
    UPDATE = 271,                  /* UPDATE  */
    SET = 272,                     /* SET  */
    DELETE = 273,                  /* DELETE  */
    SHOW = 274,                    /* SHOW  */
    TABLES = 275,                  /* TABLES  */
    DESCRIBE = 276,                /* DESCRIBE  */
    TRACE = 277,                   /* TRACE  */
    ON = 278,                      /* ON  */
    OFF = 279,                     /* OFF  */
    TK_INT = 280,                  /* TK_INT  */
    TK_FLOAT = 281,                /* TK_FLOAT  */
    TK_TEXT = 282,                 /* TK_TEXT  */
    NULO = 283,                    /* NULO  */
    IS = 284,                      /* IS  */
    ORDER = 285,                   /* ORDER  */
    BY = 286,                      /* BY  */
    ASC = 287,                     /* ASC  */
    DESC = 288,                    /* DESC  */
    COUNT = 289,                   /* COUNT  */
    SAVE = 290,                    /* SAVE  */
    LOAD = 291,                    /* LOAD  */
    OR = 292,                      /* OR  */
    AND = 293,                     /* AND  */
    NOT = 294,                     /* NOT  */
    EQ = 295,                      /* EQ  */
    NE = 296,                      /* NE  */
    LT = 297,                      /* LT  */
    LE = 298,                      /* LE  */
    GT = 299,                      /* GT  */
    GE = 300,                      /* GE  */
    UNARYMINUS = 301               /* UNARYMINUS  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif
/* Token kinds.  */
#define YYEMPTY -2
#define YYEOF 0
#define YYerror 256
#define YYUNDEF 257
#define NUMBER 258
#define STRING 259
#define IDENT 260
#define TABNAME 261
#define CREATE 262
#define TABLE 263
#define DROP 264
#define INSERT 265
#define INTO 266
#define VALUES 267
#define SELECT 268
#define FROM 269
#define WHERE 270
#define UPDATE 271
#define SET 272
#define DELETE 273
#define SHOW 274
#define TABLES 275
#define DESCRIBE 276
#define TRACE 277
#define ON 278
#define OFF 279
#define TK_INT 280
#define TK_FLOAT 281
#define TK_TEXT 282
#define NULO 283
#define IS 284
#define ORDER 285
#define BY 286
#define ASC 287
#define DESC 288
#define COUNT 289
#define SAVE 290
#define LOAD 291
#define OR 292
#define AND 293
#define NOT 294
#define EQ 295
#define NE 296
#define LT 297
#define LE 298
#define GT 299
#define GE 300
#define UNARYMINUS 301

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 29 "sql.y"

    Symbol *sym;        /* apuntador a la tabla de simbolos        */
    Inst   *inst;       /* direccion de una instruccion de maquina */
    int     n;          /* contadores y tipos de columna           */
    struct Orden ord;   /* resultado de ORDER BY                   */

#line 251 "y.tab.c"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_Y_TAB_H_INCLUDED  */
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_NUMBER = 3,                     /* NUMBER  */
  YYSYMBOL_STRING = 4,                     /* STRING  */
  YYSYMBOL_IDENT = 5,                      /* IDENT  */
  YYSYMBOL_TABNAME = 6,                    /* TABNAME  */
  YYSYMBOL_CREATE = 7,                     /* CREATE  */
  YYSYMBOL_TABLE = 8,                      /* TABLE  */
  YYSYMBOL_DROP = 9,                       /* DROP  */
  YYSYMBOL_INSERT = 10,                    /* INSERT  */
  YYSYMBOL_INTO = 11,                      /* INTO  */
  YYSYMBOL_VALUES = 12,                    /* VALUES  */
  YYSYMBOL_SELECT = 13,                    /* SELECT  */
  YYSYMBOL_FROM = 14,                      /* FROM  */
  YYSYMBOL_WHERE = 15,                     /* WHERE  */
  YYSYMBOL_UPDATE = 16,                    /* UPDATE  */
  YYSYMBOL_SET = 17,                       /* SET  */
  YYSYMBOL_DELETE = 18,                    /* DELETE  */
  YYSYMBOL_SHOW = 19,                      /* SHOW  */
  YYSYMBOL_TABLES = 20,                    /* TABLES  */
  YYSYMBOL_DESCRIBE = 21,                  /* DESCRIBE  */
  YYSYMBOL_TRACE = 22,                     /* TRACE  */
  YYSYMBOL_ON = 23,                        /* ON  */
  YYSYMBOL_OFF = 24,                       /* OFF  */
  YYSYMBOL_TK_INT = 25,                    /* TK_INT  */
  YYSYMBOL_TK_FLOAT = 26,                  /* TK_FLOAT  */
  YYSYMBOL_TK_TEXT = 27,                   /* TK_TEXT  */
  YYSYMBOL_NULO = 28,                      /* NULO  */
  YYSYMBOL_IS = 29,                        /* IS  */
  YYSYMBOL_ORDER = 30,                     /* ORDER  */
  YYSYMBOL_BY = 31,                        /* BY  */
  YYSYMBOL_ASC = 32,                       /* ASC  */
  YYSYMBOL_DESC = 33,                      /* DESC  */
  YYSYMBOL_COUNT = 34,                     /* COUNT  */
  YYSYMBOL_SAVE = 35,                      /* SAVE  */
  YYSYMBOL_LOAD = 36,                      /* LOAD  */
  YYSYMBOL_OR = 37,                        /* OR  */
  YYSYMBOL_AND = 38,                       /* AND  */
  YYSYMBOL_NOT = 39,                       /* NOT  */
  YYSYMBOL_EQ = 40,                        /* EQ  */
  YYSYMBOL_NE = 41,                        /* NE  */
  YYSYMBOL_LT = 42,                        /* LT  */
  YYSYMBOL_LE = 43,                        /* LE  */
  YYSYMBOL_GT = 44,                        /* GT  */
  YYSYMBOL_GE = 45,                        /* GE  */
  YYSYMBOL_46_ = 46,                       /* '+'  */
  YYSYMBOL_47_ = 47,                       /* '-'  */
  YYSYMBOL_48_ = 48,                       /* '*'  */
  YYSYMBOL_49_ = 49,                       /* '/'  */
  YYSYMBOL_UNARYMINUS = 50,                /* UNARYMINUS  */
  YYSYMBOL_51_ = 51,                       /* ';'  */
  YYSYMBOL_52_ = 52,                       /* '('  */
  YYSYMBOL_53_ = 53,                       /* ')'  */
  YYSYMBOL_54_ = 54,                       /* ','  */
  YYSYMBOL_YYACCEPT = 55,                  /* $accept  */
  YYSYMBOL_list = 56,                      /* list  */
  YYSYMBOL_stmt = 57,                      /* stmt  */
  YYSYMBOL_create = 58,                    /* create  */
  YYSYMBOL_coldefs = 59,                   /* coldefs  */
  YYSYMBOL_coldef = 60,                    /* coldef  */
  YYSYMBOL_tipo = 61,                      /* tipo  */
  YYSYMBOL_drop = 62,                      /* drop  */
  YYSYMBOL_insert = 63,                    /* insert  */
  YYSYMBOL_idlist = 64,                    /* idlist  */
  YYSYMBOL_exprlist = 65,                  /* exprlist  */
  YYSYMBOL_select = 66,                    /* select  */
  YYSYMBOL_selhead = 67,                   /* selhead  */
  YYSYMBOL_selcols = 68,                   /* selcols  */
  YYSYMBOL_collist = 69,                   /* collist  */
  YYSYMBOL_order_opt = 70,                 /* order_opt  */
  YYSYMBOL_dir = 71,                       /* dir  */
  YYSYMBOL_update = 72,                    /* update  */
  YYSYMBOL_73_1 = 73,                      /* @1  */
  YYSYMBOL_74_2 = 74,                      /* $@2  */
  YYSYMBOL_asiglist = 75,                  /* asiglist  */
  YYSYMBOL_asig = 76,                      /* asig  */
  YYSYMBOL_delete = 77,                    /* delete  */
  YYSYMBOL_78_3 = 78,                      /* @3  */
  YYSYMBOL_show = 79,                      /* show  */
  YYSYMBOL_describe = 80,                  /* describe  */
  YYSYMBOL_trace = 81,                     /* trace  */
  YYSYMBOL_save = 82,                      /* save  */
  YYSYMBOL_load = 83,                      /* load  */
  YYSYMBOL_where_opt = 84,                 /* where_opt  */
  YYSYMBOL_ident = 85,                     /* ident  */
  YYSYMBOL_expr = 86                       /* expr  */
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
typedef yytype_uint8 yy_state_t;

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
#define YYFINAL  2
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   213

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  55
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  32
/* YYNRULES -- Number of rules.  */
#define YYNRULES  81
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  150

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   301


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
      52,    53,    48,    46,    54,    47,     2,    49,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,    51,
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
      45,    50
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_uint8 yyrline[] =
{
       0,    59,    59,    60,    61,    62,    66,    66,    66,    66,
      66,    66,    67,    67,    67,    67,    67,    71,    74,    75,
      77,    80,    81,    82,    86,    90,    92,    95,    96,    98,
      99,   107,   114,   119,   120,   121,   123,   124,   126,   127,
     129,   130,   131,   137,   140,   136,   147,   148,   150,   156,
     155,   165,   167,   169,   170,   174,   176,   180,   181,   187,
     187,   189,   190,   191,   192,   193,   194,   195,   196,   197,
     198,   199,   200,   201,   202,   203,   204,   205,   206,   207,
     208,   209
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
  "\"end of file\"", "error", "\"invalid token\"", "NUMBER", "STRING",
  "IDENT", "TABNAME", "CREATE", "TABLE", "DROP", "INSERT", "INTO",
  "VALUES", "SELECT", "FROM", "WHERE", "UPDATE", "SET", "DELETE", "SHOW",
  "TABLES", "DESCRIBE", "TRACE", "ON", "OFF", "TK_INT", "TK_FLOAT",
  "TK_TEXT", "NULO", "IS", "ORDER", "BY", "ASC", "DESC", "COUNT", "SAVE",
  "LOAD", "OR", "AND", "NOT", "EQ", "NE", "LT", "LE", "GT", "GE", "'+'",
  "'-'", "'*'", "'/'", "UNARYMINUS", "';'", "'('", "')'", "','", "$accept",
  "list", "stmt", "create", "coldefs", "coldef", "tipo", "drop", "insert",
  "idlist", "exprlist", "select", "selhead", "selcols", "collist",
  "order_opt", "dir", "update", "@1", "$@2", "asiglist", "asig", "delete",
  "@3", "show", "describe", "trace", "save", "load", "where_opt", "ident",
  "expr", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-75)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  ((Yyn) == YYTABLE_NINF)

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     -75,    56,   -75,   -29,    44,    45,    43,    25,     0,    41,
      40,     0,   -11,    57,    63,   -75,    19,   -75,   -75,   -75,
     -75,    61,   -75,   -75,   -75,   -75,   -75,   -75,   -75,   -75,
       0,     0,     0,   -75,   -75,    27,   -75,    66,    17,   -75,
      68,     0,   -75,   -75,   -75,   -75,   -75,   -75,   -75,    78,
      58,    37,   -75,    -5,    42,     0,     0,   -75,   -75,   -75,
     -75,   -75,    78,    78,    78,   -75,   112,    62,   -75,     0,
      46,     0,    47,   -75,   -75,     0,    61,   143,   -75,    91,
     -20,    78,    78,    78,    78,    78,    78,    78,    78,    78,
      78,    78,    78,     0,   -39,   -75,   -16,    78,   -33,   -75,
     -75,    48,   -75,    55,   -75,   -75,   -75,    69,   133,   143,
     164,   164,   164,   164,   164,   164,   -22,   -22,   -75,   -75,
      -4,   -75,     0,   -75,   -75,   -75,   -75,   -21,   112,    84,
       0,     0,    61,    78,   -75,   -75,   -75,   -75,   -75,   -75,
      78,    49,   -75,   -75,   -75,   112,   112,    78,    -3,   -75
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       2,     0,     1,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     3,     0,     6,     7,     8,
       9,    57,    10,    11,    12,    13,    14,    15,    16,     5,
       0,     0,     0,    59,    60,     0,    33,     0,    35,    36,
       0,     0,    51,    52,    53,    54,    55,    56,     4,     0,
      38,     0,    24,     0,     0,     0,     0,    43,    49,    61,
      62,    63,     0,     0,     0,    64,    58,     0,    31,     0,
       0,     0,     0,    32,    37,     0,    57,    79,    70,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    18,     0,     0,     0,    27,
      34,    44,    46,     0,    50,    65,    80,     0,    78,    77,
      75,    76,    73,    74,    71,    72,    66,    67,    68,    69,
      40,    17,     0,    21,    22,    23,    20,     0,    29,     0,
       0,     0,    57,     0,    81,    41,    42,    39,    19,    25,
       0,     0,    28,    47,    45,    48,    30,     0,     0,    26
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -75,   -75,   -75,   -75,   -75,   -23,   -75,   -75,   -75,   -75,
     -44,   -75,   -75,   -75,   -75,   -75,   -75,   -75,   -75,   -75,
     -75,   -27,   -75,   -75,   -75,   -75,   -75,   -75,   -75,   -74,
      -7,   -46
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     1,    16,    17,    94,    95,   126,    18,    19,    98,
     127,    20,    21,    37,    38,    68,   137,    22,    75,   132,
     101,   102,    23,    76,    24,    25,    26,    27,    28,    50,
      65,   128
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      39,    40,   104,    66,    43,    33,    34,    70,   106,   123,
     124,   125,    44,    45,   121,   122,    77,    78,    79,   107,
     129,   130,    29,    51,    52,    53,    91,    92,   135,   136,
      33,    34,   139,   140,    58,   108,   109,   110,   111,   112,
     113,   114,   115,   116,   117,   118,   119,    71,    73,    74,
     149,   140,    30,    31,    32,    41,     2,     3,   144,    35,
      42,    46,    96,     4,    99,     5,     6,    47,   103,     7,
      48,    56,     8,    36,     9,    10,    49,    11,    12,    54,
      55,    59,    60,    33,    34,    57,   120,   145,    67,    69,
      72,    13,    14,    93,   146,   133,   141,   134,    97,   138,
     100,   147,   131,   148,   143,     0,    61,    15,     0,     0,
       0,     0,     0,     0,     0,    96,     0,    62,     0,     0,
      80,     0,     0,   142,   103,    63,     0,     0,    81,    82,
      64,    83,    84,    85,    86,    87,    88,    89,    90,    91,
      92,    80,     0,     0,   105,     0,     0,     0,     0,    81,
      82,     0,    83,    84,    85,    86,    87,    88,    89,    90,
      91,    92,    80,     0,     0,     0,     0,     0,     0,     0,
       0,    82,    80,    83,    84,    85,    86,    87,    88,    89,
      90,    91,    92,    83,    84,    85,    86,    87,    88,    89,
      90,    91,    92,    -1,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    -1,    -1,    -1,    -1,    -1,    -1,
      89,    90,    91,    92
};

static const yytype_int16 yycheck[] =
{
       7,     8,    76,    49,    11,     5,     6,    12,    28,    25,
      26,    27,    23,    24,    53,    54,    62,    63,    64,    39,
      53,    54,    51,    30,    31,    32,    48,    49,    32,    33,
       5,     6,    53,    54,    41,    81,    82,    83,    84,    85,
      86,    87,    88,    89,    90,    91,    92,    52,    55,    56,
      53,    54,     8,     8,    11,    14,     0,     1,   132,    34,
      20,     4,    69,     7,    71,     9,    10,     4,    75,    13,
      51,    54,    16,    48,    18,    19,    15,    21,    22,    52,
      14,     3,     4,     5,     6,    17,    93,   133,    30,    52,
      48,    35,    36,    31,   140,    40,    12,    28,    52,   122,
      53,    52,    54,   147,   131,    -1,    28,    51,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   122,    -1,    39,    -1,    -1,
      29,    -1,    -1,   130,   131,    47,    -1,    -1,    37,    38,
      52,    40,    41,    42,    43,    44,    45,    46,    47,    48,
      49,    29,    -1,    -1,    53,    -1,    -1,    -1,    -1,    37,
      38,    -1,    40,    41,    42,    43,    44,    45,    46,    47,
      48,    49,    29,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    38,    29,    40,    41,    42,    43,    44,    45,    46,
      47,    48,    49,    40,    41,    42,    43,    44,    45,    46,
      47,    48,    49,    29,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    40,    41,    42,    43,    44,    45,
      46,    47,    48,    49
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    56,     0,     1,     7,     9,    10,    13,    16,    18,
      19,    21,    22,    35,    36,    51,    57,    58,    62,    63,
      66,    67,    72,    77,    79,    80,    81,    82,    83,    51,
       8,     8,    11,     5,     6,    34,    48,    68,    69,    85,
      85,    14,    20,    85,    23,    24,     4,     4,    51,    15,
      84,    85,    85,    85,    52,    14,    54,    17,    85,     3,
       4,    28,    39,    47,    52,    85,    86,    30,    70,    52,
      12,    52,    48,    85,    85,    73,    78,    86,    86,    86,
      29,    37,    38,    40,    41,    42,    43,    44,    45,    46,
      47,    48,    49,    31,    59,    60,    85,    52,    64,    85,
      53,    75,    76,    85,    84,    53,    28,    39,    86,    86,
      86,    86,    86,    86,    86,    86,    86,    86,    86,    86,
      85,    53,    54,    25,    26,    27,    61,    65,    86,    53,
      54,    54,    74,    40,    28,    32,    33,    71,    60,    53,
      54,    12,    85,    76,    84,    86,    86,    52,    65,    53
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    55,    56,    56,    56,    56,    57,    57,    57,    57,
      57,    57,    57,    57,    57,    57,    57,    58,    59,    59,
      60,    61,    61,    61,    62,    63,    63,    64,    64,    65,
      65,    66,    67,    68,    68,    68,    69,    69,    70,    70,
      71,    71,    71,    73,    74,    72,    75,    75,    76,    78,
      77,    79,    80,    81,    81,    82,    83,    84,    84,    85,
      85,    86,    86,    86,    86,    86,    86,    86,    86,    86,
      86,    86,    86,    86,    86,    86,    86,    86,    86,    86,
      86,    86
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     0,     2,     3,     3,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     6,     1,     3,
       2,     1,     1,     1,     3,     7,    10,     1,     3,     1,
       3,     3,     4,     1,     4,     1,     1,     3,     0,     4,
       0,     1,     1,     0,     0,     7,     1,     3,     3,     0,
       5,     2,     2,     2,     2,     2,     2,     0,     2,     1,
       1,     1,     1,     1,     1,     3,     3,     3,     3,     3,
       2,     3,     3,     3,     3,     3,     3,     3,     3,     2,
       3,     4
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
  case 4: /* list: list stmt ';'  */
#line 61 "sql.y"
                          { code(STOP); return 1; }
#line 1431 "y.tab.c"
    break;

  case 5: /* list: list error ';'  */
#line 62 "sql.y"
                          { yyerrok; initcode(); lexerr = 0; hubo_error = 0;
                            nueva_sentencia(); }
#line 1438 "y.tab.c"
    break;

  case 17: /* create: CREATE TABLE ident '(' coldefs ')'  */
#line 72 "sql.y"
              { code3(createcode, (Inst)(yyvsp[-3].sym), ARGI((yyvsp[-1].n))); }
#line 1444 "y.tab.c"
    break;

  case 18: /* coldefs: coldef  */
#line 74 "sql.y"
                              { (yyval.n) = 1; }
#line 1450 "y.tab.c"
    break;

  case 19: /* coldefs: coldefs ',' coldef  */
#line 75 "sql.y"
                              { (yyval.n) = (yyvsp[-2].n) + 1; }
#line 1456 "y.tab.c"
    break;

  case 20: /* coldef: ident tipo  */
#line 78 "sql.y"
              { code2(namepush, (Inst)(yyvsp[-1].sym)); code2(typepush, ARGI((yyvsp[0].n))); }
#line 1462 "y.tab.c"
    break;

  case 21: /* tipo: TK_INT  */
#line 80 "sql.y"
                   { (yyval.n) = C_INT; }
#line 1468 "y.tab.c"
    break;

  case 22: /* tipo: TK_FLOAT  */
#line 81 "sql.y"
                   { (yyval.n) = C_FLOAT; }
#line 1474 "y.tab.c"
    break;

  case 23: /* tipo: TK_TEXT  */
#line 82 "sql.y"
                   { (yyval.n) = C_TEXT; }
#line 1480 "y.tab.c"
    break;

  case 24: /* drop: DROP TABLE ident  */
#line 86 "sql.y"
                             { code2(dropcode, (Inst)(yyvsp[0].sym)); }
#line 1486 "y.tab.c"
    break;

  case 25: /* insert: INSERT INTO ident VALUES '(' exprlist ')'  */
#line 91 "sql.y"
              { code4(insertcode, (Inst)(yyvsp[-4].sym), ARGI(0), ARGI((yyvsp[-1].n))); }
#line 1492 "y.tab.c"
    break;

  case 26: /* insert: INSERT INTO ident '(' idlist ')' VALUES '(' exprlist ')'  */
#line 93 "sql.y"
              { code4(insertcode, (Inst)(yyvsp[-7].sym), ARGI((yyvsp[-5].n)), ARGI((yyvsp[-1].n))); }
#line 1498 "y.tab.c"
    break;

  case 27: /* idlist: ident  */
#line 95 "sql.y"
                              { code2(namepush, (Inst)(yyvsp[0].sym)); (yyval.n) = 1; }
#line 1504 "y.tab.c"
    break;

  case 28: /* idlist: idlist ',' ident  */
#line 96 "sql.y"
                              { code2(namepush, (Inst)(yyvsp[0].sym)); (yyval.n) = (yyvsp[-2].n) + 1; }
#line 1510 "y.tab.c"
    break;

  case 29: /* exprlist: expr  */
#line 98 "sql.y"
                              { (yyval.n) = 1; }
#line 1516 "y.tab.c"
    break;

  case 30: /* exprlist: exprlist ',' expr  */
#line 99 "sql.y"
                              { (yyval.n) = (yyvsp[-2].n) + 1; }
#line 1522 "y.tab.c"
    break;

  case 31: /* select: selhead where_opt order_opt  */
#line 108 "sql.y"
              { Inst *h = (yyvsp[-2].inst);
                h[1] = (Inst)(yyvsp[-1].inst);          /* codigo de la condicion   */
                h[2] = (Inst)progp;       /* siguiente sentencia      */
                h[5] = (Inst)(yyvsp[0].ord).col;
                h[6] = ARGI((yyvsp[0].ord).desc); }
#line 1532 "y.tab.c"
    break;

  case 32: /* selhead: SELECT selcols FROM ident  */
#line 115 "sql.y"
              { (yyval.inst) = code(selectcode);
                code4(STOP, STOP, (Inst)(yyvsp[0].sym), ARGI((yyvsp[-2].n)));
                code2(STOP, ARGI(0)); }
#line 1540 "y.tab.c"
    break;

  case 33: /* selcols: '*'  */
#line 119 "sql.y"
                              { (yyval.n) = 0; }
#line 1546 "y.tab.c"
    break;

  case 34: /* selcols: COUNT '(' '*' ')'  */
#line 120 "sql.y"
                              { (yyval.n) = -1; }
#line 1552 "y.tab.c"
    break;

  case 36: /* collist: ident  */
#line 123 "sql.y"
                              { code2(namepush, (Inst)(yyvsp[0].sym)); (yyval.n) = 1; }
#line 1558 "y.tab.c"
    break;

  case 37: /* collist: collist ',' ident  */
#line 124 "sql.y"
                              { code2(namepush, (Inst)(yyvsp[0].sym)); (yyval.n) = (yyvsp[-2].n) + 1; }
#line 1564 "y.tab.c"
    break;

  case 38: /* order_opt: %empty  */
#line 126 "sql.y"
                              { (yyval.ord).col = 0; (yyval.ord).desc = 0; }
#line 1570 "y.tab.c"
    break;

  case 39: /* order_opt: ORDER BY ident dir  */
#line 127 "sql.y"
                              { (yyval.ord).col = (yyvsp[-1].sym); (yyval.ord).desc = (yyvsp[0].n); }
#line 1576 "y.tab.c"
    break;

  case 40: /* dir: %empty  */
#line 129 "sql.y"
                              { (yyval.n) = 0; }
#line 1582 "y.tab.c"
    break;

  case 41: /* dir: ASC  */
#line 130 "sql.y"
                              { (yyval.n) = 0; }
#line 1588 "y.tab.c"
    break;

  case 42: /* dir: DESC  */
#line 131 "sql.y"
                              { (yyval.n) = 1; }
#line 1594 "y.tab.c"
    break;

  case 43: /* @1: %empty  */
#line 137 "sql.y"
              { (yyval.inst) = code(updatecode);
                code4(STOP, STOP, STOP, (Inst)(yyvsp[-1].sym)); }
#line 1601 "y.tab.c"
    break;

  case 44: /* $@2: %empty  */
#line 140 "sql.y"
              { code2(setcols, ARGI((yyvsp[0].n))); code(STOP); }
#line 1607 "y.tab.c"
    break;

  case 45: /* update: UPDATE ident SET @1 asiglist $@2 where_opt  */
#line 142 "sql.y"
              { Inst *h = (yyvsp[-3].inst);
                h[1] = (Inst)(h + 5);     /* el cuerpo empieza tras la cabecera */
                h[2] = (Inst)(yyvsp[0].inst);
                h[3] = (Inst)progp; }
#line 1616 "y.tab.c"
    break;

  case 46: /* asiglist: asig  */
#line 147 "sql.y"
                              { (yyval.n) = 1; }
#line 1622 "y.tab.c"
    break;

  case 47: /* asiglist: asiglist ',' asig  */
#line 148 "sql.y"
                              { (yyval.n) = (yyvsp[-2].n) + 1; }
#line 1628 "y.tab.c"
    break;

  case 48: /* asig: ident EQ expr  */
#line 150 "sql.y"
                              { code2(namepush, (Inst)(yyvsp[-2].sym)); }
#line 1634 "y.tab.c"
    break;

  case 49: /* @3: %empty  */
#line 156 "sql.y"
              { (yyval.inst) = code(deletecode);
                code3(STOP, STOP, (Inst)(yyvsp[0].sym)); }
#line 1641 "y.tab.c"
    break;

  case 50: /* delete: DELETE FROM ident @3 where_opt  */
#line 159 "sql.y"
              { Inst *h = (yyvsp[-1].inst);
                h[1] = (Inst)(yyvsp[0].inst);
                h[2] = (Inst)progp; }
#line 1649 "y.tab.c"
    break;

  case 51: /* show: SHOW TABLES  */
#line 165 "sql.y"
                              { code(showtables); }
#line 1655 "y.tab.c"
    break;

  case 52: /* describe: DESCRIBE ident  */
#line 167 "sql.y"
                              { code2(describecode, (Inst)(yyvsp[0].sym)); }
#line 1661 "y.tab.c"
    break;

  case 53: /* trace: TRACE ON  */
#line 169 "sql.y"
                              { code2(settrace, ARGI(1)); }
#line 1667 "y.tab.c"
    break;

  case 54: /* trace: TRACE OFF  */
#line 170 "sql.y"
                              { code2(settrace, ARGI(0)); }
#line 1673 "y.tab.c"
    break;

  case 55: /* save: SAVE STRING  */
#line 174 "sql.y"
                              { code2(savecode, (Inst)(yyvsp[0].sym)); }
#line 1679 "y.tab.c"
    break;

  case 56: /* load: LOAD STRING  */
#line 176 "sql.y"
                              { code2(loadcode, (Inst)(yyvsp[0].sym)); }
#line 1685 "y.tab.c"
    break;

  case 57: /* where_opt: %empty  */
#line 180 "sql.y"
                              { (yyval.inst) = 0; }
#line 1691 "y.tab.c"
    break;

  case 58: /* where_opt: WHERE expr  */
#line 181 "sql.y"
                              { code(STOP); (yyval.inst) = (yyvsp[0].inst); }
#line 1697 "y.tab.c"
    break;

  case 61: /* expr: NUMBER  */
#line 189 "sql.y"
                              { (yyval.inst) = code2(constpush, (Inst)(yyvsp[0].sym)); }
#line 1703 "y.tab.c"
    break;

  case 62: /* expr: STRING  */
#line 190 "sql.y"
                              { (yyval.inst) = code2(constpush, (Inst)(yyvsp[0].sym)); }
#line 1709 "y.tab.c"
    break;

  case 63: /* expr: NULO  */
#line 191 "sql.y"
                              { (yyval.inst) = code(nullpush); }
#line 1715 "y.tab.c"
    break;

  case 64: /* expr: ident  */
#line 192 "sql.y"
                              { (yyval.inst) = code2(colpush, (Inst)(yyvsp[0].sym)); }
#line 1721 "y.tab.c"
    break;

  case 65: /* expr: '(' expr ')'  */
#line 193 "sql.y"
                              { (yyval.inst) = (yyvsp[-1].inst); }
#line 1727 "y.tab.c"
    break;

  case 66: /* expr: expr '+' expr  */
#line 194 "sql.y"
                              { code(add); }
#line 1733 "y.tab.c"
    break;

  case 67: /* expr: expr '-' expr  */
#line 195 "sql.y"
                              { code(sub); }
#line 1739 "y.tab.c"
    break;

  case 68: /* expr: expr '*' expr  */
#line 196 "sql.y"
                              { code(mul); }
#line 1745 "y.tab.c"
    break;

  case 69: /* expr: expr '/' expr  */
#line 197 "sql.y"
                              { code(div_); }
#line 1751 "y.tab.c"
    break;

  case 70: /* expr: '-' expr  */
#line 198 "sql.y"
                                      { (yyval.inst) = (yyvsp[0].inst); code(negate); }
#line 1757 "y.tab.c"
    break;

  case 71: /* expr: expr GT expr  */
#line 199 "sql.y"
                              { code(gt); }
#line 1763 "y.tab.c"
    break;

  case 72: /* expr: expr GE expr  */
#line 200 "sql.y"
                              { code(ge); }
#line 1769 "y.tab.c"
    break;

  case 73: /* expr: expr LT expr  */
#line 201 "sql.y"
                              { code(lt); }
#line 1775 "y.tab.c"
    break;

  case 74: /* expr: expr LE expr  */
#line 202 "sql.y"
                              { code(le); }
#line 1781 "y.tab.c"
    break;

  case 75: /* expr: expr EQ expr  */
#line 203 "sql.y"
                              { code(eq); }
#line 1787 "y.tab.c"
    break;

  case 76: /* expr: expr NE expr  */
#line 204 "sql.y"
                              { code(ne); }
#line 1793 "y.tab.c"
    break;

  case 77: /* expr: expr AND expr  */
#line 205 "sql.y"
                              { code(and); }
#line 1799 "y.tab.c"
    break;

  case 78: /* expr: expr OR expr  */
#line 206 "sql.y"
                              { code(or); }
#line 1805 "y.tab.c"
    break;

  case 79: /* expr: NOT expr  */
#line 207 "sql.y"
                              { (yyval.inst) = (yyvsp[0].inst); code(not); }
#line 1811 "y.tab.c"
    break;

  case 80: /* expr: expr IS NULO  */
#line 208 "sql.y"
                              { code(isnull); }
#line 1817 "y.tab.c"
    break;

  case 81: /* expr: expr IS NOT NULO  */
#line 209 "sql.y"
                              { code(isnotnull); }
#line 1823 "y.tab.c"
    break;


#line 1827 "y.tab.c"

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

#line 211 "sql.y"


/* ===================== fin de la gramatica ===================== */

char   *progname;                /* nombre del programa             */
int     lineno = 1;              /* linea actual (para errores)     */
jmp_buf inicio;                  /* para recuperarse de errores     */
char   *infile;                  /* nombre del archivo de entrada   */
FILE   *fin;                     /* archivo de entrada actual       */
char  **gargv;                   /* lista global de argumentos      */
int     gargc;
int     lexerr = 0;              /* el lexico ya aviso de un error  */
int     hubo_error = 0;          /* hubo error de sintaxis          */

/* ---------------- analizador lexico (a mano, como en hoc) -------- */

/* Texto de la sentencia actual: se guarda mientras se lee, para
 * escribirlo en el encabezado de salidas/consultaN.tbl              */
static char qbuf[2048];
static int  qlen = 0;
static int  qnueva = 1;                /* 1 = el siguiente token inicia sentencia */

static int lee(void)                   /* getc que ademas guarda el texto */
{
    int c = getc(fin);
    if (c != EOF && qlen < (int)sizeof(qbuf) - 1)
        qbuf[qlen++] = c;
    return c;
}

static void devuelve(int c)            /* ungetc que tambien lo quita     */
{
    if (c == EOF)
        return;
    ungetc(c, fin);
    if (qlen > 0)
        qlen--;
}

void nueva_sentencia(void)             /* lo llama run() tras cada ';'    */
{
    qnueva = 1;
}

char *texto_consulta(void)             /* la sentencia en una sola linea  */
{
    int i, k = 0;
    static char out[sizeof(qbuf)];
    for (i = 0; i < qlen; i++) {
        char c = qbuf[i];
        if (c == '\n' || c == '\r' || c == '\t')
            c = ' ';
        if (c == ' ' && (k == 0 || out[k - 1] == ' '))
            continue;                  /* colapsar espacios               */
        out[k++] = c;
    }
    while (k > 0 && out[k - 1] == ' ')
        k--;
    out[k] = '\0';
    return out;
}

static int follow(int expect, int ifyes, int ifno)  /* mira un caracter adelante */
{
    int c = lee();
    if (c == expect)
        return ifyes;
    devuelve(c);
    return ifno;
}

static int lexerror(char *msg)         /* error lexico: se avisa y se   */
{                                      /* devuelve un token invalido    */
    warning(msg, (char *)0);
    lexerr = 1;
    return '?';
}

int yylex(void)
{
    int c;

    for (;;) {                         /* saltar blancos y comentarios -- */
        while ((c = lee()) == ' ' || c == '\t' || c == '\r' || c == '\n')
            if (c == '\n')
                lineno++;
        if (c == '-') {
            int c2 = lee();
            if (c2 == '-') {           /* comentario hasta fin de linea */
                while ((c = lee()) != '\n' && c != EOF)
                    ;
                if (c == '\n')
                    lineno++;
                if (c == EOF)
                    return 0;
                continue;
            }
            devuelve(c2);
        }
        break;
    }
    if (c == EOF)
        return 0;
    if (qnueva) {                      /* primer token de la sentencia:   */
        qlen = 0;                      /* se descartan blancos y comentarios */
        qbuf[qlen++] = c;
        qnueva = 0;
    }

    if (isdigit(c)) {                  /* NUMERO: 12  o  3.14 */
        char nb[64];
        int k = 0;
        do {
            if (k < 62) nb[k++] = c;
            c = lee();
        } while (isdigit(c));
        if (c == '.') {
            nb[k++] = c;
            while (isdigit(c = lee()))
                if (k < 62) nb[k++] = c;
        }
        devuelve(c);
        nb[k] = '\0';
        yylval.sym = instalar_cte(NUMBER);
        yylval.sym->u.num = atof(nb);
        return NUMBER;
    }

    if (isalpha(c) || c == '_') {      /* IDENTIFICADOR o PALABRA CLAVE */
        Symbol *s;
        char sbuf[64], *p = sbuf;
        do {
            if (p >= sbuf + sizeof(sbuf) - 1)
                return lexerror("identificador demasiado largo");
            *p++ = tolower(c);         /* SQL no distingue mayusculas   */
            c = lee();
        } while (c != EOF && (isalnum(c) || c == '_'));
        devuelve(c);
        *p = '\0';
        if ((s = lookup(sbuf)) == 0)
            s = install(sbuf, UNDEF);
        yylval.sym = s;
        return s->type == UNDEF ? IDENT : s->type;
    }

    if (c == '\'') {                   /* CADENA 'texto'  ('' = comilla) */
        char sbuf[256];
        int k = 0;
        for (;;) {
            c = lee();
            if (c == '\'') {
                int c2 = lee();
                if (c2 == '\'') { c = '\''; }      /* comilla escapada   */
                else { devuelve(c2); break; }
            } else if (c == '\n' || c == EOF) {
                devuelve(c);
                lexerror("cadena sin cerrar");
                return ';';            /* damos por terminada la sentencia
                                          para no tragarnos la siguiente */
            }
            if (k >= (int)sizeof(sbuf) - 1)
                return lexerror("cadena demasiado larga");
            sbuf[k++] = c;
        }
        sbuf[k] = '\0';
        yylval.sym = instalar_cte(STRING);
        yylval.sym->u.str = strcpy((char *)emalloc(k + 1), sbuf);
        return STRING;
    }

    switch (c) {                       /* OPERADORES de 1 o 2 caracteres */
    case '=':  return EQ;
    case '<':  { int c2 = lee();
                 if (c2 == '=') return LE;
                 if (c2 == '>') return NE;
                 devuelve(c2); return LT; }
    case '>':  return follow('=', GE, GT);
    case '!':  return follow('=', NE, '!');
    default:   return c;               /* ( ) , ; + - * /  etc.         */
    }
}

/* ---------------- errores ---------------- */

void yyerror(char *s)                  /* error de sintaxis (lo llama yacc) */
{
    hubo_error = 1;
    if (!lexerr)
        warning("error de sintaxis", (char *)0);
}

void warning(char *s, char *t)
{
    fprintf(stderr, "%s: %s", progname, s);
    if (t)
        fprintf(stderr, " '%s'", t);
    if (infile)
        fprintf(stderr, " en %s", infile);
    fprintf(stderr, " (linea %d)\n", lineno);
}

void execerror(char *s, char *t)       /* error de EJECUCION: se aborta   */
{                                      /* solo la sentencia actual        */
    warning(s, t);
    longjmp(inicio, 0);
}

/* ---------------- programa principal (igual que hoc) ---------------- */

int moreinput(void)
{
    if (gargc-- <= 0)
        return 0;
    if (fin && fin != stdin)
        fclose(fin);
    infile = *gargv++;
    lineno = 1;
    if (strcmp(infile, "-") == 0) {
        fin = stdin;
        infile = 0;
    } else if ((fin = fopen(infile, "r")) == NULL) {
        fprintf(stderr, "%s: no puedo abrir %s\n", progname, infile);
        return moreinput();
    }
    return 1;
}

static int interactivo(void)
{
    return fin == stdin && isatty(fileno(stdin));
}

char *cargar_pendiente = 0;            /* lo pone LOAD; lo atiende run()  */
int   silencio = 0;                    /* 1 = sin mensajes de estado      */
static int carga_fallida = 0;          /* un error aborto el LOAD         */

void run(void);

/* LOAD: ejecuta otro archivo como si fuera un script, y regresa al
 * archivo original.  Se guarda y restaura todo el estado de entrada.  */
static void incluir(char *nombre)
{
    FILE *f = fopen(nombre, "r");
    FILE *fin0 = fin;
    char *infile0 = infile;
    int   linea0 = lineno, silencio0 = silencio;
    jmp_buf guardado;

    if (f == NULL) {
        warning("no puedo abrir el archivo", nombre);
        return;
    }
    memcpy(guardado, inicio, sizeof(jmp_buf));
    fin = f;
    infile = nombre;
    lineno = 1;
    silencio = 1;
    carga_fallida = 0;
    run();                             /* mismo ciclo, otro archivo       */
    fclose(f);
    fin = fin0;
    infile = infile0;
    lineno = linea0;
    silencio = silencio0;
    memcpy(inicio, guardado, sizeof(jmp_buf));
    if (carga_fallida)
        printf("Carga interrumpida por un error en '%s'.\n", nombre);
    else
        printf("Archivo '%s' cargado.\n", nombre);
    carga_fallida = 0;
}

void run(void)                         /* ejecutar hasta fin de archivo   */
{
    if (setjmp(inicio) != 0) {         /* aqui se vuelve tras un error    */
        if (silencio) {                /* dentro de un LOAD: se aborta    */
            carga_fallida = 1;
            hubo_error = 0;
            lexerr = 0;
            return;
        }
    }
    initcode();
    nueva_sentencia();
    for (;;) {
        if (interactivo()) {
            printf("sql> ");
            fflush(stdout);
        }
        if (!yyparse())                /* 0 = fin de archivo              */
            break;
        if (!hubo_error) {
            if (trace)
                listar_codigo();       /* muestra el codigo generado      */
            execute(prog);             /* ejecuta la maquina de pila      */
            if (cargar_pendiente) {    /* una sentencia LOAD              */
                char *arch = cargar_pendiente;
                cargar_pendiente = 0;
                incluir(arch);
            }
        }
        hubo_error = 0;
        lexerr = 0;
        initcode();
        nueva_sentencia();
    }
}

int main(int argc, char **argv)
{
    static char *stdinonly[] = { "-" };
    int i = 1;

    progname = argv[0];
    if (argc > 1 && strcmp(argv[1], "-t") == 0) {   /* -t : traza activa */
        trace = 1;
        i = 2;
    }
    if (i >= argc) {                   /* sin archivos: leer de teclado   */
        gargv = stdinonly;
        gargc = 1;
    } else {
        gargv = argv + i;
        gargc = argc - i;
    }
    init();
    while (moreinput()) {
        if (interactivo())
            printf("MiniSQL  (sentencias terminadas en ';', Ctrl-D para salir)\n");
        run();
    }
    return 0;
}
