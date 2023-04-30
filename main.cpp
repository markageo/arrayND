#include "vectorND.h"
#include "valarrayND.h"
#include <iostream> 


int main() 
{

    using namespace cnd;

    // Column Major
    valarrayND<double, 2, arrayLayout::ColMajor> array(5, 4); 
    int count = 1;
    // for (int k = 0; k != array.dimension(2); k++) {
        for (int j = 0; j != array.dimension(1); j++) {
            for (int i = 0; i != array.dimension(0); i++) {
                array(i, j) = count++;
            }
        }
    // }

    array = std::sin(array);

    std::valarray<double> array2(5, 2);
    array2 = array2 + 1;

    // auto arrayReversed = array.reverse({true, false});

    // Iterate linearly
    std::cout << array.size() << "\n\n";
    for (int i = 0; i != array.size(); i++) {
        std::cout << array[i]<< "\n";
    }
    std::cout << "\n";

    // for (int i = 0; i != arrayReversed.size(); i++) {
    //     std::cout << arrayReversed.data()[i]<< "\n";
    // }

    // // Row Major
    // arrayND<double, 2, Layout::RowMajor> array(5, 4);
    // int count = 1;
    // for (int i = 0; i != array.dimension(0); i++) {
    //     for (int j = 0; j != array.dimension(1); j++) {
    //         // for (int k = 0; k != array.dimension(1); k++) {
    //             array(i, j) = count++;
    //         // }
    //     }
    // }

    // // Iterate linearly
    // for (int i = 0; i != array.size(); i++) {
    //     std::cout << array.data()[i]<< "\n";
    // }


    return 0;
}