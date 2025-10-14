#!/bin/bash

# This script organizes C++ project folders by moving source files into a 'src' directory.
# It iterates through all subdirectories of the project root. If a directory contains
# .cpp files at its top level and does not have a 'src' subdirectory, it will:
# 1. Create a 'src' directory.
# 2. Move all .cpp files into the new 'src' directory.

set -euo pipefail

PROJECT_ROOT="/home/bharthu/repos/github/rbk-cpp-projects"

echo "Scanning for projects to organize in ${PROJECT_ROOT}..."
echo "----------------------------------------------------"

# Find all subdirectories within the project root
find "${PROJECT_ROOT}" -type d | while read -r dir; do
    # Check if there are any .cpp files directly inside this directory
    if ls "${dir}"/*.cpp &> /dev/null; then
        # Check if a 'src' directory does NOT exist
        if [ ! -d "${dir}/src" ]; then
            echo "Organizing project in: ${dir}"
            echo "  - Creating 'src' directory."
            mkdir "${dir}/src"
            echo "  - Moving .cpp files to 'src/'."
            mv "${dir}"/*.cpp "${dir}/src/"
        fi
    fi
done

echo "----------------------------------------------------"
echo "Project organization complete."
