#include "DeliveryRobot.h"

DeliveryRobot::DeliveryRobot(const std::string& name, int batteryLevel, int cargoCapacity)
    : QuadrupedRobot(name, batteryLevel), cargoCapacity(cargoCapacity)
{
}

bool DeliveryRobot::canCarry(int weight) const
{
    return weight > 0 && weight <= cargoCapacity;
}

bool ExpressDeliveryRobot::canDeliverExpress(int weight) const
{
    const int minBattery = 50;
    return canCarry(weight) && getBattery() >= minBattery;
}
