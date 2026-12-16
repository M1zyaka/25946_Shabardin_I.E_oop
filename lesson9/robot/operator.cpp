#include "operator.h"
#include "QuadrupedRobot.h"


void Operator::changeBattery(QuadrupedRobot& robot, int battery)
{
    robot.batteryLevel = battery;
}
void Operator::changeCommand(QuadrupedRobot& robot, std::string command)
{
    robot.currentCommand = command;
}