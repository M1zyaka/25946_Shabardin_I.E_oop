cmake_minimum_required(VERSION 3.14)
project(lesson14 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(house)

add_executable(house_demo main.cpp)
target_link_libraries(house_demo PRIVATE house)

option(BUILD_TESTS "Build house tests" ON)
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
