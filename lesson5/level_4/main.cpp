#include "average.h"

#include <iostream>

int main() {
    int a, b;
    if (!(std::cin >> a >> b)) {
        std::cerr << "Expected two integers.\n";
        return 1;
    }

    std::cout << "Average<int>: " << first::average(a, b) << '\n';
    std::cout << "Random average<int>: " << second::average(a, b) << '\n';
}
