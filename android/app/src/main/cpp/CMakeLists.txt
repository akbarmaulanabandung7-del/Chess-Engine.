cmake_minimum_required(VERSION 3.22.1)

project(AkbarChessEngine)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(
    ace
    SHARED
    native-lib.cpp
    ../../../../../src/board.cpp
    ../../../../../src/movegen.cpp
    ../../../../../src/search.cpp
)

target_include_directories(
    ace
    PRIVATE
    ../../../../../include
)

target_compile_options(
    ace
    PRIVATE
    -O3
    -Wall
    -Wextra
)
