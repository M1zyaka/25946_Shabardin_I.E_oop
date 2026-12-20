#include "RobotManufacturer.h"
#include <iostream>
#include <string>

int main()
{
    QuadrupedRobotManufacturer first("Quadruped Works", 120000, "2026-11-27");
    CargoRobotManufacturer second("Cargo Works", 180000, "2026-11-28");
    AutonomousCargoRobotManufacturer third("Autonomous Works", 250000, "2026-11-29");

    struct Order {
        const RobotManufacturer& manufacturer;
        std::string robotName;
    };

    const Order orders[]{{first, "Zhora"}, {second, "Kesha"}, {third, "Max"}};
    for (const Order& order : orders) {
        order.manufacturer.printOffer(order.robotName);
        std::cout << '\n';
    }

    return 0;
}
