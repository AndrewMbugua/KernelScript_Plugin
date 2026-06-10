cmake_minimum_required(VERSION 3.28.3)
project(kernel_script_language_server)

set(CMAKE_CXX_STANDARD 17)

add_executable(kernel_script_lsp main.cpp
        kernel_script_header.h
)
