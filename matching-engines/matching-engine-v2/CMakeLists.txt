# Minimum CMake version
cmake_minimum_required(VERSION 3.14)

# Project Name: matching-engine-v2
project(matching-engine-v2 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED OFF)

add_executable(matching-engine-v2
    src/common.cpp 
    src/engine.cpp 
    src/main.cpp 
)

# Add private include directories
target_include_directories(matching-engine-v2 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Add a subdirectory for testing
add_subdirectory(tests)
