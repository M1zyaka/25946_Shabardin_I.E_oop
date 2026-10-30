cmake_minimum_required(VERSION 3.14 FATAL_ERROR)
project(lesson5_level2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Уровень II: библиотека собирается в собственной поддиректории.
add_subdirectory(lib)
add_executable(main main.cpp)
target_link_libraries(main PRIVATE average)
