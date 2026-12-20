#include "CargoRobot.h"
#include <iostream>

int main()
{
    std::cout << "WITHOUT VIRTUAL INHERITANCE\n";
    {
        class CargoWithoutVirtual : public QuadrupedRobot {};
        class AutonomousWithoutVirtual : public QuadrupedRobot {};
        class RobotWithoutVirtual : public CargoWithoutVirtual, public AutonomousWithoutVirtual {};

        RobotWithoutVirtual robot;
        const QuadrupedRobot& cargoBase = static_cast<const CargoWithoutVirtual&>(robot);
        const QuadrupedRobot& autonomousBase = static_cast<const AutonomousWithoutVirtual&>(robot);

        // Прямой вызов robot.Getid() неоднозначен, поэтому указываем ветку.
        std::cout << "Cargo base ID: " << cargoBase.Getid() << '\n';
        std::cout << "Autonomous base ID: " << autonomousBase.Getid() << '\n';
    }

    std::cout << "\nWITH VIRTUAL INHERITANCE\n";
    {
        AutonomousCargoRobot robot("Zhora", 90, 12.5, 40.0);
        const QuadrupedRobot& cargoBase = static_cast<const CargoRobot&>(robot);
        const QuadrupedRobot& autonomousBase = static_cast<const AutonomousRobot&>(robot);

        std::cout << "Cargo base ID: " << cargoBase.Getid() << '\n';
        std::cout << "Autonomous base ID: " << autonomousBase.Getid() << '\n';
        std::cout << "Robot: " << robot.getName() << '\n';
        std::cout << "Cargo: " << robot.getCargoWeight() << " kg\n";
        std::cout << "Autonomous range: " << robot.getAutonomousRange() << " km\n";
    }

    return 0;
}
