#include "CargoRobot.h"

CargoRobot::CargoRobot(const std::string& name, int batteryLevel, double cargoWeight)
    : QuadrupedRobot(name, batteryLevel), cargoWeight(cargoWeight)
{
}

double CargoRobot::getCargoWeight() const
{
    return cargoWeight;
}

AutonomousRobot::AutonomousRobot(const std::string& name, int batteryLevel, double autonomousRange)
    : QuadrupedRobot(name, batteryLevel), autonomousRange(autonomousRange)
{
}

double AutonomousRobot::getAutonomousRange() const
{
    return autonomousRange;
}

AutonomousCargoRobot::AutonomousCargoRobot(const std::string& name, int batteryLevel,
                                           double cargoWeight, double autonomousRange)
    // Общего виртуального предка инициализирует самый производный класс.
    : QuadrupedRobot(name, batteryLevel),
      CargoRobot(name, batteryLevel, cargoWeight),
      AutonomousRobot(name, batteryLevel, autonomousRange)
{
}
