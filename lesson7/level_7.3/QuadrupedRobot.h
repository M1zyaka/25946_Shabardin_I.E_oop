#pragma once
#include <iostream>
#include <string>
class QuadrupedRobot {
private:
    static unsigned liveCount;
    const std::string id;//id закрплен за роботом, поэтому const
    std::string name;
    int batteryLevel;
    std:: string currentCommand;
    double distanceToday;
    double* distanceHistory;

    static std::string generateId() { //статик относится ко всему классу. не нужен отдельный объект робота
        static unsigned long long nextId = 1;//сохраняется между вызовами
        return "robot-" + std::to_string(nextId++);
    };

    void normalize()
    {
        if (name.empty())
        {
            name = "Robot";
        }
        if (batteryLevel < 0) 
        {
            batteryLevel = 0;
        }
        if(batteryLevel > 100)
        {
            batteryLevel = 100;
        }
        if (distanceToday < 0.0) 
        {
        distanceToday = 0.0;
        }

        for (int i = 0; i < 10; ++i) 
        {
        if (distanceHistory[i] < 0.0) 
            {
            distanceHistory[i] = 0.0;
            }
        }
    }
public:
    //вызов без переменных. написаны заранее
    QuadrupedRobot()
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

        //передаем значение при инициализации
    QuadrupedRobot(std::string name, int batteryLevel)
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

    //берем источник без доп копирования
    QuadrupedRobot(const QuadrupedRobot& other)//только читаем источник, поэтому конст
        : id(generateId()),
          name(other.name),
          batteryLevel(other.batteryLevel),
          currentCommand(other.currentCommand),
          distanceToday(other.distanceToday),
          distanceHistory(new double[10]{})  
        {
        ++liveCount;
        for (int i = 0; i < 10; ++i) 
            {
            distanceHistory[i] = other.distanceHistory[i];
            }
        std::cout << "copy constructor: " << id <<", copied from: " << other.id << " | robots alive:" << liveCount << '\n';
        }


    QuadrupedRobot& operator = (const QuadrupedRobot& other) {//защита от случайного измненения в робот-источнике
        std::cout << "copy assignment: " << id
                  << ", copied from:" << other.id << " | robots alive:" << liveCount << "\n";
        
        if (this == &other) {
            return *this;
        }
        name = other.name;
        batteryLevel = other.batteryLevel;
        currentCommand = other.currentCommand;
        distanceToday = other.distanceToday;
        for (int i = 0; i < 10; ++i) 
        {
        distanceHistory[i] = other.distanceHistory[i];
        }

    return *this;//возвращаем получателя через * 
    }


    //деструктор. унчитожает память массивов для расстояния полсдение 10 дней
    ~QuadrupedRobot()
    {
        --liveCount;
        delete[] distanceHistory;
        std::cout <<"destructor: " << id <<  " | robots alive:" << liveCount << '\n';
    }

    //геттеры. читают значения
    std::string getName() const{//только чтение, поэтому конст
        return name;
    }
    int getBattery() const{//только чтение, поэтому конст
        return batteryLevel;
    }
    std::string Getid() const {//только чтение, поэтому конст
        return id;
    }
    
    
    //сеттеры. меняют значения
    void setName(std::string NewName)
    {
        name = NewName;
        normalize();
    }
    void setBattery(int battery)
    {
        batteryLevel = battery;
        normalize();
    }

    static std::string nameclass;//имя класса

    static void print_count() {//вывод живых роботов
        std::cout <<"robots alive: " << liveCount << "\n";
    }

    void printrobot() {//вывод информации для робота
        std::cout << id << " " << name << " " << batteryLevel << "\n";
        
    }

    bool operator<(const QuadrupedRobot& other) const
    {
        return batteryLevel > other.batteryLevel;
    }

};