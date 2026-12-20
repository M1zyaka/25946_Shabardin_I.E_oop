#pragma once

#include "QuadrupedRobot.h"
#include <string>

class CargoRobot : public virtual QuadrupedRobot {
private:
    double cargoWeight;

public:
    CargoRobot(const std::string& name, int batteryLevel, double cargoWeight);
    double getCargoWeight() const;
};

class AutonomousRobot : public virtual QuadrupedRobot {
private:
    double autonomousRange;

public:
    AutonomousRobot(const std::string& name, int batteryLevel, double autonomousRange);
    double getAutonomousRange() const;
};

class AutonomousCargoRobot : public CargoRobot, public AutonomousRobot {
public:
    AutonomousCargoRobot(const std::string& name, int batteryLevel,
                         double cargoWeight, double autonomousRange);
};
