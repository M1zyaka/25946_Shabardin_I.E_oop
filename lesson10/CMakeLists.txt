cmake_minimum_required(VERSION 3.14)
project(lesson10 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Подключаем библиотеку с классом робота
add_subdirectory(robot)

add_executable(robot_demo main.cpp)
target_link_libraries(robot_demo PRIVATE robot)

# При BUILD_TESTS=OFF собираем только библиотеку и main
option(BUILD_TESTS "Build robot tests" ON)
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
