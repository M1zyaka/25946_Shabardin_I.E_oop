#pragma once
#include "Robot.h"
#include <string>

/// Квадропедальный робот с базовым способом движения.
class QuadrupedRobot : public Robot {
private:
    static unsigned liveCount;
    static std::string nameclass;
    const std::string id;
    std::string name;
    int batteryLevel;
    std::string currentCommand;
    double distanceToday;
    double* distanceHistory;

    static std::string generateId();
    void normalize();

public:
    QuadrupedRobot();
    QuadrupedRobot(std::string name, int batteryLevel);
    QuadrupedRobot(const QuadrupedRobot& other);
    QuadrupedRobot(QuadrupedRobot&& other);
    ~QuadrupedRobot() override;

    QuadrupedRobot& operator=(const QuadrupedRobot& other);
    QuadrupedRobot& operator=(QuadrupedRobot&& other);

    std::string getName() const;
    int getBattery() const;
    std::string Getid() const;
    std::string getCommand() const;
    double getDistance() const;
    double getHistory(int index) const;

    void setName(std::string NewName);
    void setBattery(int battery);

    void move() override;

};
