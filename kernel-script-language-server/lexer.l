%option noyywrap yylineno

%{
#include <string.h>
#include "parser.tab.hpp"

void count_column(void);
int column = 1;
%}

%%

"//".* { /* Ignore single-line comments */ }

"import"                { count_column(); return IMPORT; }
"from"                  { count_column(); return FROM; }
"include"               { count_column(); return INCLUDE; }
"config"                { count_column(); return CONFIG; }
"struct"                { count_column(); return STRUCT; }
"enum"                  { count_column(); return ENUM; }
"fn"                    { count_column(); return FN; }
"var"                   { count_column(); return VAR; }
"pin"                   { count_column(); return PIN; }
"if"                    { count_column(); return IF; }
"else"                  { count_column(); return ELSE; }
"for"                   { count_column(); return FOR; }
"in"                    { count_column(); return IN; }
"return"                { count_column(); return RETURN; }
"try"                   { count_column(); return TRY; }
"catch"                 { count_column(); return CATCH; }
"throw"                 { count_column(); return THROW; }
"true"                  { count_column(); return TRUE_LIT; }
"false"                 { count_column(); return FALSE_LIT; }
"null"                  { count_column(); return NULL_LIT; }

"->"                    { count_column(); return ARROW; }
".."                    { count_column(); return DOTDOT; }
"=="                    { count_column(); return EQ; }
"!="                    { count_column(); return NE; }

[a-zA-Z_][a-zA-Z0-9_]* { count_column(); yylval.str_val = strdup(yytext); return IDENTIFIER; }
[0-9]+                  { count_column(); yylval.int_val = atoi(yytext); return INT_LITERAL; }
\"[^\"]*\"              { count_column(); yylval.str_val = strdup(yytext); return STRING_LITERAL; }

[ \t]                   { count_column(); /* Skip white space */ }
\n|\r\n                 { column = 1; /* Reset column on newlines */ }
.                       { count_column(); return *yytext; }

%%

void count_column(void) {
    for (int i = 0; yytext[i] != '\0'; i++) {
        if (yytext[i] == '\t') column += 8 - (column % 8);
        else column++;
    }
}
