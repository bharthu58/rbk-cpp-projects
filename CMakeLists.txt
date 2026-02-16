# Minimum CMake version
cmake_minimum_required(VERSION 3.14)

# Top-level Project Name
project(rbk_cpp_projects)

#add_subdirectory(order-books)
add_subdirectory(asio_onload_test)
add_subdirectory(stl_containers)
add_subdirectory(concurrency)
add_subdirectory(c++20-features)
add_subdirectory(c++11-features)
add_subdirectory(matching-engines/matching-engine-v1)
add_subdirectory(matching-engines/matching-engine-v1/tests)
add_subdirectory(matching-engines/matching-engine-v2)
add_subdirectory(smoke-test)
add_subdirectory(network)
add_subdirectory(c++17-core-features)
