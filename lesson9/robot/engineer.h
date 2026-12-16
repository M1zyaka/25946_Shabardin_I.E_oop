#pragma once
#include <string>
class QuadrupedRobot;

class Engineer {
    public:
    void changeName(QuadrupedRobot& robot, std::string name);
    void changeBattery(QuadrupedRobot& robot, int battery);
    void changeCommand(QuadrupedRobot& robot, std::string command);
    void changeDistance(QuadrupedRobot& robot, double distance);
    void changeHistory(QuadrupedRobot& robot, int index, double distance);
};
