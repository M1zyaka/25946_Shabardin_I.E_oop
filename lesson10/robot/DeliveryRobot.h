#pragma once

#include "QuadrupedRobot.h"
#include <string>

class DeliveryRobot : public QuadrupedRobot {
private:
    int cargoCapacity;

public:
    DeliveryRobot(const std::string& name, int batteryLevel, int cargoCapacity);
    bool canCarry(int weight) const;
};

class ExpressDeliveryRobot final : private DeliveryRobot {
public:
    using DeliveryRobot::DeliveryRobot;
    using DeliveryRobot::canCarry; // Открываем метод для вызова из main

    bool canDeliverExpress(int weight) const;
};
