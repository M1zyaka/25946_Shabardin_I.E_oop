#include <iostream>
#include "first.h"
#include "second.h"

int main()
{
    int a, b;
    std::cin >> a >> b;
    std::cout << first::average(a,b) << "no rand\n";
    std::cout << second::average(a, b) << "rand";
}