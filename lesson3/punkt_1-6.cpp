#include <iostream>
#include <vector>

int main()
{
    //висячий указатель(1,3,4)
    int* p = new int(10);
    delete(p);
    std::cout << p;

    //вывод динамического массива(1,2)
    int* arr = new int[5];
    for (int i = 0;i < 5;i++)
    {
        std::cin >> arr[i];
    }
    for (int i = 0;i < 5;i++)
    {
        std::cout << arr[i] << " ";
    }
    
    std::vector<int> nums {1,2,3,4,5,6};//5 пункт
    nums.insert(nums.begin() + 3, 42);
    for (int i = 0;i < 7;i++)
    {
        std::cout << nums[i] << " ";
    }

    delete[] arr;//6 пункт
    arr = nullptr;



}