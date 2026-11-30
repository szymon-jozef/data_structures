add_library(rbt_lib INTERFACE)

target_include_directories(rbt_lib
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

add_executable(rbt main.cpp)

target_link_libraries(rbt
    PRIVATE
        rbt_lib
        custom_concepts
)
