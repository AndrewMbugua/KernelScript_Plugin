## Kernel Script Language Server implemented in C++ 17

1. Implement a [JSON Parser](https://github.com/nlohmann/json) - The request from the client is going to come as a JSON
2. ASIO(asynchronous I/O) for complex multithreading (background indexing while the user types) 

Logs are written to lsp_debug.log


Implementation order:
1. Document synchronization: Teaching the server to track what the user is typing in real-time.
2. Diagnostics: Parsing the code & sending back red "squiggly" lines for syntax errors.
3. Syntax highlighting(Usually done by client extension rather than the server).
