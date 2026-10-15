# 5.III. Подключение GoogleTest 1.15.2, как в классной работе.
include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# 5.III. Сборка и регистрация тестов.
add_executable(average_tests average_tests.cpp)
target_link_libraries(average_tests PRIVATE average GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(average_tests)
