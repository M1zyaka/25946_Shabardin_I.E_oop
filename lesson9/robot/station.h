#pragma once
#include "QuadrupedRobot.h"
#include <iostream>

/*при создании станции автоматические создаются два робота, т.к. они поля класса.
сначало вызываются конструкторы роботов затем конструктор станции
при выходе из блока сначало выполняется деструктор станции, потом деструкторы роботов
время жизни роботов зависит от времени жизни станции*/
class CompositionStation {
    private:
    QuadrupedRobot first;
    QuadrupedRobot second;

    public:
    CompositionStation()
    {
        std::cout << "ComositionStation created\n";
    }

    ~CompositionStation()
    {
        std::cout << "CompositionStation destroyed\n";
    }
};

/*при создании станции новые роботы не создаются, т.к. поля класса являются ссылками на уже существующих роботов
при выходе из блока уничтожается только станция
роботы живут дальше т.к. были созданы независимо от станции*/
class AggregationStation {
    private:
    QuadrupedRobot& first;
    QuadrupedRobot& second;

    public:
    AggregationStation(QuadrupedRobot& a, QuadrupedRobot& b)
    : first(a), second(b)
    {
        std::cout << "AggregationStation created\n";
    }

    ~AggregationStation()
    {
        std::cout << "AggregationStation destroyed\n";
    }
};