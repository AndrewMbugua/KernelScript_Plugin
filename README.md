## Creating a VS code plugin for the Kernel Script language

This is a plugin extension for the domain specific language - kernel script that unifies eBPF,userspace & kernelspace development in a single codebase.

Kernel Script is an overlay of XDP(eXpress Data Path),which is a high performance,programmable network data path in the Linux Kernel for fast packet processing.

A language server is a background process that provides your code editor with advanced language intelligence like autocomplete,error diagnostics & go-to definitions.

### 1. Language Server Protocol(LSP):
- Handles the logic(diagnostics,completion).
- Can be implemented in any language. I implement it in C++17.
- Listens for requests from the editor & provides answers.
Key features to implement:
- ``textDocument/didOpen & didChange``: Tracking file content changes.
- ``textDocument/publishDiagnostics``: Sending syntax & compiler errors back to the editor.
- ``textDocument/completion``: Provides IntelliSense/autocompletion.


### 2. Light weight client extension that connects it to VS code:
- This is a small TS/JS extension that tells VScode, "when user opens a .ks file,language the language server".




``kernel-script-language/`` - THIS IS THE SERVER CLIENT IN TYPESCRIPT.


- VS code extension(client) -> send JSON-RPC request to C++ processes
- C++ server -> parses the JSON from ``stdin`` & writes a JSON-RPC response back to client.

