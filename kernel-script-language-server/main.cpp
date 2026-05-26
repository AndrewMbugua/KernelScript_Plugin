
#include "json.hpp"
#include <fstream>
#include <iostream>

using json = nlohmann::json;
using namespace std;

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
