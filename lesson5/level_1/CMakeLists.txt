cmake_minimum_required(VERSION 3.14 FATAL_ERROR)
project(lesson5_level1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Уровень I: исходники библиотеки находятся рядом с main.cpp.
add_library(average STATIC average.h average.cpp)
target_include_directories(average PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(main main.cpp)
target_link_libraries(main PRIVATE average)
