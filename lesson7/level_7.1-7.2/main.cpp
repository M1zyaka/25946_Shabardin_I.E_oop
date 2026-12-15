#include "QuadrupedRobot.h"
#include <iostream>

unsigned QuadrupedRobot::liveCount = 0;
std::string QuadrupedRobot::nameclass = "QuadrupedRobot";

int main()
{
    QuadrupedRobot first;
    QuadrupedRobot second ("Zhora", 90);
    QuadrupedRobot third(second);
    first = second;

    std::cout<<"\n";

    QuadrupedRobot test("",150);
    std::cout << test.getName() << " "
          << test.getBattery() << '\n';

    test.setName("jim");
    test.setBattery(80);
    std::cout << test.getName() << " "
          << test.getBattery() << '\n';
    return 0;
}
