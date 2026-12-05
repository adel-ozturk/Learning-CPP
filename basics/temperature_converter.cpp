#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>

constexpr double FREEZING_POINT_C = 0.0;
constexpr double FREEZING_POINT_F = 32.0;
constexpr double ABSOLUTE_ZERO_C = -273.15;
constexpr double BOILING_POINT_C = 100.0;
constexpr double F_TO_C_FACTOR = 5.0 / 9.0;
constexpr double C_TO_F_FACTOR = 9.0 / 5.0;

void vClearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

bool bIsValidCelsius(double dCelsius) {
    return dCelsius >= ABSOLUTE_ZERO_C;
}

bool bIsValidKelvin(double dKelvin) {
    return dKelvin >= 0.0;
}

double dCelsiusToFahrenheit(double dCelsius) {
    return (dCelsius * C_TO_F_FACTOR) + FREEZING_POINT_F;
}

double dFahrenheitToCelsius(double dFahrenheit) {
    return (dFahrenheit - FREEZING_POINT_F) * F_TO_C_FACTOR;
}

double dCelsiusToKelvin(double dCelsius) {
    if (!bIsValidCelsius(dCelsius)) {
        std::cout << "Warning: Temperature below absolute zero is not physically possible!" << std::endl;
        return 0.0;
    }
    return dCelsius - ABSOLUTE_ZERO_C;
}

double dKelvinToCelsius(double dKelvin) {
    if (!bIsValidKelvin(dKelvin)) {
        std::cout << "Warning: Kelvin temperatures cannot be negative!" << std::endl;
        return ABSOLUTE_ZERO_C;
    }
    return dKelvin + ABSOLUTE_ZERO_C;
}

double dFahrenheitToKelvin(double dFahrenheit) {
    return dCelsiusToKelvin(dFahrenheitToCelsius(dFahrenheit));
}

double dKelvinToFahrenheit(double dKelvin) {
    return dCelsiusToFahrenheit(dKelvinToCelsius(dKelvin));
}

void vDisplayTemperatureFacts(double dCelsius) {
    std::cout << "Info: ";
    if (dCelsius < ABSOLUTE_ZERO_C) {
        std::cout << "Below absolute zero (physically impossible)." << std::endl;
    } else if (std::fabs(dCelsius - ABSOLUTE_ZERO_C) < 0.01) {
        std::cout << "Absolute zero - minimum molecular motion." << std::endl;
    } else if (dCelsius < FREEZING_POINT_C) {
        std::cout << "Below freezing point of water (ice)." << std::endl;
    } else if (std::fabs(dCelsius - FREEZING_POINT_C) < 0.01) {
        std::cout << "Freezing point of water at standard pressure." << std::endl;
    } else if (dCelsius < 20.0) {
        std::cout << "Cool temperature (jacket weather)." << std::endl;
    } else if (dCelsius <= 30.0) {
        std::cout << "Comfortable room temperature." << std::endl;
    } else if (dCelsius <= 40.0) {
        std::cout << "Hot temperature (near human body temperature)." << std::endl;
    } else if (dCelsius < BOILING_POINT_C) {
        std::cout << "Very hot (below boiling point of water)." << std::endl;
    } else if (std::fabs(dCelsius - BOILING_POINT_C) < 0.01) {
        std::cout << "Boiling point of water at standard pressure." << std::endl;
    } else {
        std::cout << "Above boiling point of water (steam)." << std::endl;
    }
}

int main() {
    std::cout << "=======================================\n"
              << "        TEMPERATURE CONVERTER          \n"
              << "=======================================\n";

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Reference Points:\n"
              << "- Absolute Zero:  " << ABSOLUTE_ZERO_C << " C / "
              << dCelsiusToFahrenheit(ABSOLUTE_ZERO_C) << " F / 0.00 K\n"
              << "- Freezing Point: " << FREEZING_POINT_C << " C / "
              << FREEZING_POINT_F << " F / " << dCelsiusToKelvin(FREEZING_POINT_C) << " K\n"
              << "- Boiling Point:  " << BOILING_POINT_C << " C / "
              << dCelsiusToFahrenheit(BOILING_POINT_C) << " F / "
              << dCelsiusToKelvin(BOILING_POINT_C) << " K\n";

    bool bKeepRunning = true;
    while (bKeepRunning) {
        std::cout << "\nConversion Options:\n"
                  << "1. Celsius to Fahrenheit\n"
                  << "2. Fahrenheit to Celsius\n"
                  << "3. Celsius to Kelvin\n"
                  << "4. Kelvin to Celsius\n"
                  << "5. Fahrenheit to Kelvin\n"
                  << "6. Kelvin to Fahrenheit\n"
                  << "7. Exit\n"
                  << "Choice (1-7): ";

        int iChoice = 0;
        if (!(std::cin >> iChoice)) {
            std::cout << "Invalid input! Please enter a number." << std::endl;
            vClearInput();
            continue;
        }

        if (iChoice == 7) {
            std::cout << "Goodbye!" << std::endl;
            bKeepRunning = false;
            continue;
        }

        if (iChoice < 1 || iChoice > 6) {
            std::cout << "Invalid choice! Please select 1-7." << std::endl;
            continue;
        }

        double dInputTemp = 0.0;
        std::cout << "Enter temperature value: ";
        if (!(std::cin >> dInputTemp)) {
            std::cout << "Invalid temperature value." << std::endl;
            vClearInput();
            continue;
        }

        switch (iChoice) {
            case 1:
                if (!bIsValidCelsius(dInputTemp)) {
                    std::cout << "Temperature cannot be below -273.15 C." << std::endl;
                    break;
                }
                std::cout << dInputTemp << " C = " << dCelsiusToFahrenheit(dInputTemp) << " F" << std::endl;
                vDisplayTemperatureFacts(dInputTemp);
                break;

            case 2: {
                double dCelsius = dFahrenheitToCelsius(dInputTemp);
                if (!bIsValidCelsius(dCelsius)) {
                    std::cout << "Temperature cannot be below absolute zero (-459.67 F)." << std::endl;
                    break;
                }
                std::cout << dInputTemp << " F = " << dCelsius << " C" << std::endl;
                vDisplayTemperatureFacts(dCelsius);
                break;
            }

            case 3:
                if (!bIsValidCelsius(dInputTemp)) {
                    std::cout << "Temperature cannot be below -273.15 C." << std::endl;
                    break;
                }
                std::cout << dInputTemp << " C = " << dCelsiusToKelvin(dInputTemp) << " K" << std::endl;
                vDisplayTemperatureFacts(dInputTemp);
                break;

            case 4: {
                if (!bIsValidKelvin(dInputTemp)) {
                    std::cout << "Kelvin temperature cannot be negative." << std::endl;
                    break;
                }
                double dCelsius = dKelvinToCelsius(dInputTemp);
                std::cout << dInputTemp << " K = " << dCelsius << " C" << std::endl;
                vDisplayTemperatureFacts(dCelsius);
                break;
            }

            case 5: {
                double dCelsius = dFahrenheitToCelsius(dInputTemp);
                if (!bIsValidCelsius(dCelsius)) {
                    std::cout << "Temperature cannot be below absolute zero." << std::endl;
                    break;
                }
                std::cout << dInputTemp << " F = " << dFahrenheitToKelvin(dInputTemp) << " K" << std::endl;
                vDisplayTemperatureFacts(dCelsius);
                break;
            }

            case 6:
                if (!bIsValidKelvin(dInputTemp)) {
                    std::cout << "Kelvin temperature cannot be negative." << std::endl;
                    break;
                }
                std::cout << dInputTemp << " K = " << dKelvinToFahrenheit(dInputTemp) << " F" << std::endl;
                vDisplayTemperatureFacts(dKelvinToCelsius(dInputTemp));
                break;

            default:
                break;
        }
    }

    return 0;
}
