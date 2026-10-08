#include <iostream>
#include "first.h"
#include "second.h"

int main()
{
    int a,b;
    double a_fl,b_fl;
    std::cin >> a >> b;
    std::cin >> a_fl >> b_fl;

    std::cout << first::average<int,double>(a,b) << " no rand int -> double\n";
    std::cout << second::average<int,double>(a,b) << " rand int -> double\n\n";

    std::cout << first::average<double,int>(a_fl, b_fl) << " no rand, double -> int\n";
    std::cout << second::average<double,int>(a_fl, b_fl) << " rand, double -> int\n";
}