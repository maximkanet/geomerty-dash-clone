cmake_minimum_required(VERSION 3.5)
project(Tanks LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(app "src/main.cpp" "include/terminal.hpp"  "src/terminal.cpp" "include/args.hpp" "src/args.cpp" "include/game.hpp" "src/game.cpp")