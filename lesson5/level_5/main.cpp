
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
/* cmake -S . -B build-no-tests -G "MinGW Makefiles" -DBUILD_TESTS=OFF
cmake --build build-no-tests
.\build-no-tests\main.exe

cmake -S . -B build-tests -G "MinGW Makefiles" -DBUILD_TESTS=ON
cmake --build build-tests
ctest --test-dir build-tests --output-on-failure

зависимости
$cmakeBin = 'C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin'
$env:Path = "C:\msys64\ucrt64\bin;$cmakeBin;$env:Path"
*/