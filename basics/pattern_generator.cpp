#include <iostream>
#include <limits>
#include <string>

void vClearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void vPrintMenu() {
    std::cout << "\nPattern Options:\n"
              << "1. Right Triangle\n"
              << "2. Pyramid\n"
              << "3. Diamond\n"
              << "4. Number Pyramid\n"
              << "5. Hollow Square\n"
              << "6. Exit\n";
}

void vGenerateRightTriangle(int iHeight) {
    std::cout << "\n--- Right Triangle ---\n";
    for (int iRow = 1; iRow <= iHeight; ++iRow) {
        for (int iCol = 1; iCol <= iRow; ++iCol) {
            std::cout << "* ";
        }
        std::cout << "\n";
    }
}

void vGeneratePyramid(int iHeight) {
    std::cout << "\n--- Pyramid ---\n";
    for (int iRow = 1; iRow <= iHeight; ++iRow) {
        for (int iSpace = 0; iSpace < iHeight - iRow; ++iSpace) {
            std::cout << " ";
        }
        for (int iStar = 0; iStar < 2 * iRow - 1; ++iStar) {
            std::cout << "*";
        }
        std::cout << "\n";
    }
}

void vGenerateDiamond(int iHeight) {
    std::cout << "\n--- Diamond ---\n";
    for (int iRow = 1; iRow <= iHeight; ++iRow) {
        for (int iSpace = 0; iSpace < iHeight - iRow; ++iSpace) {
            std::cout << " ";
        }
        for (int iStar = 0; iStar < 2 * iRow - 1; ++iStar) {
            std::cout << "*";
        }
        std::cout << "\n";
    }
    for (int iRow = iHeight - 1; iRow >= 1; --iRow) {
        for (int iSpace = 0; iSpace < iHeight - iRow; ++iSpace) {
            std::cout << " ";
        }
        for (int iStar = 0; iStar < 2 * iRow - 1; ++iStar) {
            std::cout << "*";
        }
        std::cout << "\n";
    }
}

void vGenerateNumberPattern(int iHeight) {
    std::cout << "\n--- Number Pyramid ---\n";
    for (int iRow = 1; iRow <= iHeight; ++iRow) {
        for (int iSpace = 0; iSpace < iHeight - iRow; ++iSpace) {
            std::cout << "  ";
        }
        for (int iNum = 1; iNum <= iRow; ++iNum) {
            std::cout << iNum << " ";
        }
        for (int iNum = iRow - 1; iNum >= 1; --iNum) {
            std::cout << iNum << " ";
        }
        std::cout << "\n";
    }
}

void vGenerateHollowSquare(int iSize) {
    std::cout << "\n--- Hollow Square ---\n";
    for (int iRow = 1; iRow <= iSize; ++iRow) {
        for (int iCol = 1; iCol <= iSize; ++iCol) {
            bool bIsBorder = (iRow == 1 || iRow == iSize || iCol == 1 || iCol == iSize);
            std::cout << (bIsBorder ? "* " : "  ");
        }
        std::cout << "\n";
    }
}

int main() {
    std::cout << "=======================================\n"
              << "           PATTERN GENERATOR           \n"
              << "=======================================\n";

    bool bExitProgram = false;
    while (!bExitProgram) {
        vPrintMenu();

        int iChoice = 0;
        std::cout << "Enter your choice (1-6): ";
        if (!(std::cin >> iChoice)) {
            std::cout << "Invalid input. Please enter a number." << std::endl;
            vClearInput();
            continue;
        }

        if (iChoice == 6) {
            bExitProgram = true;
            std::cout << "Exiting Pattern Generator." << std::endl;
            continue;
        }

        if (iChoice < 1 || iChoice > 6) {
            std::cout << "Invalid choice. Please select 1-6." << std::endl;
            continue;
        }

        int iHeight = 0;
        std::cout << "Enter pattern height (1-20): ";
        if (!(std::cin >> iHeight) || iHeight < 1 || iHeight > 20) {
            std::cout << "Invalid height! Must be between 1 and 20." << std::endl;
            vClearInput();
            continue;
        }

        switch (iChoice) {
            case 1:
                vGenerateRightTriangle(iHeight);
                break;
            case 2:
                vGeneratePyramid(iHeight);
                break;
            case 3:
                vGenerateDiamond(iHeight);
                break;
            case 4:
                vGenerateNumberPattern(iHeight);
                break;
            case 5:
                vGenerateHollowSquare(iHeight);
                break;
            default:
                break;
        }
    }

    return 0;
}
