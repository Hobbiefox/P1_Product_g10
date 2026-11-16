cmake_minimum_required(VERSION 3.14)
project(Handin4 C)
set(CMAKE_C_STANDARD 11)

# Include dependencies
include(cmake/mtest.cmake)

add_subdirectory(src)
enable_testing()
add_subdirectory(test)
