#include <iomanip>
#include <iostream>

char cGetLetterGrade(int iScore) {
    if (iScore >= 90) return 'A';
    if (iScore >= 80) return 'B';
    if (iScore >= 70) return 'C';
    if (iScore >= 60) return 'D';
    return 'F';
}

int main() {
    std::cout << "Enter 3 grades (0-100) separated by spaces: ";

    int iFirstGrade = 0;
    int iSecondGrade = 0;
    int iThirdGrade = 0;

    if (!(std::cin >> iFirstGrade >> iSecondGrade >> iThirdGrade)) {
        std::cout << "Error: Invalid non-numeric input." << std::endl;
        return 1;
    }

    if (iFirstGrade < 0 || iFirstGrade > 100 ||
        iSecondGrade < 0 || iSecondGrade > 100 ||
        iThirdGrade < 0 || iThirdGrade > 100) {
        std::cout << "Error: Grades must be between 0 and 100." << std::endl;
        return 1;
    }

    double dAverage = static_cast<double>(iFirstGrade + iSecondGrade + iThirdGrade) / 3.0;

    std::cout << "Grade 1: " << iFirstGrade << " (" << cGetLetterGrade(iFirstGrade) << ")\n"
              << "Grade 2: " << iSecondGrade << " (" << cGetLetterGrade(iSecondGrade) << ")\n"
              << "Grade 3: " << iThirdGrade << " (" << cGetLetterGrade(iThirdGrade) << ")\n"
              << std::fixed << std::setprecision(2)
              << "Average: " << dAverage << " (" << cGetLetterGrade(static_cast<int>(dAverage)) << ")"
              << std::endl;

    return 0;
}
