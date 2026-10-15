# 5.I. Сборка программы через CMake, стандарт C++17.
cmake_minimum_required(VERSION 3.14 FATAL_ERROR)
project(lesson5 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 5.II. Библиотека в отдельной папке.
add_subdirectory(lib)
add_executable(main main.cpp)
target_link_libraries(main PRIVATE average)

# 5.IV. При OFF GoogleTest и тесты не подключаются.
option(BUILD_TESTS "Build tests" ON)
if(BUILD_TESTS)
    # 5.III. Тесты в отдельной папке.
    enable_testing()
    add_subdirectory(tests)
endif()
