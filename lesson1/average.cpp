#include <random>
#include "header.h"
using namespace std;
int average(int a,int b)
{

    int sum = (a +b)/2;
    random_device rd;
    mt19937 random_sym(rd());

    uniform_int_distribution<int> chance(0, 1);
    uniform_int_distribution<int> random_numb(1, 1000);

    if (chance(random_sym)) return sum + random_numb(random_sym);
    else return sum;
}