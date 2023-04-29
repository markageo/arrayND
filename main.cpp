#include "arrayND.h"
#include <iostream> 


int main() 
{

    arrayND<double, 3, Layout::ColMajor> array(4, 3, 6);
    array(1, 1, 1) = 3;
    std::array<int, 3> indexArr = {1, 1, 1};
    std::cout << array(indexArr) << "\n";


    return 0;
}