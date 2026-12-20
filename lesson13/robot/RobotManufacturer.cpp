#include "RobotManufacturer.h"
#include "CargoRobot.h"
#include <iostream>

RobotManufacturer::RobotManufacturer(const std::string& name, unsigned price,
                                     const std::string& productionDate)
    : name(name), price(price), productionDate(productionDate)
{
}

void RobotManufacturer::printOffer(const std::string& robotName) const
{
    std::unique_ptr<Robot> robot = createRobot(robotName);

    std::cout << "Manufacturer: " << name << '\n'
              << "Price: " << price << " RUB\n"
              << "Production date: " << productionDate << '\n'
              << "Movement demo: ";
    robot->move();
}

std::unique_ptr<Robot> QuadrupedRobotManufacturer::createRobot(const std::string& robotName) const
{
    return std::make_unique<QuadrupedRobot>(robotName, 90);
}

std::unique_ptr<Robot> CargoRobotManufacturer::createRobot(const std::string& robotName) const
{
    return std::make_unique<CargoRobot>(robotName, 80, 12.5);
}

std::unique_ptr<Robot> AutonomousCargoRobotManufacturer::createRobot(const std::string& robotName) const
{
    return std::make_unique<AutonomousCargoRobot>(robotName, 70, 8.5, 40.0);
}
