#include "basic_math.h"
#include <iostream>

double dAdd(double dA, double dB) {
    return dA + dB;
}

double dSubtract(double dA, double dB) {
    return dA - dB;
}

double dMultiply(double dA, double dB) {
    return dA * dB;
}

double dDivide(double dA, double dB) {
    if (dB == 0.0) {
        std::cerr << "Error: Division by zero!" << std::endl;
        return 0.0;
    }
    return dA / dB;
}
