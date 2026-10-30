add_library(average STATIC average.h average.cpp)
target_include_directories(average PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
