
#include <iostream>
#include "average.h"

int main() {
    // Два int и два double
    int a, b;
    double x, y;
    std::cin >> a >> b;
    std::cin >> x >> y;

    // Вход int, результат double.
    std::cout << "Average<int, double>: " << first::average<int, double>(a, b) << '\n';
    std::cout << "Random average<int, double>: " << second::average<int, double>(a, b) << '\n';

    // Вход double, результат int.
    std::cout << "Average<double, int>: " << first::average<double, int>(x, y) << '\n';
    std::cout << "Random average<double, int>: " << second::average<double, int>(x, y) << '\n';
}
