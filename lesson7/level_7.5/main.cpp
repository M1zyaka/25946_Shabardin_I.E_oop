#include "QuadrupedRobot.h"
#include <iostream>

unsigned QuadrupedRobot::liveCount = 0;
std::string QuadrupedRobot::nameclass = "QuadrupedRobot";

int main()
{
    QuadrupedRobot first;
    
    std::cin >> first;
    std::cout << first;


    return 0;
}
