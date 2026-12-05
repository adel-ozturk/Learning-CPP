#include "advanced_math.h"
#include "basic_math.h"
#include "geometry.h"
#include "statistics.h"
#include <iomanip>
#include <iostream>

int main() {
    std::cout << "===== Math Library Demo =====" << std::endl;
    std::cout << std::fixed << std::setprecision(2);

    std::cout << "\n--- Basic Math ---\n";
    std::cout << "5 + 3 = " << dAdd(5.0, 3.0) << "\n";
    std::cout << "5 - 3 = " << dSubtract(5.0, 3.0) << "\n";
    std::cout << "5 * 3 = " << dMultiply(5.0, 3.0) << "\n";
    std::cout << "5 / 3 = " << dDivide(5.0, 3.0) << "\n";

    std::cout << "\n--- Advanced Math ---\n";
    std::cout << "2^3 = " << dPower(2.0, 3) << "\n";
    std::cout << "sqrt(16) = " << dSquareRoot(16.0) << "\n";
    std::cout << "abs(-7.5) = " << dAbsolute(-7.5) << "\n";

    std::cout << "\n--- Geometry ---\n";
    double dRadius = 5.0;
    std::cout << "Circle (r = " << dRadius << "): Area = " << dCircleArea(dRadius)
              << ", Perimeter = " << dCirclePerimeter(dRadius) << "\n";

    double dLength = 4.0;
    double dWidth = 6.0;
    std::cout << "Rectangle (" << dLength << " x " << dWidth << "): Area = "
              << dRectangleArea(dLength, dWidth)
              << ", Perimeter = " << dRectanglePerimeter(dLength, dWidth) << "\n";

    std::cout << "\n--- Statistics ---\n";
    const double arrData[] = {4.2, 7.8, 3.1, 9.5, 2.6};
    constexpr std::size_t iDataSize = sizeof(arrData) / sizeof(arrData[0]);

    std::cout << "Data set: ";
    for (std::size_t i = 0; i < iDataSize; ++i) {
        std::cout << arrData[i] << " ";
    }
    std::cout << "\n";
    std::cout << "Average = " << dAverage(arrData, iDataSize) << "\n";
    std::cout << "Minimum = " << dMinimum(arrData, iDataSize) << "\n";
    std::cout << "Maximum = " << dMaximum(arrData, iDataSize) << std::endl;

    return 0;
}
