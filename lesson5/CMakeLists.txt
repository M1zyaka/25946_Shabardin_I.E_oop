# 5.I. Настройка сборки и подключение библиотеки к программе.
cmake_minimum_required(VERSION 3.14 FATAL_ERROR)
project(lesson5 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 5.II. Библиотека в отдельной папке.
add_subdirectory(lib)
add_executable(main main.cpp)
target_link_libraries(main PRIVATE average)

# 5.III, 5.IV. Тесты и опция их сборки.
option(BUILD_TESTS "Build tests" ON)
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
