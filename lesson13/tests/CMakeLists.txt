if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    URL_HASH SHA256=f179ec217f9b3b3f3c6e8b02d3e7eda997b49e4ce26d6b235c9053bec9c0bf9f
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(robot_tests robot_tests.cpp manufacturer_tests.cpp)
target_link_libraries(robot_tests PRIVATE robot GTest::gtest_main)

# Регистрируем каждый тест отдельно в CTest
include(GoogleTest)
gtest_discover_tests(robot_tests)
