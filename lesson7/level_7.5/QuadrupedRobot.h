#pragma once
#include <iostream>
#include <string>
class QuadrupedRobot {
private:
    static unsigned liveCount;
    static std::string nameclass;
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
    QuadrupedRobot(const QuadrupedRobot& other)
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
        //this укзатель, поэтому пишется так. other ссылка. поэтому через &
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
    std::string getid() const {//только чтение, поэтому конст
        return id;
    }

    int get_liveRobots() const{
        return liveCount;
    }
    std::string get_nameclass() const {
        return nameclass;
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
    

};
std::ostream& operator << (std::ostream& out, const QuadrupedRobot& r)
    {   
        out << r.getid() << std::endl;
        out << r.get_nameclass() << std::endl;
        out << r.get_liveRobots() << std::endl;
        out << r.getName() << std::endl;
        out << r.getBattery() << std::endl;
        

        return out;
        
    }
std::istream& operator >> (std::istream& in, QuadrupedRobot& r)
    {
        int batteryLevel;
        std::string name;

        in >> name;
        in >> batteryLevel;

        r = QuadrupedRobot(name,batteryLevel);
        return in;
    }