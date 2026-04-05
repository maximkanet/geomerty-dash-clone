cmake_minimum_required(VERSION 3.5)
project(Game LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(app
"src/args_helper.cpp"
"src/collision.cpp"
"src/game.cpp"
"src/main.cpp"
"src/models.cpp"
"src/renderer.cpp"
"src/terminal.cpp"
"src/vector2.cpp"
)

# Copy the files during the configure step
file(COPY "${CMAKE_SOURCE_DIR}/assets/" 
	DESTINATION "${CMAKE_BINARY_DIR}/assets")
file(COPY "${CMAKE_SOURCE_DIR}/data/" 
	DESTINATION "${CMAKE_BINARY_DIR}/data")