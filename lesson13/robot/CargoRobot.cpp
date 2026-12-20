#include "CargoRobot.h"
#include <iostream>

CargoRobot::CargoRobot(const std::string& name, int batteryLevel, double cargoWeight)
    : QuadrupedRobot(name, batteryLevel), cargoWeight(cargoWeight)
{
}

double CargoRobot::getCargoWeight() const
{
    return cargoWeight;
}

void CargoRobot::move()
{
    std::cout << getName() << " carries " << cargoWeight << " kg of cargo\n";
}

AutonomousCargoRobot::AutonomousCargoRobot(const std::string& name, int batteryLevel,
                                           double cargoWeight, double autonomousRange)
    : CargoRobot(name, batteryLevel, cargoWeight), autonomousRange(autonomousRange)
{
}

double AutonomousCargoRobot::getAutonomousRange() const
{
    return autonomousRange;
}

void AutonomousCargoRobot::move()
{
    std::cout << getName() << " moves autonomously with " << getCargoWeight()
              << " kg of cargo. Range: " << autonomousRange << " km\n";
}
