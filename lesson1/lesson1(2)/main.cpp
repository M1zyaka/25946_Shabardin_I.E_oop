#include <iostream>
#include "first.h"
#include "second.h"

int main()
{
    int a,b;
    double a_fl,b_fl;
    std::cin >> a >> b;
    std::cin >> a_fl >> b_fl;

    std::cout << first::average(a,b) << " no rand\n";
    std::cout << first::average(a_fl, b_fl) << " no rand, double\n";

    std::cout << second::average(a,b) << " rand\n";
    std::cout << second::average(a_fl, b_fl) << " rand, double\n";
}