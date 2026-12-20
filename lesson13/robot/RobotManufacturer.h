#pragma once

#include "Robot.h"
#include <memory>
#include <string>

class RobotManufacturer {
private:
    std::string name;
    unsigned price;
    std::string productionDate;

public:
    RobotManufacturer(const std::string& name, unsigned price, const std::string& productionDate);
    virtual ~RobotManufacturer() = default;

    // Конкретный тип выбирает производитель, владение роботом получает вызывающий код.
    virtual std::unique_ptr<Robot> createRobot(const std::string& robotName) const = 0;

    void printOffer(const std::string& robotName) const;
};

class QuadrupedRobotManufacturer : public RobotManufacturer {
public:
    using RobotManufacturer::RobotManufacturer;
    std::unique_ptr<Robot> createRobot(const std::string& robotName) const override;
};

class CargoRobotManufacturer : public RobotManufacturer {
public:
    using RobotManufacturer::RobotManufacturer;
    std::unique_ptr<Robot> createRobot(const std::string& robotName) const override;
};

class AutonomousCargoRobotManufacturer : public RobotManufacturer {
public:
    using RobotManufacturer::RobotManufacturer;
    std::unique_ptr<Robot> createRobot(const std::string& robotName) const override;
};
