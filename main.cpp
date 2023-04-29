#include "arrayND.h"
#include <iostream> 


int main() 
{

    // Column Major
    arrayND<double, 3, Layout::ColMajor> array(2, 2, 4);
    int count = 0;
    for (int k = 0; k != array.dimension(2); k++) {
        for (int j = 0; j != array.dimension(1); j++) {
            for (int i = 0; i != array.dimension(0); i++) {
                array(i, j, k) = count++;
            }
        }
    }
    

    // Iterate linearly
    for (int i = 0; i != array.size(); i++) {
        std::cout << array.data()[i]<< "\n";
    }


    // // Row Major
    // arrayND<double, 3, Layout::RowMajor> array(2, 2, 2);
    // int count = 0;
    // for (int i = 0; i != array.dimension(0); i++) {
    //     for (int j = 0; j != array.dimension(1); j++) {
    //         for (int k = 0; k != array.dimension(1); k++) {
    //             array(i, j, k) = count++;
    //         }
    //     }
    // }

    // // Iterate linearly
    // for (int i = 0; i != array.size(); i++) {
    //     std::cout << array.data()[i]<< "\n";
    // }


    return 0;
}