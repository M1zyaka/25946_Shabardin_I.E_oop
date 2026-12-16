#pragma once
#include <string>

class QuadrupedRobot;

class Operator {
    public:
    void changeBattery(QuadrupedRobot& robot, int charge);
    void changeCommand(QuadrupedRobot& robot, std::string command);


};