#include "QuadrupedRobot.h"
#include "engineer.h"
#include "operator.h"
#include "station.h"
#include <iostream>
#include <utility>

int main()
{
    Operator oper;
    Engineer engineer;
    QuadrupedRobot first("Zhora", 90);

    std::cout << "FRIEND CLASS" << std::endl;
    engineer.changeName(first, "Bob");
    engineer.changeBattery(first, 80);
    engineer.changeCommand(first, "ride");
    engineer.changeDistance(first, 12.5);
    engineer.changeHistory(first, 3, 15.7);

    std::cout << first.getName() << std::endl;
    std::cout << first.getBattery() << std::endl;
    std::cout << first.getCommand() << std::endl;
    std::cout << first.getDistance() << std::endl;
    std::cout << first.getHistory(3) << std::endl;


    std::cout << "FRIEND METHODS" << std::endl;
    QuadrupedRobot second("Kesha",50);
    oper.changeBattery(second,40);
    oper.changeCommand(second,"jump");

    std::cout << second.getBattery() << std::endl;
    std::cout << second.getCommand() << std::endl << std::endl;


    std::cout << "COMPOSITION CLASS" << std::endl;
    {
    CompositionStation station1;
    }

    std::cout << std:: endl << "AGGREGATION CLASS" << std::endl;
    QuadrupedRobot third("Tom",70);
    QuadrupedRobot fourth("Max",60);
    {
    AggregationStation station2(third, fourth);
    }

    std::cout << "After station2\n";

    std::cout << third.Getid() << " " << third.getName() << '\n';
    std::cout << fourth.Getid() << " " << fourth.getName() << '\n';


    



    
    
    return 0;
}
