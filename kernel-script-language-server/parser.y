%{
#include <stdio.h>
#include <stdlib.h>
#include <string>

extern int yylineno;
extern int column;
int yylex(void);

// Global values for capturing language server diagnostics
std::string parse_error_msg = "";
int parse_error_line = -1;
int parse_error_col = -1;

void yyerror(const char *s) {
    if (parse_error_msg.empty()) {
        parse_error_msg = s;
        parse_error_line = yylineno - 1; // Convert to 0-indexed for LSP
        parse_error_col = column;
    }
}
%}

%union {
    char* str_val;
    int int_val;
}

%token <str_val> IDENTIFIER STRING_LITERAL
%token <int_val> INT_LITERAL
%token IMPORT FROM INCLUDE CONFIG STRUCT ENUM FN VAR PIN IF ELSE FOR IN RETURN TRY CATCH THROW
%token TRUE_LIT FALSE_LIT NULL_LIT
%token ARROW DOTDOT EQ NE

%nonassoc LOWER_THAN_ELSE
%nonassoc ELSE


/* Operator Precedence Rules */
%right '='
%left EQ NE
%left '+' '-'
%left '*' '/'
%right '!'
%left '[' ']' '(' ')' '.' ARROW

%%

source_file:
    definitions
    ;

definitions:
    definition
    | definitions definition
    ;

definition:
    import_statement
    | include_statement
    | config_block
    | struct_declaration
    | enum_declaration
    | global_variable_declaration
    | function_declaration
    ;

import_statement:
    IMPORT IDENTIFIER FROM STRING_LITERAL
    ;

include_statement:
    INCLUDE STRING_LITERAL
    ;

config_block:
    CONFIG IDENTIFIER '{' config_fields '}'
    ;

config_fields:
    config_field
    | config_fields config_field
    ;

config_field:
    IDENTIFIER ':' data_type '=' expression ','
    ;

struct_declaration:
    STRUCT IDENTIFIER '{' struct_fields '}'
    ;

struct_fields:
    /* empty structural body option */
    | struct_field_list
    ;

struct_field_list:
    struct_field
    | struct_field_list struct_field
    ;

struct_field:
    IDENTIFIER ':' data_type ','
    | IDENTIFIER ':' data_type ';'
    ;

enum_declaration:
    ENUM IDENTIFIER '{' enum_field_list '}'
    ;

enum_field_list:
    enum_field
    | enum_field_list ',' enum_field
    | enum_field_list ','
    ;

enum_field:
    IDENTIFIER '=' INT_LITERAL
    ;

global_variable_declaration:
    decorators PIN VAR IDENTIFIER ':' data_type '(' INT_LITERAL ')'
    | decorators VAR IDENTIFIER ':' data_type '(' INT_LITERAL ')'
    | decorators VAR IDENTIFIER ':' data_type
    ;

decorators:
    /* empty decoration set */
    | decorators decorator
    ;

decorator:
    '@' IDENTIFIER
    | '@' IDENTIFIER '(' IDENTIFIER ')'
    | '@' IDENTIFIER '(' STRING_LITERAL ')'
    ;

function_declaration:
    decorators FN IDENTIFIER '(' parameter_list ')' ARROW data_type compound_statement
    | decorators FN IDENTIFIER '(' parameter_list ')' compound_statement
    ;

parameter_list:
    /* no functional arguments */
    | parameters
    ;

parameters:
    parameter
    | parameters ',' parameter
    ;

parameter:
    IDENTIFIER ':' data_type
    ;

data_type:
    IDENTIFIER
    | '*' data_type
    | IDENTIFIER '<' generic_type_list '>'
    ;

generic_type_list:
    data_type
    | generic_type_list ',' data_type
    ;

statement:
    compound_statement
    | expression_statement
    | variable_declaration_statement
    | conditional_statement
    | loop_statement
    | return_statement
    | exception_statement
    ;

compound_statement:
    '{' statement_list '}'
    ;

statement_list:
    /* empty block implementation scope */
    | statement_list statement
    ;

expression_statement:
    expression ';'
    ;

variable_declaration_statement:
    VAR IDENTIFIER '=' expression ';'
    ;

conditional_statement:
    IF '(' conditional_condition ')' statement %prec LOWER_THAN_ELSE
    | IF '(' conditional_condition ')' statement ELSE statement
    ;

conditional_condition:
    expression
    | VAR IDENTIFIER '=' expression
    ;

loop_statement:
    FOR '(' IDENTIFIER IN expression DOTDOT expression ')' statement
    ;

return_statement:
    RETURN expression ';'
    | RETURN ';'
    ;

exception_statement:
    TRY compound_statement CATCH INT_LITERAL compound_statement
    | THROW expression ';'
    ;

expression:
    primary_expression
    | expression '.' IDENTIFIER
    | expression ARROW IDENTIFIER
    | expression '[' expression ']'
    | expression '(' argument_list ')'
    | expression '+' expression
    | expression '-' expression
    | expression '*' expression
    | expression '/' expression
    | expression EQ expression
    | expression NE expression
    | '!' expression
    | expression '=' expression
    | IDENTIFIER '{' struct_init_fields '}'
    ;

primary_expression:
    IDENTIFIER
    | INT_LITERAL
    | STRING_LITERAL
    | TRUE_LIT
    | FALSE_LIT
    | NULL_LIT
    ;

argument_list:
    /* empty execution argument collection */
    | arguments
    ;

arguments:
    expression
    | arguments ',' expression
    ;

struct_init_fields:
    /* empty instantiation schema fields */
    | struct_init_field_list
    ;

struct_init_field_list:
    struct_init_field
    | struct_init_field_list ',' struct_init_field
    | struct_init_field_list ','
    ;

struct_init_field:
    IDENTIFIER ':' expression
    ;

%%
