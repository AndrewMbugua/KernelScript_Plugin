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

#ifndef YY_YY_HOME_ANDREW_DOCUMENTS_KERNELSCRIPT_PLUGIN_KERNEL_SCRIPT_LANGUAGE_SERVER_PARSER_TAB_HPP_INCLUDED
# define YY_YY_HOME_ANDREW_DOCUMENTS_KERNELSCRIPT_PLUGIN_KERNEL_SCRIPT_LANGUAGE_SERVER_PARSER_TAB_HPP_INCLUDED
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
    IDENTIFIER = 258,              /* IDENTIFIER  */
    STRING_LITERAL = 259,          /* STRING_LITERAL  */
    INT_LITERAL = 260,             /* INT_LITERAL  */
    IMPORT = 261,                  /* IMPORT  */
    FROM = 262,                    /* FROM  */
    INCLUDE = 263,                 /* INCLUDE  */
    CONFIG = 264,                  /* CONFIG  */
    STRUCT = 265,                  /* STRUCT  */
    ENUM = 266,                    /* ENUM  */
    FN = 267,                      /* FN  */
    VAR = 268,                     /* VAR  */
    PIN = 269,                     /* PIN  */
    IF = 270,                      /* IF  */
    ELSE = 271,                    /* ELSE  */
    FOR = 272,                     /* FOR  */
    IN = 273,                      /* IN  */
    RETURN = 274,                  /* RETURN  */
    TRY = 275,                     /* TRY  */
    CATCH = 276,                   /* CATCH  */
    THROW = 277,                   /* THROW  */
    TRUE_LIT = 278,                /* TRUE_LIT  */
    FALSE_LIT = 279,               /* FALSE_LIT  */
    NULL_LIT = 280,                /* NULL_LIT  */
    ARROW = 281,                   /* ARROW  */
    DOTDOT = 282,                  /* DOTDOT  */
    EQ = 283,                      /* EQ  */
    NE = 284,                      /* NE  */
    LOWER_THAN_ELSE = 285          /* LOWER_THAN_ELSE  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 24 "/home/andrew/Documents/KernelScript_Plugin/kernel-script-language-server/parser.y"

    char* str_val;
    int int_val;

#line 99 "/home/andrew/Documents/KernelScript_Plugin/kernel-script-language-server/parser.tab.hpp"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_HOME_ANDREW_DOCUMENTS_KERNELSCRIPT_PLUGIN_KERNEL_SCRIPT_LANGUAGE_SERVER_PARSER_TAB_HPP_INCLUDED  */
