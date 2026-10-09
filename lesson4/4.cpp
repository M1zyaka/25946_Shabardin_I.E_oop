// Задание 4.I — первый слайд.
#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

// Читаем числа
bool readNumbers(const std::string& fileName, std::vector<int>& numbers) {
    std::ifstream file(fileName);

    std::string line;
    while (std::getline(file, line)) {
        std::replace(line.begin(), line.end(), ',', ' ');
        std::istringstream stream(line);
        int number;
        while (stream >> number) {
            numbers.push_back(number);
        }
    }
    return true;
}

// Получаем список разных чисел, чтобы каждое выводить только один раз.
std::vector<int> uniqueNumbers(const std::vector<int>& numbers) {
    std::vector<int> result;
    for (int number : numbers) {
        if (std::find(result.begin(), result.end(), number) == result.end()) {
            result.push_back(number);
        }
    }
    return result;
}

// 4.I.3.a. Подсчет числа вхождений с помощью range-based for.
int countWithFor(const std::vector<int>& numbers, int value) {
    int count = 0;
    for (int number : numbers) {
        if (number == value) {
            ++count;
        }
    }
    return count;
}

// 4.I.4. Второй вариант суммы: std::for_each из <algorithm>.
long long sumWithForEach(const std::vector<int>& numbers) {
    long long sum = 0;
    std::for_each(numbers.begin(), numbers.end(), [&sum](int number) {
        sum += number;
    });
    return sum;
}

// Бинарная операция
int maxByAbsolute(int current, int number) {
    return std::abs(current) >=
           std::abs(number) ? current : number;
}

int main() {
    // 4.I.1.
    std::vector<int> first;
    std::vector<int> second;
    readNumbers("1.txt", first);
    readNumbers("2.txt", second);

    // 4.I.2. Вывести количество чисел в каждом векторе.
    std::cout << "4.I.2. Number of elements:\n";
    std::cout << "First: " << first.size() << '\n';
    std::cout << "Second: " << second.size() << '\n';

    std::vector<int> uniqueFirst = uniqueNumbers(first);
    std::vector<int> uniqueSecond = uniqueNumbers(second);

    // 4.I.3.a.
    std::cout << "\n4.I.3.a. Frequencies using for:\nFirst:\n";
    for (int number : uniqueFirst) {
        std::cout << number << ": " << countWithFor(first, number) << '\n';
    }
    std::cout << "Second:\n";
    for (int number : uniqueSecond) {
        std::cout << number << ": " << countWithFor(second, number) << '\n';
    }

    // 4.I.3.b.
    std::cout << "\n4.I.3.b. Frequencies using std::count:\nFirst:\n";
    for (int number : uniqueFirst) {
        std::cout << number << ": "
                  << std::count(first.begin(), first.end(), number) << '\n';
    }
    std::cout << "Second:\n";
    for (int number : uniqueSecond) {
        std::cout << number << ": "
                  << std::count(second.begin(), second.end(), number) << '\n';
    }

    // 4.I.4. Сумма всех чисел
    // Вариант accumulate
    std::cout << "\n4.I.4. Sums using std::accumulate:\n";
    std::cout << "First: " << std::accumulate(first.begin(), first.end(), 0LL) << '\n';
    std::cout << "Second: " << std::accumulate(second.begin(), second.end(), 0LL) << '\n';

    // Вариант for_each
    std::cout << "Sums using std::for_each:\n";
    std::cout << "First: " << sumWithForEach(first) << '\n';
    std::cout << "Second: " << sumWithForEach(second) << '\n';

    // 4.I.5. Сумма первых 10 элементов
    std::cout << "\n4.I.5. Sums of the first 10 elements:\n";

    std::cout << "First: " << std::accumulate(first.begin(), first.begin() + 10, 0LL) << '\n';
    
    std::cout << "Second: " << std::accumulate(second.begin(), second.begin() + 10, 0LL) << '\n';
    

    // 4.II.1. Максимальное по модулю число через accumulate.
    // При равных модулях оставляем первое значение вместе с его знаком.
    std::cout << "\n4.II.1. Maximum by absolute value:\n";
    
    std::cout << "First: " << std::accumulate(first.begin() + 1, first.end(),
                                                first.front(), maxByAbsolute) << '\n';
    
    std::cout << "Second: " << std::accumulate(second.begin() + 1, second.end(),
                                                 second.front(), maxByAbsolute) << '\n';

    // 4.II.2. Отдельные списки повторяющихся чисел.
    std::cout << "\n4.II.2. Second vector: at least 2 times:\n";
    for (int number : uniqueSecond) {
        int count = std::count(second.begin(), second.end(), number);
        if (count >= 2) std::cout << number << ": " << count << '\n';
    }
    std::cout << "First vector: more than 3 times:\n";
    for (int number : uniqueFirst) {
        int count = std::count(first.begin(), first.end(), number);
        if (count > 3) std::cout << number << ": " << count << '\n';
    }

    // 4.II.3.a во втором >= 2 раз, в первом > 3 раз
    std::cout << "\n4.II.3.a\n";
    for (int number : uniqueSecond) {
        int countFirst = countWithFor(first, number);
        int countSecond = countWithFor(second, number);
        if (countSecond >= 2 && countFirst > 3) {
            std::cout << number << ": first = " << countFirst
                      << ", second = " << countSecond << '\n';
        }
    }

    // 4.II.3.b с лямбда-функцией.
    std::cout << "\n4.II.3.b\n";
    std::for_each(uniqueSecond.begin(), uniqueSecond.end(), [&](int number) {
        int countFirst = std::count(first.begin(), first.end(), number);
        int countSecond = std::count(second.begin(), second.end(), number);
        
        if (countSecond >= 2 && countFirst > 3) {
            std::cout << number << ": first = " << countFirst
                      << ", second = " << countSecond << '\n';
        }
    });


    return 0;
}
