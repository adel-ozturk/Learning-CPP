#include <algorithm>
#include <iostream>
#include <new>
#include <string>

int* pCreateDataArray(int iSize, const std::string& sArrayName) {
    if (iSize <= 0) {
        std::cout << "Error: Invalid array size (" << iSize << ") for " << sArrayName << std::endl;
        return nullptr;
    }

    try {
        std::cout << "Allocating " << iSize << " integers for " << sArrayName << "..." << std::endl;
        int* pArray = new int[static_cast<std::size_t>(iSize)];
        std::cout << "Allocated at address: " << pArray << std::endl;
        return pArray;
    } catch (const std::bad_alloc& e) {
        std::cout << "Memory allocation failed for " << sArrayName << ": " << e.what() << std::endl;
        return nullptr;
    }
}

// pointer-by-ref so caller's pointer becomes nullptr
void vDestroyDataArray(int*& pArray, const std::string& sArrayName) {
    if (pArray != nullptr) {
        std::cout << "Deallocating " << sArrayName << " at address: " << pArray << std::endl;
        delete[] pArray;
        pArray = nullptr;
        std::cout << sArrayName << " freed and pointer reset to nullptr." << std::endl;
    } else {
        std::cout << "Warning: " << sArrayName << " is already nullptr." << std::endl;
    }
}

int main() {
    std::cout << "=== Dynamic Array Allocation Demo ===" << std::endl;

    int iExperimentSize = 0;
    std::cout << "Enter number of data points for experiment: ";
    if (!(std::cin >> iExperimentSize)) {
        std::cout << "Invalid input." << std::endl;
        return 1;
    }

    int* pExperimentData = pCreateDataArray(iExperimentSize, "ExperimentData");
    if (pExperimentData == nullptr) {
        std::cout << "Failed to allocate experiment data. Exiting." << std::endl;
        return 1;
    }

    for (int i = 0; i < iExperimentSize; ++i) {
        pExperimentData[i] = (i + 1) * 10;
    }

    int iPreviewCount = std::min(5, iExperimentSize);
    std::cout << "First " << iPreviewCount << " data points: ";
    for (int i = 0; i < iPreviewCount; ++i) {
        std::cout << pExperimentData[i] << " ";
    }
    std::cout << std::endl;

    long long llSum = 0;
    for (int i = 0; i < iExperimentSize; ++i) {
        llSum += pExperimentData[i];
    }
    std::cout << "Data processing complete. Sum: " << llSum << std::endl;

    vDestroyDataArray(pExperimentData, "ExperimentData");
    vDestroyDataArray(pExperimentData, "ExperimentData"); // Verify double-free guard

    return 0;
}
