#include "QuadrupedRobot.h"
#include <iostream>
#include <typeinfo>

template <typename T>
unsigned QuadrupedRobot<T>::liveCount = 0;
template <typename T>
std::string QuadrupedRobot<T>::nameclass = "QuadrupedRobot";

int main()
{
    QuadrupedRobot<int> first("Zhora", 90);
    QuadrupedRobot<double> second("Bob", 80.8);



      std::cout<< first.getBattery() << typeid(first.getBattery()).name() << "\n";
      std::cout<< second.getBattery() << typeid(second.getBattery()).name() << "\n";

    return 0;
}
