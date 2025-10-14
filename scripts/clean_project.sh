#!/bin/bash

# This script cleans the project directory by deleting executables and object files.

set -euo pipefail

PROJECT_ROOT="/home/bharthu/repos/github/rbk-cpp-projects"

echo "Starting cleanup in ${PROJECT_ROOT}"
echo "-------------------------------------"

# Find and delete all object files (.o)
echo "Deleting object files (*.o)..."
find "${PROJECT_ROOT}" -type f -name "*.o" -print -delete
echo "Done."
echo ""

# Find and delete all files with execute permissions.
# This is a common way to identify compiled executables on Linux.
echo "Deleting executable files..."
find "${PROJECT_ROOT}" -type f -executable -not -name "*.sh" -print -delete
echo "Done."
echo "-------------------------------------"
echo "Cleanup complete."
