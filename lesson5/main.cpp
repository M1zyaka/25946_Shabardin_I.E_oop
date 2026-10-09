// 5.I, 5.V. Основная программа.
#include <iostream>
#include "average.h"

int main() {
    // 5.V. Ввод двух целых чисел.
    int a, b;
    std::cin >> a >> b;

    // 5.V. Обычное среднее и среднее с рандомом.
    std::cout << "Average: " << first::average<int, int>(a, b) << '\n';
    std::cout << "Random average: " << second::average<int, int>(a, b) << '\n';
}
