/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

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

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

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

#line 166 "y.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_Y_TAB_H_INCLUDED  */
