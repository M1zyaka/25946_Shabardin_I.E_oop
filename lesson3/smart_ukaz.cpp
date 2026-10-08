#include <iostream>
#include <memory>

int main()
{
    std::unique_ptr<int> smart_p = std::make_unique<int>(10);

    smart_p.reset();//делает delete и nullptr сразу
    //std::cout << p;
}