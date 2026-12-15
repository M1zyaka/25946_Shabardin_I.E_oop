#include "QuadrupedRobot.h"
#include <iostream>

unsigned QuadrupedRobot::liveCount = 0;
std::string QuadrupedRobot::nameclass = "QuadrupedRobot";

int main(){
    std::cout << "static values: " << std::endl;
    QuadrupedRobot::print_count(); 
    std::cout << QuadrupedRobot::nameclass << std::endl;     
    std::cout << std::endl;


    std::cout << "robot creation: " << std::endl;
    QuadrupedRobot first ("Bob", 100);
    first.printrobot();
    first.print_count();
    std::cout << '\n';   
   
    std::cout << "Second robot: " << std::endl;
    QuadrupedRobot second {first};
    second.printrobot();

    second.setBattery(80);
    first.setBattery(90);
    second.printrobot();
    std::cout << '\n';


    {
        std::cout << " inside {} " << std::endl;
        QuadrupedRobot second {first};
        second.printrobot();
        second.setBattery(70);
        first.setBattery(50);
        second.printrobot();
    }


    std::cout << " outside {} " << std::endl;
    second.printrobot();


    return 0;
}
