#include "QuadrupedRobot.h"
#include <iostream>
#include <utility>

int main()
{
    QuadrupedRobot first("Zhora", 90);
    first.printstate();

    std::cout << "COPY CONSTRUCTOR" << std::endl;

    QuadrupedRobot second(first);
    first.printstate();
    second.printstate();
    std::cout << std::endl;

    std::cout << "MOVE CONSTRUCTOR" << std::endl;

    QuadrupedRobot third(std::move(first));
    first.printstate();
    third.printstate();
    std::cout << std::endl;

    std::cout << "COPY ASSIGNMENT" << std::endl;

    second.setBattery(70);
    third = second;
    second.printstate();
    third.printstate();
    std::cout << std::endl;

    std::cout << "MOVE ASSIGNMENT" << std::endl;
    second.setBattery(50);
    third = std::move(second);
    second.printstate();
    third.printstate();




    
    
    return 0;
}
