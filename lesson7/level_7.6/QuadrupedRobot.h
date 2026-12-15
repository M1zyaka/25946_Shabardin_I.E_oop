#pragma once
#include <iostream>
#include <string>

template <typename T>
class QuadrupedRobot {
private:
    static unsigned liveCount;
    static std::string nameclass;

    const std::string id;//id закрплен за роботом, поэтому const
    std::string name;
    T batteryLevel;
    std:: string currentCommand;
    double distanceToday;
    double* distanceHistory;

    static std::string generateId() { //статик относится ко всему классу. не нужен отдельный объект робота
        static unsigned long long nextId = 1;//сохраняется между вызовами
        return "robot-" + std::to_string(nextId++);
    };

    void normalize();
    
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
    QuadrupedRobot(std::string name, T batteryLevel)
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
    QuadrupedRobot(const QuadrupedRobot& other)//конст тк мы не изменяем источник, а только читаем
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


    //берем амперсанды первый чтоб функция вернула само измененное first.
    //второй нужен чтоб работать с самим роботом second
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

    return *this;
    }

    //деструктор. унчитожает память массивов для расстояния полсдение 10 дней
    ~QuadrupedRobot()
    {
        --liveCount;
        delete[] distanceHistory;
        std::cout <<"destructor: " << id <<  " | robots alive:" << liveCount << '\n';
    }

    //геттеры. читают значения
    std::string getName() const;//только чтение, поэтому конст
        
    T getBattery() const;//только чтение, поэтому конст

    std::string Getid() const;//только чтение, поэтому конст
    
    //сеттеры. меняют значения
    void setName(std::string NewName);

    void setBattery(T battery);


};
template <typename T>
void QuadrupedRobot<T>::normalize()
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

template <typename T>
std::string QuadrupedRobot<T>::getName() const {
    return name;
}

template <typename T>
T QuadrupedRobot<T>::getBattery() const {
    return batteryLevel;
}

template <typename T>
std::string QuadrupedRobot<T>::Getid() const {
    return id;
}

template <typename T>
void QuadrupedRobot<T>::setName(std::string NewName)
    {
        name = NewName;
        normalize();
    }

template <typename T>
void QuadrupedRobot<T>::setBattery(T battery)
    {
        batteryLevel = battery;
        normalize();
    }