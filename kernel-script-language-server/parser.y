%{
#include <stdio.h>
#include <string>

// Function prototypes required by Bison
int yylex(void);
void yyerror(const char *s);

// Globals we will read from main.cpp to send to VS Code
std::string parse_error_msg = "";
int parse_error_line = -1;
extern int yylineno; // Provided by Flex
%}

%token PRINT IDENTIFIER STRING

%%
// A program is a list of statements
program:
    statements
    | /* empty file is valid */
    ;

statements:
    statement
    | statements statement
    ;

// Define what a valid statement looks like
statement:
    PRINT '(' STRING ')' ';'
  | PRINTF '(' STRING ')' ';' {
        yyerror("Security Error: Use 'kprint' instead of 'printf' in kernel space.");
        YYERROR; // Force an error state
    }
  | IDENTIFIER '=' STRING ';'
  ;
%%

// This function is automatically called by Bison when syntax is violated
void yyerror(const char *s) {
    // Only capture the first error to avoid cascading squiggly lines
    if (parse_error_msg.empty()) {
        parse_error_msg = s;
        parse_error_line = yylineno - 1; // LSP lines are 0-indexed
    }
}
