cmake_minimum_required(VERSION 3.16)
project(DataStructures LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_EXPORT_COMPILE_COMMANDS True)
set(CMAKE_CXX_FLAGS "-g -Wall")

add_subdirectory(custom_concepts)
add_subdirectory(linked_list)
add_subdirectory(dynamic_array)
add_subdirectory(bst)
add_subdirectory(rbt)
add_subdirectory(binary_heap)
