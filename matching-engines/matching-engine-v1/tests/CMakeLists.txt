# Minimum CMake version
cmake_minimum_required(VERSION 3.14)

# Project Name: tests
project(tests LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find all .cpp files in the src directory
file(GLOB_RECURSE SOURCES "src/*.cpp")

# Create a separate executable for each source file
foreach(SOURCE_FILE ${SOURCES})
    get_filename_component(EXECUTABLE_NAME ${SOURCE_FILE} NAME_WE)
    add_executable(${EXECUTABLE_NAME} ${SOURCE_FILE})
endforeach()
