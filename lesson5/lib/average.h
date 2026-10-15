#pragma once
#include <random>

// 5.V. Обычное среднее: T1 — тип аргументов, T2 — тип результата.
namespace first {
    template <typename T1, typename T2>
    T2 average(const T1& a, const T1& b) {
        return (a + b) / 2.0;
    }
}

// 5.V. Функция из lesson2/second.h: с вероятностью 1/2 прибавляем 1..1000.
namespace second {
    template <typename T1, typename T2>
    T2 average(const T1& a, const T1& b) {
        T1 sum = (a + b) / 2.0; // Промежуточный тип T1 сохранён из lesson2.
        std::random_device rd;
        std::mt19937 random_sym(rd());
        std::uniform_int_distribution<int> chance(0, 1);
        std::uniform_int_distribution<int> random_numb(1, 1000);

        if (chance(random_sym)) return sum + random_numb(random_sym);
        return sum;
    }
}
