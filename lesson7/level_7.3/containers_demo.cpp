#include <iostream>
#include "QuadrupedRobot.h"
#include <vector>
#include <list>
#include <set>
unsigned QuadrupedRobot::liveCount = 0;
int main()
{
    QuadrupedRobot first("Zhora",100);
    QuadrupedRobot second("Bob",90);
    QuadrupedRobot third("Dima",80);
    QuadrupedRobot fourth("Ethan",70);
    QuadrupedRobot fifth("Marry",60);

std::vector<QuadrupedRobot> robots_v;


/*при заполнении вектора создается копия каждого робота,
 что прописано в выводе, также массив расширяется,
 поэтому роботы еще дополнительно копируются в новую область памяти
 для переноса и затем удаляются деструктором*/

    std::cout << "vector" << '\n';
    robots_v.push_back(first);
    robots_v.push_back(second);
    robots_v.push_back(third);
    robots_v.push_back(fourth);
    robots_v.push_back(fifth);
    
    //создается отдельный узел,при вставке в лист вызывается только конструктор копирования
    std::cout << '\n' << "list" << '\n';
    std::list<QuadrupedRobot> robots_l;
    robots_l.push_back(first);
    robots_l.push_back(second);
    robots_l.push_back(third);
    robots_l.push_back(fourth);
    robots_l.push_back(fifth);


    //сортировка по убыванию запаса заряда. при успешной вставке в множество также вызывается конструктор копирования
    //и создается копия
    std::cout << '\n' << "set" << '\n';
    std::set<QuadrupedRobot> robots_s;
    robots_s.insert(first);
    robots_s.insert(second);
    robots_s.insert(third);
    robots_s.insert(fourth);
    robots_s.insert(fifth);
    
return 0;
}
