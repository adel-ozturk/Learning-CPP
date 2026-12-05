#include <cmath>
#include <iostream>
#include <limits>
#include <string>

void vClearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

double dPerformArithmetic(double dA, char cOp, double dB) {
    switch (cOp) {
        case '+':
            return dA + dB;
        case '-':
            return dA - dB;
        case '*':
            return dA * dB;
        case '^':
            return std::pow(dA, dB);
        case '/':
            if (dB == 0.0) {
                std::cout << "Error: Division by zero!" << std::endl;
                return 0.0;
            }
            return dA / dB;
        case '%':
            if (static_cast<int>(dB) == 0) {
                std::cout << "Error: Modulo by zero!" << std::endl;
                return 0.0;
            }
            return static_cast<double>(static_cast<int>(dA) % static_cast<int>(dB));
        default:
            std::cout << "Error: Unknown arithmetic operator!" << std::endl;
            return 0.0;
    }
}

bool bPerformComparison(double dA, const std::string& sOp, double dB) {
    if (sOp == "==") return dA == dB;
    if (sOp == "!=") return dA != dB;
    if (sOp == "<")  return dA < dB;
    if (sOp == ">")  return dA > dB;
    if (sOp == "<=") return dA <= dB;
    if (sOp == ">=") return dA >= dB;

    std::cout << "Error: Unknown comparison operator!" << std::endl;
    return false;
}

bool bPerformLogical(bool bA, const std::string& sOp, bool bB) {
    if (sOp == "&&") return bA && bB;
    if (sOp == "||") return bA || bB;

    std::cout << "Error: Unknown logical operator!" << std::endl;
    return false;
}

bool bPerformLogicalNot(bool bA) {
    return !bA;
}

int main() {
    std::cout << "=======================================\n"
              << "   MATHEMATICAL EXPRESSION EVALUATOR   \n"
              << "=======================================\n";

    bool bRunning = true;
    while (bRunning) {
        std::cout << "\nSelect mode: 1. Arithmetic  2. Comparison  3. Logical  4. Exit\nChoice: ";
        char cType = '4';
        if (!(std::cin >> cType)) {
            vClearInput();
            break;
        }

        switch (cType) {
            case '1': {
                double dNum1 = 0.0;
                double dNum2 = 0.0;
                char cOp = '+';
                std::cout << "Enter expression (e.g. 5 + 3, ops: + - * / % ^): ";
                if (std::cin >> dNum1 >> cOp >> dNum2) {
                    double dResult = dPerformArithmetic(dNum1, cOp, dNum2);
                    std::cout << "Result: " << dNum1 << " " << cOp << " " << dNum2
                              << " = " << dResult << std::endl;
                } else {
                    std::cout << "Invalid expression format." << std::endl;
                    vClearInput();
                }
                break;
            }
            case '2': {
                double dNum1 = 0.0;
                double dNum2 = 0.0;
                std::string sOp;
                std::cout << "Enter comparison (e.g. 10 >= 5, ops: == != < > <= >=): ";
                if (std::cin >> dNum1 >> sOp >> dNum2) {
                    bool bResult = bPerformComparison(dNum1, sOp, dNum2);
                    std::cout << "Result: " << dNum1 << " " << sOp << " " << dNum2
                              << " = " << (bResult ? "true" : "false") << std::endl;
                } else {
                    std::cout << "Invalid comparison format." << std::endl;
                    vClearInput();
                }
                break;
            }
            case '3': {
                std::cout << "1. Binary (&&, ||)\n2. Unary NOT (!)\nChoice: ";
                int iLogChoice = 0;
                if (!(std::cin >> iLogChoice)) {
                    std::cout << "Invalid choice." << std::endl;
                    vClearInput();
                    break;
                }

                if (iLogChoice == 1) {
                    bool bVal1 = false;
                    bool bVal2 = false;
                    std::string sOp;
                    std::cout << "Enter expression using 1/0 (e.g. 1 && 0): ";
                    if (std::cin >> bVal1 >> sOp >> bVal2) {
                        bool bResult = bPerformLogical(bVal1, sOp, bVal2);
                        std::cout << "Result: " << (bVal1 ? "true" : "false") << " " << sOp << " "
                                  << (bVal2 ? "true" : "false") << " = "
                                  << (bResult ? "true" : "false") << std::endl;
                    } else {
                        std::cout << "Invalid logical input." << std::endl;
                        vClearInput();
                    }
                } else if (iLogChoice == 2) {
                    bool bVal = false;
                    std::cout << "Enter value as 1 (true) or 0 (false): ";
                    if (std::cin >> bVal) {
                        bool bResult = bPerformLogicalNot(bVal);
                        std::cout << "Result: !" << (bVal ? "true" : "false") << " = "
                                  << (bResult ? "true" : "false") << std::endl;
                    } else {
                        std::cout << "Invalid logical input." << std::endl;
                        vClearInput();
                    }
                } else {
                    std::cout << "Invalid choice." << std::endl;
                }
                break;
            }
            case '4':
                bRunning = false;
                std::cout << "Exiting evaluator." << std::endl;
                break;
            default:
                std::cout << "Invalid option." << std::endl;
                break;
        }
    }

    return 0;
}
