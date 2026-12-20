add_library(house STATIC HouseBuilder.cpp HouseBuilder.h)
target_include_directories(house PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
