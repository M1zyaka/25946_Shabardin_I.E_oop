#include "engineer.h"
#include "QuadrupedRobot.h"

void Engineer::changeName(QuadrupedRobot& robot, std::string name)
{
    robot.name = name;
}
void Engineer::changeBattery(QuadrupedRobot& robot, int battery)
{
    robot.batteryLevel = battery;
}
void Engineer::changeCommand(QuadrupedRobot& robot, std::string Command)
{
    robot.currentCommand = Command;
}
void Engineer::changeDistance(QuadrupedRobot& robot, double distance)
{
    robot.distanceToday = distance;
}
void Engineer::changeHistory(QuadrupedRobot& robot, int index, double distance)
{
    robot.distanceHistory[index] = distance;
}