#include "QuadrupedRobot.h"
#include "DeliveryRobot.h"
#include <iostream>

int main()
{
    std::cout << std::boolalpha;
    QuadrupedRobot first("Zhora", 90);
    std::cout << first.getName() << ' ' << first.getBattery() << "%\n\n";

    std::cout << "DELIVERY ROBOT\n";
    DeliveryRobot second("Kesha", 50, 10);
    std::cout << second.getName() << " can carry 6 kg: " << second.canCarry(6) << '\n';
    std::cout << second.getName() << " can carry 12 kg: " << second.canCarry(12) << "\n\n";

    std::cout << "EXPRESS DELIVERY ROBOT\n";
    ExpressDeliveryRobot third("Tom", 40, 10);
    std::cout << "Can carry 8 kg: " << third.canCarry(8) << '\n';
    std::cout << "Can deliver 8 kg with 40% battery: " << third.canDeliverExpress(8) << '\n';

    ExpressDeliveryRobot fourth("Max", 60, 10);
    std::cout << "Can deliver 8 kg with 60% battery: " << fourth.canDeliverExpress(8) << '\n';

    return 0;
}
