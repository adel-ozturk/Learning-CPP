#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

class Student {
private:
    std::string p_sName;
    int p_iStudentId;
    std::vector<double> p_vecGrades;

public:
    Student(const std::string& sName, int iId)
        : p_sName(sName), p_iStudentId(iId) {
        std::cout << "Student " << p_sName << " enrolled (ID: " << p_iStudentId << ")" << std::endl;
    }

    void vAddGrade(double dGrade) {
        if (dGrade >= 0.0 && dGrade <= 100.0) {
            p_vecGrades.push_back(dGrade);
            std::cout << "Grade " << dGrade << " added for " << p_sName << std::endl;
        } else {
            std::cout << "Invalid grade (" << dGrade << "). Must be between 0 and 100." << std::endl;
        }
    }

    double dCalculateAverage() const {
        if (p_vecGrades.empty()) {
            return 0.0;
        }
        double dSum = 0.0;
        for (double dGrade : p_vecGrades) {
            dSum += dGrade;
        }
        return dSum / static_cast<double>(p_vecGrades.size());
    }

    void vDisplayStudent() const {
        std::cout << "\nStudent:          " << p_sName << " (ID: " << p_iStudentId << ")\n"
                  << "Number of grades: " << p_vecGrades.size() << "\n"
                  << std::fixed << std::setprecision(2)
                  << "Average grade:    " << dCalculateAverage() << std::endl;
    }
};

int main() {
    Student student1("Max Mustermann", 12345);

    student1.vAddGrade(85.5);
    student1.vAddGrade(92.0);
    student1.vAddGrade(78.5);
    student1.vAddGrade(110.0); // Rejected

    student1.vDisplayStudent();

    return 0;
}
