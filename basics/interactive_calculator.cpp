#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

void vClearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

double dGetValidDouble(const std::string& sPrompt) {
    double dValue = 0.0;
    while (true) {
        std::cout << sPrompt;
        if (std::cin >> dValue) {
            return dValue;
        }
        vClearInput();
        std::cout << "Invalid input! Please enter a valid number." << std::endl;
    }
}

bool bUsePreviousResult(double& dTarget, double dLastResult, bool bHasPrevious) {
    if (!bHasPrevious) {
        return false;
    }

    std::cout << "Previous result: " << dLastResult << "\n"
              << "Use previous result as first number? (y/n): ";
    char cAnswer = 'n';
    std::cin >> cAnswer;
    if (cAnswer == 'y' || cAnswer == 'Y') {
        dTarget = dLastResult;
        return true;
    }
    return false;
}

int main() {
    std::cout << "=======================================\n"
              << "        INTERACTIVE CALCULATOR         \n"
              << "=======================================\n";

    std::cout << std::fixed << std::setprecision(4);

    double dLastResult = 0.0;
    bool bHasPrevious = false;
    bool bRunning = true;

    while (bRunning) {
        std::cout << "\nChoose an operation:\n"
                  << "1. Addition (+)\n"
                  << "2. Subtraction (-)\n"
                  << "3. Multiplication (*)\n"
                  << "4. Division (/)\n"
                  << "5. Power (x^y)\n"
                  << "6. Square Root\n"
                  << "7. Modulo (integer remainder)\n"
                  << "8. Absolute Value\n"
                  << "Q. Quit\n"
                  << "Choice: ";

        char cChoice = 'Q';
        if (!(std::cin >> cChoice)) {
            break;
        }

        if (cChoice == 'q' || cChoice == 'Q') {
            std::cout << "Goodbye!" << std::endl;
            bRunning = false;
            continue;
        }

        double dA = 0.0;
        double dB = 0.0;
        double dResult = 0.0;

        switch (cChoice) {
            case '1':
                if (!bUsePreviousResult(dA, dLastResult, bHasPrevious)) {
                    dA = dGetValidDouble("Enter first number: ");
                }
                dB = dGetValidDouble("Enter second number: ");
                dResult = dA + dB;
                std::cout << "Result: " << dA << " + " << dB << " = " << dResult << std::endl;
                dLastResult = dResult;
                bHasPrevious = true;
                break;

            case '2':
                if (!bUsePreviousResult(dA, dLastResult, bHasPrevious)) {
                    dA = dGetValidDouble("Enter first number: ");
                }
                dB = dGetValidDouble("Enter second number: ");
                dResult = dA - dB;
                std::cout << "Result: " << dA << " - " << dB << " = " << dResult << std::endl;
                dLastResult = dResult;
                bHasPrevious = true;
                break;

            case '3':
                if (!bUsePreviousResult(dA, dLastResult, bHasPrevious)) {
                    dA = dGetValidDouble("Enter first number: ");
                }
                dB = dGetValidDouble("Enter second number: ");
                dResult = dA * dB;
                std::cout << "Result: " << dA << " * " << dB << " = " << dResult << std::endl;
                dLastResult = dResult;
                bHasPrevious = true;
                break;

            case '4':
                if (!bUsePreviousResult(dA, dLastResult, bHasPrevious)) {
                    dA = dGetValidDouble("Enter numerator: ");
                }
                dB = dGetValidDouble("Enter denominator: ");
                if (dB == 0.0) {
                    std::cout << "Error: Division by zero is not allowed." << std::endl;
                } else {
                    dResult = dA / dB;
                    std::cout << "Result: " << dA << " / " << dB << " = " << dResult << std::endl;
                    dLastResult = dResult;
                    bHasPrevious = true;
                }
                break;

            case '5':
                if (!bUsePreviousResult(dA, dLastResult, bHasPrevious)) {
                    dA = dGetValidDouble("Enter base: ");
                }
                dB = dGetValidDouble("Enter exponent: ");
                dResult = std::pow(dA, dB);
                std::cout << "Result: " << dA << " ^ " << dB << " = " << dResult << std::endl;
                dLastResult = dResult;
                bHasPrevious = true;
                break;

            case '6':
                if (!bUsePreviousResult(dA, dLastResult, bHasPrevious)) {
                    dA = dGetValidDouble("Enter a number: ");
                }
                if (dA < 0.0) {
                    std::cout << "Error: Square root is undefined for negative numbers." << std::endl;
                } else {
                    dResult = std::sqrt(dA);
                    std::cout << "Result: sqrt(" << dA << ") = " << dResult << std::endl;
                    dLastResult = dResult;
                    bHasPrevious = true;
                }
                break;

            case '7': {
                if (!bUsePreviousResult(dA, dLastResult, bHasPrevious)) {
                    dA = dGetValidDouble("Enter dividend: ");
                }
                dB = dGetValidDouble("Enter divisor: ");
                int iDividend = static_cast<int>(dA);
                int iDivisor = static_cast<int>(dB);
                if (iDivisor == 0) {
                    std::cout << "Error: Modulo by zero is not allowed." << std::endl;
                } else {
                    int iMod = iDividend % iDivisor;
                    std::cout << "Result: " << iDividend << " % " << iDivisor << " = " << iMod << std::endl;
                    dLastResult = static_cast<double>(iMod);
                    bHasPrevious = true;
                }
                break;
            }

            case '8':
                if (!bUsePreviousResult(dA, dLastResult, bHasPrevious)) {
                    dA = dGetValidDouble("Enter a number: ");
                }
                dResult = std::fabs(dA);
                std::cout << "Result: |" << dA << "| = " << dResult << std::endl;
                dLastResult = dResult;
                bHasPrevious = true;
                break;

            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
                break;
        }
    }

    return 0;
}
