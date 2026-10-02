#include <random>
#include "second.h"


namespace second
{
    int average(const int& a, const int& b)
    {

        int sum = (a + b) / 2;
        std::random_device rd;
        std::mt19937 random_sym(rd());

        std::uniform_int_distribution<int> chance(0, 1);
        std::uniform_int_distribution<int> random_numb(1, 1000);

        if (chance(random_sym)) return sum + random_numb(random_sym);
        else return sum;
    }
    double average(const double& a, const double& b)
    {

        double sum = (a + b) / 2;
        std::random_device rd;
        std::mt19937 random_sym(rd());

        std::uniform_int_distribution<int> chance(0, 1);
        std::uniform_int_distribution<int> random_numb(1, 1000);

        if (chance(random_sym)) return sum + random_numb(random_sym);
        else return sum;
    }
}