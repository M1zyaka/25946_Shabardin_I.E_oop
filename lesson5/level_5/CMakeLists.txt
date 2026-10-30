cmake_minimum_required(VERSION 3.14 FATAL_ERROR)
project(lesson5_level5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Уровень V: шаблоны определены в заголовке INTERFACE-библиотеки.
add_subdirectory(lib)
add_executable(main main.cpp)
target_link_libraries(main PRIVATE average)

option(BUILD_TESTS "Build library tests" ON)
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
