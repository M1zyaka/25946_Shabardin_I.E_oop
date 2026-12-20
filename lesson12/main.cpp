#include "CargoRobot.h"
#include <iostream>

/**
 * @mainpage Задание 12. Полиморфизм роботов
 *
 * В массиве указателей Robot* каждый объект сохраняет свой тип,
 * поэтому виртуальный вызов move() выбирает его реализацию.
 * В массиве объектов QuadrupedRobot потомки копируются со срезкой.
 * У всех элементов остаётся базовый способ движения.
 */
int main()
{
    QuadrupedRobot first("Zhora", 90);
    CargoRobot second("Kesha", 80, 12.5);
    AutonomousCargoRobot third("Max", 70, 8.5, 40.0);

    std::cout << "\nPOLYMORPHIC CALLS\n";
    Robot* const robots[]{&first, &second, &third};
    for (Robot* robot : robots) {
        robot->move();
    }

    std::cout << "\nCOPIES BY VALUE\n";
    QuadrupedRobot copies[]{first, second, third};
    for (QuadrupedRobot& robot : copies) {
        robot.move();
    }

    return 0;
}
