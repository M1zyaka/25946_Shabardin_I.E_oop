// 5.I, 5.V. Основная программа с шаблонными функциями.
#include <iostream>
#include "average.h"

int main() {
    // 5.V. Два int и два double, как в lesson2.
    int a, b;
    double x, y;
    std::cin >> a >> b;
    std::cin >> x >> y;

    // 5.V. Вход int, результат double.
    std::cout << "Average<int, double>: " << first::average<int, double>(a, b) << '\n';
    std::cout << "Random average<int, double>: " << second::average<int, double>(a, b) << '\n';

    // 5.V. Вход double, результат int.
    std::cout << "Average<double, int>: " << first::average<double, int>(x, y) << '\n';
    std::cout << "Random average<double, int>: " << second::average<double, int>(x, y) << '\n';
}
