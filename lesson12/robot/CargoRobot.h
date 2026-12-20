#pragma once

#include "QuadrupedRobot.h"
#include <string>

/// Грузовой робот включает массу груза в сообщение о движении.
class CargoRobot : public QuadrupedRobot {
private:
    double cargoWeight;

public:
    CargoRobot(const std::string& name, int batteryLevel, double cargoWeight);
    double getCargoWeight() const;
    void move() override;
};

/// Грузовой робот с автономным режимом и собственным запасом хода.
class AutonomousCargoRobot : public CargoRobot {
private:
    double autonomousRange;

public:
    AutonomousCargoRobot(const std::string& name, int batteryLevel,
                        double cargoWeight, double autonomousRange);
    double getAutonomousRange() const;
    void move() override;
};
