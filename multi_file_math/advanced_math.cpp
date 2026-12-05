#include "advanced_math.h"
#include <cmath>
#include <iostream>

double dPower(double dBase, int iExponent) {
    return std::pow(dBase, iExponent);
}

double dSquareRoot(double dNumber) {
    if (dNumber < 0.0) {
        std::cerr << "Error: Square root of negative number!" << std::endl;
        return 0.0;
    }
    return std::sqrt(dNumber);
}

double dAbsolute(double dNumber) {
    return (dNumber < 0.0) ? -dNumber : dNumber;
}
