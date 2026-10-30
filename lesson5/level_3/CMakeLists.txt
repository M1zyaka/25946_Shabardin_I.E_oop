cmake_minimum_required(VERSION 3.14 FATAL_ERROR)
project(lesson5_level3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(lib)
add_executable(main main.cpp)
target_link_libraries(main PRIVATE average)

# Уровень III: тесты подключены всегда.
enable_testing()
add_subdirectory(tests)
