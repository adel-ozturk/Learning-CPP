#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <map>
#include <new>
#include <set>
#include <sstream>
#include <string>

// Re-entrancy guard prevents STL containers inside MemoryManager from recursively triggering tracking
static thread_local bool g_bInsideTracker = false;

struct TrackerGuard {
    bool bPrevState;
    TrackerGuard() : bPrevState(g_bInsideTracker) { g_bInsideTracker = true; }
    ~TrackerGuard() { g_bInsideTracker = bPrevState; }
};

class MemoryManager {
private:
    struct AllocationInfo {
        std::size_t iSize;
        std::time_t tTimestamp;
        bool bIsArray;
    };

    std::map<void*, AllocationInfo> p_mapAllocations;
    std::set<void*> p_setFreedAddresses;

    std::size_t p_iTotalAllocations;
    std::size_t p_iTotalDeallocations;
    std::size_t p_iCurrentAllocatedBytes;
    std::size_t p_iPeakAllocatedBytes;
    std::size_t p_iErrorCount;

public:
    MemoryManager()
        : p_iTotalAllocations(0),
          p_iTotalDeallocations(0),
          p_iCurrentAllocatedBytes(0),
          p_iPeakAllocatedBytes(0),
          p_iErrorCount(0) {}

    ~MemoryManager() {
        TrackerGuard guard;
        if (!p_mapAllocations.empty()) {
            vReportLeaks();
        }
    }

    void* pAllocateMemory(std::size_t iSize, bool bIsArray) {
        TrackerGuard guard;
        std::size_t iAllocSize = (iSize == 0) ? 1 : iSize;
        void* pPtr = std::malloc(iAllocSize);
        if (pPtr == nullptr) {
            throw std::bad_alloc();
        }

        p_setFreedAddresses.erase(pPtr);
        p_mapAllocations[pPtr] = AllocationInfo{iSize, std::time(nullptr), bIsArray};

        ++p_iTotalAllocations;
        p_iCurrentAllocatedBytes += iSize;
        if (p_iCurrentAllocatedBytes > p_iPeakAllocatedBytes) {
            p_iPeakAllocatedBytes = p_iCurrentAllocatedBytes;
        }
        return pPtr;
    }

    void vDeallocateMemory(void* pPtr, bool bIsArray) {
        TrackerGuard guard;
        if (pPtr == nullptr) {
            return;
        }

        auto it = p_mapAllocations.find(pPtr);
        if (it != p_mapAllocations.end()) {
            if (it->second.bIsArray != bIsArray) {
                ++p_iErrorCount;
                std::cout << "[MemoryManager WARNING] Mismatched delete/delete[] at "
                          << pPtr << std::endl;
            }
            p_iCurrentAllocatedBytes -= it->second.iSize;
            ++p_iTotalDeallocations;
            p_mapAllocations.erase(it);
            p_setFreedAddresses.insert(pPtr);
            std::free(pPtr);
            return;
        }

        if (p_setFreedAddresses.count(pPtr) > 0) {
            ++p_iErrorCount;
            std::cout << "[MemoryManager ERROR] Double deletion prevented at "
                      << pPtr << std::endl;
            return;
        }

        ++p_iErrorCount;
        std::cout << "[MemoryManager ERROR] Attempted to free untracked pointer: "
                  << pPtr << std::endl;
    }

    std::size_t iGetActiveAllocationCount() const {
        return p_mapAllocations.size();
    }

    std::size_t iGetCurrentAllocatedBytes() const {
        return p_iCurrentAllocatedBytes;
    }

    bool bValidateMemory() const {
        TrackerGuard guard;
        std::size_t iComputedBytes = 0;
        for (const auto& [pAddr, info] : p_mapAllocations) {
            if (pAddr == nullptr) {
                return false;
            }
            iComputedBytes += info.iSize;
        }
        return iComputedBytes == p_iCurrentAllocatedBytes;
    }

    void vReportLeaks() const {
        TrackerGuard guard;
        if (p_mapAllocations.empty()) {
            std::cout << "[MemoryManager] No memory leaks detected." << std::endl;
            return;
        }

        std::size_t iTotalLeakedBytes = 0;
        std::cout << "[MemoryManager] MEMORY LEAKS DETECTED ("
                  << p_mapAllocations.size() << " block(s)):\n";
        for (const auto& [pAddr, info] : p_mapAllocations) {
            iTotalLeakedBytes += info.iSize;
            std::cout << "  - Address: " << pAddr
                      << " | Size: " << info.iSize << " bytes"
                      << " | Type: " << (info.bIsArray ? "array" : "single")
                      << " | Timestamp: " << info.tTimestamp << "\n";
        }
        std::cout << "  Total leaked bytes: " << iTotalLeakedBytes << std::endl;
    }

    void vPrintStatistics() const {
        TrackerGuard guard;
        std::cout << "\n=== Memory Manager Statistics ===\n"
                  << "Total allocations:       " << p_iTotalAllocations << "\n"
                  << "Total deallocations:     " << p_iTotalDeallocations << "\n"
                  << "Active allocations:      " << p_mapAllocations.size() << "\n"
                  << "Current allocated bytes: " << p_iCurrentAllocatedBytes << "\n"
                  << "Peak allocated bytes:    " << p_iPeakAllocatedBytes << "\n"
                  << "Detected errors:         " << p_iErrorCount << "\n"
                  << "Integrity check:         " << (bValidateMemory() ? "OK" : "FAILED")
                  << std::endl;
    }
};

static MemoryManager* g_pMemoryManager = nullptr;

void* operator new(std::size_t iSize) {
    if (g_pMemoryManager != nullptr && !g_bInsideTracker) {
        return g_pMemoryManager->pAllocateMemory(iSize, false);
    }
    void* pPtr = std::malloc(iSize == 0 ? 1 : iSize);
    if (pPtr == nullptr) {
        throw std::bad_alloc();
    }
    return pPtr;
}

void* operator new[](std::size_t iSize) {
    if (g_pMemoryManager != nullptr && !g_bInsideTracker) {
        return g_pMemoryManager->pAllocateMemory(iSize, true);
    }
    void* pPtr = std::malloc(iSize == 0 ? 1 : iSize);
    if (pPtr == nullptr) {
        throw std::bad_alloc();
    }
    return pPtr;
}

void operator delete(void* pPtr) noexcept {
    if (pPtr == nullptr) return;
    if (g_pMemoryManager != nullptr && !g_bInsideTracker) {
        g_pMemoryManager->vDeallocateMemory(pPtr, false);
        return;
    }
    std::free(pPtr);
}

void operator delete(void* pPtr, std::size_t) noexcept {
    ::operator delete(pPtr);
}

void operator delete[](void* pPtr) noexcept {
    if (pPtr == nullptr) return;
    if (g_pMemoryManager != nullptr && !g_bInsideTracker) {
        g_pMemoryManager->vDeallocateMemory(pPtr, true);
        return;
    }
    std::free(pPtr);
}

void operator delete[](void* pPtr, std::size_t) noexcept {
    ::operator delete[](pPtr);
}

class ImageProcessor {
private:
    int p_iWidth;
    int p_iHeight;
    unsigned char* p_pImageData;

public:
    ImageProcessor(int iWidth, int iHeight)
        : p_iWidth(iWidth), p_iHeight(iHeight), p_pImageData(nullptr) {
        std::size_t iByteCount = static_cast<std::size_t>(p_iWidth * p_iHeight * 3);
        p_pImageData = new unsigned char[iByteCount];
        std::memset(p_pImageData, 128, iByteCount);
        std::cout << "ImageProcessor allocated " << p_iWidth << "x" << p_iHeight
                  << " RGB buffer (" << iByteCount << " bytes)" << std::endl;
    }

    ImageProcessor(const ImageProcessor&) = delete;
    ImageProcessor& operator=(const ImageProcessor&) = delete;

    ~ImageProcessor() {
        delete[] p_pImageData;
        p_pImageData = nullptr;
        std::cout << "ImageProcessor freed " << p_iWidth << "x" << p_iHeight << " buffer" << std::endl;
    }

    void vProcessImage() {
        std::size_t iByteCount = static_cast<std::size_t>(p_iWidth * p_iHeight * 3);
        unsigned char* pTempBuffer = new unsigned char[iByteCount];

        // Invert RGB pixel values as a sample filter
        for (std::size_t i = 0; i < iByteCount; ++i) {
            pTempBuffer[i] = static_cast<unsigned char>(255 - p_pImageData[i]);
        }
        std::memcpy(p_pImageData, pTempBuffer, iByteCount);

        delete[] pTempBuffer;
        std::cout << "Processed image (" << p_iWidth << "x" << p_iHeight << ")" << std::endl;
    }

    void vResize(int iNewWidth, int iNewHeight) {
        std::size_t iOldBytes = static_cast<std::size_t>(p_iWidth * p_iHeight * 3);
        std::size_t iNewBytes = static_cast<std::size_t>(iNewWidth * iNewHeight * 3);

        unsigned char* pNewData = new unsigned char[iNewBytes];
        std::memset(pNewData, 0, iNewBytes);
        std::memcpy(pNewData, p_pImageData, std::min(iOldBytes, iNewBytes));

        delete[] p_pImageData;
        p_pImageData = pNewData;
        p_iWidth = iNewWidth;
        p_iHeight = iNewHeight;

        std::cout << "Resized image to " << p_iWidth << "x" << p_iHeight
                  << " (" << iNewBytes << " bytes)" << std::endl;
    }
};

class MemoryManagerTester {
public:
    static void vTestBasicOperations() {
        std::cout << "\n--- Test 1: Basic Allocation & Deallocation ---\n";
        int* pNum = new int(42);
        double* pVal = new double(3.14);
        std::cout << "Allocated values: " << *pNum << ", " << *pVal << std::endl;
        delete pNum;
        delete pVal;
        g_pMemoryManager->vReportLeaks();
    }

    static void vTestArrayOperations() {
        std::cout << "\n--- Test 2: Array Allocations ---\n";
        int* pArr = new int[10];
        for (int i = 0; i < 10; ++i) {
            pArr[i] = i * 5;
        }
        std::cout << "Array element [5]: " << pArr[5] << std::endl;
        delete[] pArr;
        g_pMemoryManager->vReportLeaks();
    }

    static void vTestLeakDetection() {
        std::cout << "\n--- Test 3: Leak Detection ---\n";
        int* pIntentionalLeak = new int[4];
        pIntentionalLeak[0] = 99;
        g_pMemoryManager->vReportLeaks();
        // Clean up after verifying detection
        delete[] pIntentionalLeak;
    }

    static void vTestErrorConditions() {
        std::cout << "\n--- Test 4: Error Handling (null, double delete, untracked) ---\n";
        int* pNull = nullptr;
        delete pNull; // Safely ignored

        int* pVal = new int(7);
        delete pVal;
        g_pMemoryManager->vDeallocateMemory(pVal, false); // Double-delete caught

        int iStackVar = 123;
        g_pMemoryManager->vDeallocateMemory(&iStackVar, false); // Untracked pointer caught
    }
};

int main() {
    std::cout << "=== Memory Tracking & Management System ===" << std::endl;

    {
        TrackerGuard guard;
        g_pMemoryManager = new MemoryManager();
    }

    MemoryManagerTester::vTestBasicOperations();
    MemoryManagerTester::vTestArrayOperations();
    MemoryManagerTester::vTestLeakDetection();
    MemoryManagerTester::vTestErrorConditions();

    std::cout << "\n--- Image Processing Simulation ---\n";
    {
        ImageProcessor img(64, 64);
        img.vProcessImage();
        img.vResize(128, 128);
        img.vProcessImage();
    }

    g_pMemoryManager->vPrintStatistics();
    g_pMemoryManager->vReportLeaks();

    {
        TrackerGuard guard;
        MemoryManager* pManager = g_pMemoryManager;
        g_pMemoryManager = nullptr;
        delete pManager;
    }

    std::cout << "\n=== Program Complete ===" << std::endl;
    return 0;
}
