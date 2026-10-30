cmake_minimum_required(VERSION 3.14 FATAL_ERROR)
project(lesson5_level4 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(lib)
add_executable(main main.cpp)
target_link_libraries(main PRIVATE average)

# Уровень IV: при OFF GoogleTest не скачивается и тесты не собираются.
option(BUILD_TESTS "Build library tests" ON)
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
