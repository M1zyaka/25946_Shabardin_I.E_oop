#include "QuadrupedRobot.h"

#include <iostream>
#include <utility>

unsigned QuadrupedRobot::liveCount = 0;
std::string QuadrupedRobot::nameclass = "QuadrupedRobot";

std::string QuadrupedRobot::generateId()
{
    static unsigned long long nextId = 1; // Сохраняется между вызовами
    return "robot-" + std::to_string(nextId++);
}

void QuadrupedRobot::normalize()
{
    if (name.empty()) {
        name = "Robot";
    }
    if (batteryLevel < 0) {
        batteryLevel = 0;
    }
    if (batteryLevel > 100) {
        batteryLevel = 100;
    }
    if (distanceToday < 0.0) {
        distanceToday = 0.0;
    }

    for (int i = 0; i < 10; ++i) {
        if (distanceHistory[i] < 0.0) {
            distanceHistory[i] = 0.0;
        }
    }
}

// Конструктор по умолчанию
QuadrupedRobot::QuadrupedRobot()
    : id(generateId()),
      name("Robot"),
      batteryLevel(100),
      currentCommand("stop"),
      distanceToday(0.0),
      distanceHistory(new double[10]{})
{
    ++liveCount;
    std::cout << "default constructor: " << id << "| robots alive:" << liveCount << '\n';
}

// Конструктор с параметрами
QuadrupedRobot::QuadrupedRobot(std::string name, int batteryLevel)
    : id(generateId()),
      name(name),
      batteryLevel(batteryLevel),
      currentCommand("stop"),
      distanceToday(0.0),
      distanceHistory(new double[10]{})
{
    normalize();
    ++liveCount;
    std::cout << "initialization constructor: " << id << " | robots alive:" << liveCount << '\n';
}

// Конструктор копирования
QuadrupedRobot::QuadrupedRobot(const QuadrupedRobot& other)
    : id(generateId()),
      name(other.name),
      batteryLevel(other.batteryLevel),
      currentCommand(other.currentCommand),
      distanceToday(other.distanceToday),
      distanceHistory(new double[10]{})
{
    ++liveCount;
    for (int i = 0; i < 10; ++i) {
        distanceHistory[i] = other.distanceHistory[i];
    }
    std::cout << "copy constructor: " << id << ", copied from: " << other.id
              << " | robots alive:" << liveCount << '\n';
}

// Конструктор перемещения
QuadrupedRobot::QuadrupedRobot(QuadrupedRobot&& other)
    : id(generateId()),
      name(std::move(other.name)),
      batteryLevel(other.batteryLevel),
      currentCommand(std::move(other.currentCommand)),
      distanceToday(other.distanceToday),
      distanceHistory(other.distanceHistory)
{
    other.distanceHistory = nullptr;
    ++liveCount;
    std::cout << "move constructor: " << id << ", moved from" << other.id
              << "| live robots: " << liveCount << std::endl;
}

QuadrupedRobot::~QuadrupedRobot()
{
    --liveCount;
    delete[] distanceHistory;
    std::cout << "destructor: " << id << " | robots alive:" << liveCount << '\n';
}

// Копирующее присваивание
QuadrupedRobot& QuadrupedRobot::operator=(const QuadrupedRobot& other)
{
    std::cout << "copy assignment: " << id << ", copied from:" << other.id
              << " | robots alive:" << liveCount << "\n";
    if (this == &other) {
        return *this;
    }
    name = other.name;
    batteryLevel = other.batteryLevel;
    currentCommand = other.currentCommand;
    distanceToday = other.distanceToday;
    for (int i = 0; i < 10; ++i) {
        distanceHistory[i] = other.distanceHistory[i];
    }
    return *this;
}

// Присваивание с перемещением
QuadrupedRobot& QuadrupedRobot::operator=(QuadrupedRobot&& other)
{
    std::cout << "move assignment: " << id << ", moved from:" << other.id
              << " | robots alive:" << liveCount << "\n";
    if (this == &other) {
        return *this;
    }
    name = std::move(other.name);
    batteryLevel = other.batteryLevel;
    currentCommand = std::move(other.currentCommand);
    distanceToday = other.distanceToday;

    delete[] distanceHistory;
    distanceHistory = other.distanceHistory;
    other.distanceHistory = nullptr;
    return *this;
}

// Геттеры
std::string QuadrupedRobot::getName() const
{
    return name;
}

int QuadrupedRobot::getBattery() const
{
    return batteryLevel;
}

std::string QuadrupedRobot::Getid() const
{
    return id;
}

std::string QuadrupedRobot::getCommand() const
{
    return currentCommand;
}

double QuadrupedRobot::getDistance() const
{
    return distanceToday;
}

double QuadrupedRobot::getHistory(int index) const
{
    return distanceHistory[index];
}

// Сеттеры
void QuadrupedRobot::setName(std::string NewName)
{
    name = NewName;
    normalize();
}

void QuadrupedRobot::setBattery(int battery)
{
    batteryLevel = battery;
    normalize();
}


void change_curCommand(QuadrupedRobot& robot, std::string command)
{
    robot.currentCommand = command;
}
