
cmake_minimum_required(VERSION 3.22)

project(My2DGame VERSION 0.1.0 LANGUAGES C CXX)

# C++ configuration
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Download and configure Raylib
include(FetchContent)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 6.2
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(raylib)

# Create our game executable
add_executable(my-2d-game
    src/test.cpp
)

# Connect Raylib to our game
target_link_libraries(my-2d-game PRIVATE raylib)

# Organize generated executable
set_target_properties(my-2d-game PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
