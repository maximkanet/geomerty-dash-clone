cmake_minimum_required(VERSION 3.5)
project(Game LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(app 
# Header files
"include/terminal.hpp"
"include/game.hpp"
"include/vector2.hpp"
"include/models.hpp"
"include/input_manager.hpp"
"include/renderer.hpp"
# Source files
"src/main.cpp"
"src/terminal.cpp"
"src/vector2.cpp"
"src/models.cpp"
"src/input_manager.cpp"
"src/renderer.cpp"
"src/game.cpp")