# Новые CMake сохраняют время распаковки скачанного архива.
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(average_tests average_tests.cpp)
target_link_libraries(average_tests PRIVATE average GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(average_tests)
