add_library(robot STATIC
    Robot.h
    QuadrupedRobot.cpp
    QuadrupedRobot.h
    CargoRobot.cpp
    CargoRobot.h
    RobotManufacturer.cpp
    RobotManufacturer.h
)

target_include_directories(robot PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
