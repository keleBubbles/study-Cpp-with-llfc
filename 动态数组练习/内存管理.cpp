#include <iostream>
#include <cstdlib>
#include "DynamicArray.h"
int main()
{
    DynamicArray myarr;
    std::cout << "capacity:" << myarr.capacity << "   size:" << myarr.size << std::endl;
    myarr.push_back(10);
    std::cout << "capacity:" << myarr.capacity << "   size:" << myarr.size << std::endl;
    myarr.push_back(20);
    std::cout << "capacity:" << myarr.capacity << "   size:" << myarr.size << std::endl;
    myarr.push_back(30);
    std::cout << "capacity:" << myarr.capacity << "   size:" << myarr.size << std::endl;
    return 0;
}
