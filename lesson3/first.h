#pragma once
#include <iostream>
namespace first
{	template <typename T1,typename T2>
    T2 average(const T1& a, const T1& b)
    {
        return (a + b) / 2.0;
    }
}
