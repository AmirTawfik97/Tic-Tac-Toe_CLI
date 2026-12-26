#pragma once

#include <cstdlib>
#include <limits>
#include <iostream>

inline int readInt()
{
    int value;
    while (!(std::cin >> value)) {
        if (std::cin.eof()) std::exit(0);
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please enter a number: ";
    }
    return value;
}