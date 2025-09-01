cmake_minimum_required(VERSION 3.15)
project(embedded_utils C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_EXTENSIONS OFF)

add_library(embutil STATIC
    src/debounce.c
)
target_include_directories(embutil PUBLIC include)

add_executable(test_debounce tests/test_debounce.c)
target_include_directories(test_debounce PRIVATE include)
target_link_libraries(test_debounce PRIVATE embutil)
