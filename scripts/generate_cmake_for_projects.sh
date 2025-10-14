#!/bin/bash

# This script automates the creation of CMakeLists.txt for sub-projects.
# It iterates through subdirectories of the project root. If a directory
# contains a 'src' folder, it will:
# 1. Generate a new CMakeLists.txt in that directory.
#    - This CMakeLists.txt configures each .cpp file in 'src' as a separate executable.
# 2. Add the project directory to the top-level CMakeLists.txt to include it in the main build.

set -euo pipefail

PROJECT_ROOT="/home/bharthu/repos/github/rbk-cpp-projects"
TOP_LEVEL_CMAKE="${PROJECT_ROOT}/CMakeLists.txt"

echo "Scanning for projects to configure in ${PROJECT_ROOT}..."
echo "----------------------------------------------------"

# Find all subdirectories, excluding 'build' and '.git'
find "${PROJECT_ROOT}" -mindepth 1 -type d \( -name "build" -o -name ".git" \) -prune -o -print | while read -r dir; do
    # Check if a 'src' directory exists
    if [ -d "${dir}/src" ]; then
        CMAKE_FILE="${dir}/CMakeLists.txt"
        PROJECT_NAME=$(basename "${dir}")
        
        echo "Found project with 'src' directory: ${dir}"
        
        # Create the CMakeLists.txt for the sub-project
        echo "  -> Generating ${CMAKE_FILE}"
        cat > "${CMAKE_FILE}" << EOF
# Minimum CMake version
cmake_minimum_required(VERSION 3.14)

# Project Name: ${PROJECT_NAME}
project(${PROJECT_NAME} LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find all .cpp files in the src directory
file(GLOB_RECURSE SOURCES "src/*.cpp")

# Create a separate executable for each source file
foreach(SOURCE_FILE \${SOURCES})
    get_filename_component(EXECUTABLE_NAME \${SOURCE_FILE} NAME_WE)
    add_executable(\${EXECUTABLE_NAME} \${SOURCE_FILE})
endforeach()
EOF

        # Add this project to the top-level CMakeLists.txt if it's not already there
        RELATIVE_PATH="${dir#${PROJECT_ROOT}/}"
        if ! grep -q "add_subdirectory(${RELATIVE_PATH})" "${TOP_LEVEL_CMAKE}"; then
            echo "  -> Registering project in top-level CMakeLists.txt"
            echo "add_subdirectory(${RELATIVE_PATH})" >> "${TOP_LEVEL_CMAKE}"
        fi
        echo ""
    fi
done

echo "----------------------------------------------------"
echo "CMake generation complete."
echo "You can now run cmake and make from your build directory."
