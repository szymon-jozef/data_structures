add_library(binary_heap_lib INTERFACE)

target_include_directories(binary_heap_lib
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

add_executable(binary_heap main.cpp)

target_link_libraries(binary_heap
    PRIVATE
        custom_concepts
        dynamic_array_lib
)

