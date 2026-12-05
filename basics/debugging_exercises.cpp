#include <iomanip>
#include <iostream>
#include <limits>

void vClearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void vAverageScoreExercise() {
    std::cout << "=== Exercise 1: Average Test Score ===" << std::endl;
    int iScore1 = 0;
    int iScore2 = 0;
    int iScore3 = 0;

    std::cout << "Enter three test scores: ";
    while (!(std::cin >> iScore1 >> iScore2 >> iScore3)) {
        std::cout << "Invalid input. Please enter three integers: ";
        vClearInput();
    }

    double dAverage = static_cast<double>(iScore1 + iScore2 + iScore3) / 3.0;
    std::cout << std::fixed << std::setprecision(2)
              << "Average score: " << dAverage << std::endl;
}

void vCelsiusToFahrenheitExercise() {
    std::cout << "\n=== Exercise 2: Celsius to Fahrenheit ===" << std::endl;
    double dCelsius = 0.0;

    std::cout << "Enter temperature in Celsius: ";
    while (!(std::cin >> dCelsius)) {
        std::cout << "Invalid input. Please enter a number: ";
        vClearInput();
    }

    double dFahrenheit = (dCelsius * 9.0 / 5.0) + 32.0;
    std::cout << std::fixed << std::setprecision(2)
              << dCelsius << " C = " << dFahrenheit << " F" << std::endl;
}

void vSafeDivisionExercise() {
    std::cout << "\n=== Exercise 3: Safe Division ===" << std::endl;
    double dDividend = 0.0;
    double dDivisor = 0.0;

    std::cout << "Enter dividend and divisor: ";
    while (!(std::cin >> dDividend >> dDivisor)) {
        std::cout << "Invalid input. Enter two numbers: ";
        vClearInput();
    }

    while (dDivisor == 0.0) {
        std::cout << "Error: Division by zero is not allowed. Enter a non-zero divisor: ";
        if (!(std::cin >> dDivisor)) {
            vClearInput();
            dDivisor = 0.0;
        }
    }

    double dResult = dDividend / dDivisor;
    std::cout << std::fixed << std::setprecision(4)
              << dDividend << " / " << dDivisor << " = " << dResult << std::endl;
}

int main() {
    vAverageScoreExercise();
    vCelsiusToFahrenheitExercise();
    vSafeDivisionExercise();
    return 0;
}
