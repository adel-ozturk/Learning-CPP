#include "statistics.h"

double dAverage(const double arrValues[], std::size_t iCount) {
    if (iCount == 0) {
        return 0.0;
    }
    double dSum = 0.0;
    for (std::size_t i = 0; i < iCount; ++i) {
        dSum += arrValues[i];
    }
    return dSum / static_cast<double>(iCount);
}

double dMinimum(const double arrValues[], std::size_t iCount) {
    if (iCount == 0) {
        return 0.0;
    }
    double dMin = arrValues[0];
    for (std::size_t i = 1; i < iCount; ++i) {
        if (arrValues[i] < dMin) {
            dMin = arrValues[i];
        }
    }
    return dMin;
}

double dMaximum(const double arrValues[], std::size_t iCount) {
    if (iCount == 0) {
        return 0.0;
    }
    double dMax = arrValues[0];
    for (std::size_t i = 1; i < iCount; ++i) {
        if (arrValues[i] > dMax) {
            dMax = arrValues[i];
        }
    }
    return dMax;
}
