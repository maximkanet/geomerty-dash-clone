cmake_minimum_required(VERSION 3.5)
project(Civilization LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(app "src/main.cpp"      "include/screen.hpp"  "src/screen.cpp" "include/args.hpp" "src/args.cpp" "include/game.hpp" "src/game.cpp")