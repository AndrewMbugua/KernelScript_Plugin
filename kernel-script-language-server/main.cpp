// LSP server

#include "json.hpp"
#include <iostream>

using json = nlohmann::json;
using namespace std;


// Basic parser for LSP headers
int read_content_length() {



}


// Loop listens & reads the headers & JSON body
void run_server() {
    string line;
    while (std::getline(std::cin, line)) {
        // 1. Read Content Length header
        // 2. Read the JSON body
        // 3. Deserialize the JSON with nlohmann::json
        // 4. Dispach to handler e.g textDocument/didOpen
        // 5. Serialize response & write to std::cout
    }

}

int main() {




}















/*

    ** 12noon - 7pm - 7hrs **
1. Kernel Script - 2hrs
2. System programming in C++ - 3hrs
3. Calls(Mr Mwariri,Kevo) - 1hr
4. Organize projects(terminal_snake_game,Spades game,CLI time tracker) - 1hr

 */