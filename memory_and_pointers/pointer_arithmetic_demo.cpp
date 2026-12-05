#include <iostream>
#include <random>

// Konzept Skizze: ../Bilder/pointers.png

int main() {
    constexpr int SIZE = 5;
    int arrNumbers[SIZE] = {};

    constexpr unsigned int FIXED_SEED = 42;
    std::mt19937 gen(FIXED_SEED);
    std::uniform_int_distribution<int> dist(1, 100);

    for (int& iNum : arrNumbers) {
        iNum = dist(gen);
    }

    std::cout << "Array elements via pointer arithmetic:\n";
    int* pCurrent = arrNumbers;
    for (int i = 0; i < SIZE; ++i) {
        std::cout << "Index " << i << " | Address: " << (pCurrent + i)
                  << " | Value: " << *(pCurrent + i) << std::endl;
    }

    int* pSecond = arrNumbers;
    ++pSecond;
    std::cout << "\nDereferencing incremented pointer (arrNumbers[1]): " << *pSecond << std::endl;

    return 0;
}
