cmake_minimum_required(VERSION 3.14)
project(lesson6 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)

add_executable(robot_demo main.cpp)#собирает робот_демо из мэйн.спп

add_executable(robot_containers containers_demo.cpp)#создание цели для второго мейна с контейнерами



#подключение тестов
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

include(FetchContent)#загрузка модуля смэйк для подключение зависимостей 
FetchContent_Declare(#описание зависимостей
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googleTest)

#отдельная программа для запуска тестов
enable_testing()
add_executable(robot_tests robot_tests.cpp)
target_link_libraries(robot_tests PRIVATE GTest::gtest_main)
include (GoogleTest)
gtest_discover_tests(robot_tests)