#include <iostream>
#include <limits>
#include <string>

void vClearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void vProcessNumbers() {
    std::cout << "=== NUMBER PROCESSOR ===\n";
    std::cout << "Processing numbers 1-20 (skip multiples of 3, stop at 15):\n";

    for (int iNum = 1; iNum <= 20; ++iNum) {
        if (iNum % 3 == 0) {
            std::cout << iNum << " (skipped - multiple of 3)\n";
            continue;
        }
        if (iNum >= 15) {
            std::cout << iNum << " (stopping here)\n";
            break;
        }
        std::cout << iNum << " (processed)\n";
    }

    std::cout << "\nFinding first even number in array:\n";
    const int arrNumbers[] = {7, 13, 9, 14, 11, 8, 5};
    for (int iVal : arrNumbers) {
        std::cout << "Checking " << iVal << "... ";
        if (iVal % 2 == 0) {
            std::cout << "found first even number: " << iVal << std::endl;
            break;
        }
        std::cout << "odd, continuing..." << std::endl;
    }
}

void vScoreCalculator() {
    std::cout << "\n=== SCORE CALCULATOR ===\n";

    std::cout << "Method 1 - for loop (100 pts/level):\n";
    int iTotalScore = 0;
    for (int iLevel = 1; iLevel <= 8; ++iLevel) {
        int iLevelScore = iLevel * 100;
        iTotalScore += iLevelScore;
        std::cout << "Level " << iLevel << ": " << iLevelScore << " points\n";
    }
    std::cout << "Total (for): " << iTotalScore << " points\n";

    std::cout << "\nMethod 2 - while loop (150 pts/level):\n";
    iTotalScore = 0;
    int iLevel = 1;
    while (iLevel <= 8) {
        int iLevelScore = iLevel * 150;
        iTotalScore += iLevelScore;
        std::cout << "Level " << iLevel << ": " << iLevelScore << " points\n";
        ++iLevel;
    }
    std::cout << "Total (while): " << iTotalScore << " points" << std::endl;
}

void vPlayerRegistration() {
    std::cout << "\n=== PLAYER REGISTRATION ===\n";
    int iPlayerLevel = 0;
    do {
        std::cout << "Enter your player level (1-20): ";
        if (!(std::cin >> iPlayerLevel)) {
            vClearInput();
            iPlayerLevel = 0;
        }
        if (iPlayerLevel < 1 || iPlayerLevel > 20) {
            std::cout << "Invalid level! Please enter a value from 1 to 20." << std::endl;
        }
    } while (iPlayerLevel < 1 || iPlayerLevel > 20);

    std::cout << "Valid level entered: " << iPlayerLevel << std::endl;
    vClearInput();

    std::string sPlayerName;
    do {
        std::cout << "Enter your player name (min. 2 characters): ";
        std::getline(std::cin, sPlayerName);
        if (sPlayerName.length() < 2) {
            std::cout << "Name cannot be shorter than 2 characters!" << std::endl;
        }
    } while (sPlayerName.length() < 2);

    std::cout << "Welcome, " << sPlayerName << " (Level " << iPlayerLevel << ")!" << std::endl;
}

int main() {
    vProcessNumbers();
    vScoreCalculator();
    vPlayerRegistration();
    return 0;
}
