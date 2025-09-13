cmake_minimum_required(VERSION 3.14)
project(matching_engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---- Engine library ----
add_library(matching_engine
    src/order_book.cpp
    src/journal.cpp
)
target_include_directories(matching_engine PUBLIC include)

# ---- Demo executable ----
add_executable(matching_engine_demo src/main.cpp)
target_link_libraries(matching_engine_demo PRIVATE matching_engine)

# ---- Tests ----
enable_testing()
find_package(Catch2 3 REQUIRED)

add_executable(matching_engine_tests
    tests/order_book_tests.cpp
)
target_link_libraries(matching_engine_tests
    PRIVATE
        matching_engine
        Catch2::Catch2WithMain
)

include(Catch)
catch_discover_tests(matching_engine_tests)
