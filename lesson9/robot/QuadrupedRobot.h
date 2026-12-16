#pragma once
#include "operator.h"
#include <string>

class QuadrupedRobot {
private:
    static unsigned liveCount;
    static std::string nameclass;
    const std::string id; // ID закреплён за роботом, поэтому const
    std::string name;
    int batteryLevel;
    std::string currentCommand;
    double distanceToday;
    double* distanceHistory;

    friend class Engineer;
    friend void Operator::changeBattery(QuadrupedRobot&, int);
    friend void Operator::changeCommand(QuadrupedRobot&, std::string);

    static std::string generateId();
    void normalize();
    friend void change_curCommand(QuadrupedRobot& robot, std::string command);

public:
    //конструктор по умолчанию. ничего не передаем, значения заданы заранее
    QuadrupedRobot();
    //конструктор инициализации. сами передаем имя и заряд робота
    QuadrupedRobot(std::string name, int batteryLevel);
    //конструктор копирования. создаем нового робота и копируем данные из other в него
    QuadrupedRobot(const QuadrupedRobot& other);
    //конструктор перемещения. забираем массив у other и обнуляем его указатель
    QuadrupedRobot(QuadrupedRobot&& other);
    ~QuadrupedRobot();

    QuadrupedRobot& operator=(const QuadrupedRobot& other);
    QuadrupedRobot& operator=(QuadrupedRobot&& other);

    //геттеры. читают значения
    std::string getName() const;
    int getBattery() const;
    std::string Getid() const;
    std::string getCommand() const;
    double getDistance() const;
    double getHistory(int index) const;

    //сеттеры. меняют значения
    void setName(std::string NewName);
    void setBattery(int battery);

};
