//
// Created by andrew on 6/10/26.
//

#ifndef KERNEL_SCRIPT_LANGUAGE_SERVER_KERNEL_SCRIPT_HEADER_H
#define KERNEL_SCRIPT_LANGUAGE_SERVER_KERNEL_SCRIPT_HEADER_H

#include "json.hpp"
#include <iostream>

using namespace std;
using json = nlohmann::json;


/*
 Flex/Bison external linkage
 */
extern int yyparse();
extern int yylineno();
typedef struct yy_buffer_state *YY_BUFFER_STATE;
extern YY_BUFFER_STATE yy_scan_string(const char *str);
extern void yy_delete_buffer(YY_BUFFER_STATE buffer);

// Globals populated by parser.y
extern string parse_error_msg;
extern int parse_error_line;
extern int parse_error_col;





#endif //KERNEL_SCRIPT_LANGUAGE_SERVER_KERNEL_SCRIPT_HEADER_H
