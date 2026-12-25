cmake_minimum_required(VERSION 4.1)
project(XIV)

set(CMAKE_CXX_STANDARD 26)

add_executable(XIV src/main.cpp src/lexer/lexer.cpp src/parser/parser.cpp)

# Bundle the GCC runtime into the exe so it runs without extra DLLs
if(MINGW)
    target_link_options(XIV PRIVATE -static)
endif()
