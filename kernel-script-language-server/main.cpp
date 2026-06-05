// LSP server

#include "json.hpp"
#include <iostream>

using json = nlohmann::json;
using namespace std;


/* Basic parser for LSP headers

1. Read Content Length header
2. Read the JSON body
3. Deserialize the JSON with nlohmann::json
4. Dispach to handler e.g textDocument/didOpen
5. Serialize response & write to std::cout
*/
// Loop listens & reads the headers & JSON body

int read_content_length() {
    string line;
    int length = 0;

    while (std::getline(std::cin, line)) {
        // strip trailing \r
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        // An empty line marks the end of the headers
        if (line.empty()) {
            break;
        }
        if (line.rfind("Content-Length: ", 0) == 0) {
            length = std::stoi(line.substr(16));
        }

    }

    return length;
}

// Loop listens & reads the headers & JSON body
void run_server() {}

int main() {

    const string name= "line here";

    cout<<name.rfind("li");




}















/*

    ** 12noon - 7pm - 7hrs **
1. Kernel Script - 2hrs
2. System programming in C++ - 3hrs
3. Calls(Mr Mwariri,Kevo) - 1hr
4. Organize projects(terminal_snake_game,Spades game,CLI time tracker) - 1hr

 */