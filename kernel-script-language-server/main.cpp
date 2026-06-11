/// Language Server Protocol(LSP) server

/* Basic parser for LSP headers
1. Read Content Length header
2. Read the JSON body
3. Deserialize the JSON with nlohmann::json
4. Dispatch to handler e.g textDocument/didOpen
5. Serialize response & write to std::cout
*/

#include "kernel_script_header.h"


// To store the contents of the open documents, KEY=file URL, VALUE=file content
std::unordered_map<string, string> documents;

/*
 read_content_length(){}
 */
int read_content_length() {
    string line;
    int length = 0;

    /// Loop listens & reads the headers & JSON body
    while (std::getline(std::cin, line)) {
        // strip trailing \r
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        /// An empty line marks the end of the headers
        if (line.empty()) {
            break;
        }
        if (line.rfind("Content-Length: ", 0) == 0) {
            length = std::stoi(line.substr(16));
        }
    }
    return length;
}

/// LSP requires exactly Content-Length followed by \r\n\r\n and the payload
void send_response(const string &json_payload) {

    cout<<"Content-Length: " << json_payload.length()<<"\r\n\r\n"
        <<json_payload <<std::flush;

}

/// send_diagnostics(string &uri, string &error_message, int line, int character){}
void send_diagnostics(string &uri, string &error_message, int line, int character) {
    const nlohmann::json notification = {
        {"jsonrpc", "2.0"},
        {"method", "textDocument/publishDiagnostics"},
        {"params", {
                {"uri", uri},
                {"diagnostics", {{
                    {"range", {
                        {"start", {{"line", line}, {"character", character}}},
                        {"end", {{"line", line}, {"character", character + 5}}} // Highlight length
                    }},
                    {"severity", 1}, // 1 = Error, 2 = Warning
                    {"message", error_message},
                    {"source", "Kernel Script"}
                }}}
        }}
    };
    send_response(notification.dump());
}

/// void validate_document(string &uri, const string &text){}
void validate_document(string &uri, const string &text) {
    nlohmann::json diagnostics = nlohmann::json::array();

    /* These are located in kernel_script_header.h
    Reset parser state variables for each clean text evaluation
    */
    parse_error_msg = "";
    parse_error_line = -1;
    parse_error_col = -1;
    yylineno = 1;

    /// Scan the memory string directly
    YY_BUFFER_STATE buffer = yy_scan_string(text.c_str());
    yyparse();
    yy_delete_buffer(buffer);

    /// Detailed diagnostics if a grammar rule fails
    if (!parse_error_msg.empty()) {
        int start_char = (parse_error_col > 0) ? parse_error_col - 1 : 0;

        diagnostics.push_back({
            {"range", {
                {"start", {{"line", parse_error_line}, {"character", start_char}}},
                // Highlight a small window starting at the exact error match column
                {"end", {{"line", parse_error_line}, {"character", start_char + 3}}}
            }},
            {"severity", 1}, // 1 = Critical Error
            {"message", parse_error_msg},
            {"source", "KernelScript Compiler"}
        });
    }

    std::istringstream stream(text);
    string line;
    int line_num = 0;

    /// Simple parser for "print" keyword
    while (std::getline(stream, line)) {
        // Example rule: Kernel Script doesn't have kprint but has print()
        size_t pos = line.find("print");
        if (pos != string::npos) {
            diagnostics.push_back({
                  {"range", {
                      // LSP uses 0-indexed lines and characters
                      {"start", {{"line", line_num}, {"character", pos}}},
                      {"end", {{"line", line_num}, {"character", pos + 6}}}
                  }},
                  {"severity", 1}, // 1 = Error, 2 = Warning, 3 = Info
                  {"message", "Security Error: Use 'kprint' instead of 'printf' in kernel space."},
                  {"source", "ks-compiler"}
              });
        }
        line_num++;
    }

    /// Build the JSON-RPC notification
    nlohmann::json notification = {
        {"jsonrpc", "2.0"},
        {"method", "textDocument/publishDiagnostics"},
        {"params", {
                {"uri", uri},
                {"diagnostics", diagnostics}
        }}
    };
    send_response(notification.dump());
}


int main() {

    /// Prevents C++ from syncing with C standard streams for raw speed
    std::ios_base::sync_with_stdio(false);

    /// unties std::cin from std::cout to improve I/O performance
    std::cin.tie(nullptr);


    while (true) {
        int content_length = read_content_length();
        if (content_length <= 0) {
            continue;
        }
        /// Read the exact payload bytes
        string body(content_length, '\0');
        std::cin.read(&body[0], content_length);

        try {
           nlohmann::json msg = nlohmann::json::parse(body);

            /// Handle initialization
            if (msg["method"] == "initialize") {
                json response = {
                    {"jsonrpc", "2.0"},
                    {"id", msg["id"]},
                    {"result", {
                    {"capabilities", {
                    "textDocumentSync", 1},
                    }}
                    }
                };
                send_response(response.dump());
            }

            /// Handle opened file
            else if (msg["method"] == "textDocument/didOpen") {
                string uri = msg["params"]["textDocument"]["uri"];
                string text = msg["params"]["textDocument"]["text"];
                documents[uri] = text;

                validate_document(uri,text); // Trigger on Open

                /// Log to debug file
                fprintf(stderr, "Opened file: %s\n", uri.c_str());
            }

            /// Handles file changes(when user is typing)
            else if (msg["method"] == "textDocument/didChange") {
                string uri = msg["params"]["textDocument"]["uri"];
                /// Because we set textDocumentSync to 1, VS code sends the whole file text
                const string text = msg["params"]["contentChanges"][0]["text"];
                documents[uri] = text;

                validate_document(uri,text);

            }

            /// Handle file closed
            else if (msg["method"] == "textDocument/didClose") {
                string uri = msg["params"]["textDocument"]["uri"];
                documents.erase(uri); // free up memory
            }

        } catch (exception &e) {
            /// direct stderr logs to a local file
            /// writing to stdout will corrupt the LSP communication channel
            std::freopen("lsp_debug.log", "w", stderr);
        }

    }



}
