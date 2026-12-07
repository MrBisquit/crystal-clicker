cmake_minimum_required(VERSION 3.15)

project(crystalclicker LANGUAGES C CXX)

set(CMAKE_C_STANDARD 99)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_C_STANDARD_REQUIRED ON)

include(FetchContent)

# Fetch Raylib
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 6.2
)
FetchContent_MakeAvailable(raylib)

# Set output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/lib)

set(BINARY_DIR ${CMAKE_SOURCE_DIR}/bin)

# Set up paths
set(INCLUDE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/include")

# Include subdirectories
add_subdirectory(src)