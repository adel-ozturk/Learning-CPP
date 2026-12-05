#include <iomanip>
#include <iostream>

int main() {
    constexpr int MAX_NUMBERS = 5;
    int arrNumbers[MAX_NUMBERS] = {};

    std::cout << "How many numbers do you want to analyze? (1-" << MAX_NUMBERS << "): ";
    int iUserCount = 0;

    if (!(std::cin >> iUserCount) || iUserCount < 1 || iUserCount > MAX_NUMBERS) {
        std::cout << "Invalid input." << std::endl;
        return 1;
    }

    for (int i = 0; i < iUserCount; ++i) {
        std::cout << "Number " << (i + 1) << ": ";
        if (!(std::cin >> arrNumbers[i])) {
            std::cerr << "Invalid number. Terminating." << std::endl;
            return 1;
        }
    }

    int iMax = arrNumbers[0];
    int iMin = arrNumbers[0];
    int iSum = 0;
    int iEvenCount = 0;
    int iOddCount = 0;

    for (int i = 0; i < iUserCount; ++i) {
        int iVal = arrNumbers[i];
        if (iVal > iMax) iMax = iVal;
        if (iVal < iMin) iMin = iVal;
        iSum += iVal;
        if (iVal % 2 == 0) {
            ++iEvenCount;
        } else {
            ++iOddCount;
        }
    }

    double dAverage = static_cast<double>(iSum) / static_cast<double>(iUserCount);

    std::cout << "\nLargest number:  " << iMax << "\n"
              << "Smallest number: " << iMin << "\n"
              << "Sum:             " << iSum << "\n"
              << std::fixed << std::setprecision(2)
              << "Average:         " << dAverage << "\n"
              << "Even / Odd:      " << iEvenCount << " even, " << iOddCount << " odd"
              << std::endl;

    return 0;
}
