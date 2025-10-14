# Minimum CMake version
cmake_minimum_required(VERSION 3.14)

# Project Name: matching-engine-v1
project(matching-engine-v1 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED OFF)

# ---- Engine library ----
add_library(matching_engine_lib
    src/order_book.cpp
    src/journal.cpp
)

target_include_directories(matching_engine_lib PUBLIC include)

# ---- Demo executable ----
add_executable(matching_engine_demo src/main.cpp)
target_link_libraries(matching_engine_demo PRIVATE matching_engine_lib)

# ---- Tests ----
enable_testing()
find_package(Catch2 3 REQUIRED)

add_executable(matching_engine_tests
    tests/order_book_tests.cpp # Assumes test file exists
)

target_link_libraries(matching_engine_tests
    PRIVATE
        matching_engine_lib
        Catch2::Catch2WithMain
)

include(Catch)
catch_discover_tests(matching_engine_tests)
