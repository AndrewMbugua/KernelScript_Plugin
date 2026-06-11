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
        size_t pos = line.find("kprint");
        if (pos != string::npos) {
            diagnostics.push_back({
                  {"range", {
                      // LSP uses 0-indexed lines and characters
                      {"start", {{"line", line_num}, {"character", pos}}},
                      {"end", {{"line", line_num}, {"character", pos + 6}}}
                  }},
                  {"severity", 1}, // 1 = Error, 2 = Warning, 3 = Info
                  {"message", "Security Error: Use 'print' instead of 'kprint' or 'printf'."},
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

/// void handle_completion(const std::string& id, const std::string& uri, int line, int character) {}
/*
When a user types a trigger character, VS code sends a request containing the document URI & the cursor position
At the moment, it looks at the context the user typed & returns a lookup table based on script structures(xdp_md,network & utils)
 */
void handle_completion(const std::string& id, const std::string& uri, int line, int character) {
    json completion_items = json::array();

    /// Retrieve the file contents from memory
    string text = documents[uri];
    std::istringstream stream(text);
    string current_line;
    int current_line_num = 0;

    /// Extract the text of the line where the cursor is active
    while (std::getline(stream, current_line)) {
        if (current_line_num == line) {
            break;
        }
        current_line_num++;
    }

    /// Naive context extractor: check what precedes the cursor
    string text_before_cursor = "";
    if (character <= (int)current_line.length()) {
        text_before_cursor = current_line.substr(0, character);
    } else {
        text_before_cursor = current_line;
    }

    /// Match contexts based on the specific structures found in your scripts:

    /// Context A: xdp_md pointer (e.g., "ctx->")
    if (text_before_cursor.rfind("ctx->") != std::string::npos) {
        completion_items.push_back({{"label", "data"}, {"kind", 5}, {"detail", "u32 (Packet start pointer)"}});
        completion_items.push_back({{"label", "data_end"}, {"kind", 5}, {"detail", "u32 (Packet end pointer)"}});
        completion_items.push_back({{"label", "ingress_ifindex"}, {"kind", 5}, {"detail", "u32 (Interface index)"}});
        completion_items.push_back({{"label", "rx_queue_index"}, {"kind", 5}, {"detail", "u32 (Receive Queue)"}});
    }
    /// Context B: The imported "utils" module (e.g., "utils.")
    else if (text_before_cursor.rfind("utils.") != std::string::npos) {
        completion_items.push_back({{"label", "validate_config"}, {"kind", 3}, {"detail", "fn() -> bool"}});
        completion_items.push_back({{"label", "get_status"}, {"kind", 3}, {"detail", "fn() -> i32"}});
    }
    /// Context C: Config block global values (e.g., "network.")
    else if (text_before_cursor.rfind("network.") != std::string::npos) {
        completion_items.push_back({{"label", "enable_filtering"}, {"kind", 6}, {"detail", "bool"}});
        completion_items.push_back({{"label", "packet_count"}, {"kind", 6}, {"detail", "u32"}});
        completion_items.push_back({{"label", "status_code"}, {"kind", 6}, {"detail", "u32"}});
    }
    /// Context D: Default fallbacks (global keywords) if they just hit Ctrl+Space out in the open
    else {
        completion_items.push_back({{"label", "config"}, {"kind", 14}, {"detail", "Keyword"}});
        completion_items.push_back({{"label", "struct"}, {"kind", 14}, {"detail", "Keyword"}});
        completion_items.push_back({{"label", "pin var"}, {"kind", 14}, {"detail", "Keyword"}});
        completion_items.push_back({{"label", "import"}, {"kind", 14}, {"detail", "Keyword"}});
    }

    /// Unlike diagnostics (which are notifications), completions are REQUESTS.
    /// We MUST include the matching original request ID so VS Code knows this answers its question.
    nlohmann::json response = {
        {"jsonrpc", "2.0"},
        {"id", id},
        {"result", completion_items}
    };
    send_response(response.dump());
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

            /// Handle initialization,autocompeltion advertisment
            if (msg["method"] == "initialize") {
                // Explicitly construct objects to prevent C++ brace-init array bugs
                json response = json::object();
                response["jsonrpc"] = "2.0";
                response["id"] = msg["id"];

                json capabilities = json::object();
                capabilities["textDocumentSync"] = 1; // Full sync

                json completionProvider = json::object();
                completionProvider["resolveProvider"] = false;
                // Force explicit array type allocation
                completionProvider["triggerCharacters"] = json::array({".", "->"});

                capabilities["completionProvider"] = completionProvider;

                json result = json::object();
                result["capabilities"] = capabilities;
                response["result"] = result;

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

            /// Handles autocompletion
            else if (msg["method"] == "textDocument/completion") {
                string id = msg["id"]; /// Capture request ID
                string uri = msg["params"]["textDocument"]["uri"];
                int line = msg["params"]["position"]["line"];
                int character = msg["params"]["position"]["character"];

                handle_completion(id, uri, line, character);
            }

            /// Handle file closed
            else if (msg["method"] == "textDocument/didClose") {
                string uri = msg["params"]["textDocument"]["uri"];
                documents.erase(uri); /// free up memory
            }

        } catch (exception &e) {
            /// direct stderr logs to a local file
            /// writing to stdout will corrupt the LSP communication channel
            std::freopen("lsp_debug.log", "w", stderr);
        }

    }



}
