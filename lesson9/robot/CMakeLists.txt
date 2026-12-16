add_library(robot STATIC
    QuadrupedRobot.cpp
    QuadrupedRobot.h
    engineer.cpp
    engineer.h
    operator.cpp
    operator.h
    station.h
)

# main и тесты смогут подключать QuadrupedRobot.h по имени
target_include_directories(robot PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
