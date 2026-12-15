#include "QuadrupedRobot.h"
#include <iostream>
#include <string>
#include <limits>

unsigned QuadrupedRobot::liveCount = 0;
std::string QuadrupedRobot::nameclass = "QuadrupedRobot";

int main()
{
    QuadrupedRobot first;
    std::cout << "Write battery charge" << std::endl;
    while(true)
      {
            int charge;
            if(std::cin >> charge)
            {

                  try
                  {
                        first.setBattery(charge);
                        std::cout <<"battery: " << first.getBattery() << std::endl;
                        break;
                  }
                  catch(const std::out_of_range& error)
                  {
                        std::cout << error.what() << std::endl;
                  }
            }
            else 
            {     
                  std::cin.clear();//убираем флаг ошибки чтения
                  std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');//убираем во входном потоке символы кроме чисел
                  std::cout<<"write only numbers" << std::endl;
            }
      }
      
      

    return 0;
}
