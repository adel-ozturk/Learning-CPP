#include <cmath>
#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

constexpr double PI = 3.14159265358979323846;

class Shape {
protected:
    std::string p_sColor;
    double p_dBorderWidth;

public:
    Shape(const std::string& sColor, double dBorderWidth)
        : p_sColor(sColor), p_dBorderWidth(dBorderWidth) {
        if (dBorderWidth < 0.0) {
            throw std::invalid_argument("Border width cannot be negative");
        }
    }

    virtual ~Shape() = default;

    virtual double dCalculateArea() const = 0;
    virtual double dCalculatePerimeter() const = 0;

    virtual void vDisplayInfo() const {
        std::cout << std::fixed << std::setprecision(2)
                  << "Color: " << p_sColor
                  << " | Border Width: " << p_dBorderWidth
                  << " | Area: " << dCalculateArea()
                  << " | Perimeter: " << dCalculatePerimeter() << std::endl;
    }

    std::string sGetColor() const { return p_sColor; }
    double dGetBorderWidth() const { return p_dBorderWidth; }
};

class Circle : public Shape {
private:
    double p_dRadius;

public:
    Circle(const std::string& sColor, double dBorderWidth, double dRadius)
        : Shape(sColor, dBorderWidth), p_dRadius(dRadius) {
        if (dRadius <= 0.0) {
            throw std::invalid_argument("Circle radius must be positive");
        }
    }

    double dCalculateArea() const override {
        return PI * p_dRadius * p_dRadius;
    }

    double dCalculatePerimeter() const override {
        return 2.0 * PI * p_dRadius;
    }

    void vDisplayInfo() const override {
        std::cout << "[Circle]    Radius: " << std::fixed << std::setprecision(2) << p_dRadius << " | ";
        Shape::vDisplayInfo();
    }
};

class Rectangle : public Shape {
private:
    double p_dWidth;
    double p_dHeight;

public:
    Rectangle(const std::string& sColor, double dBorderWidth, double dWidth, double dHeight)
        : Shape(sColor, dBorderWidth), p_dWidth(dWidth), p_dHeight(dHeight) {
        if (dWidth <= 0.0 || dHeight <= 0.0) {
            throw std::invalid_argument("Rectangle dimensions must be positive");
        }
    }

    double dCalculateArea() const override {
        return p_dWidth * p_dHeight;
    }

    double dCalculatePerimeter() const override {
        return 2.0 * (p_dWidth + p_dHeight);
    }

    void vDisplayInfo() const override {
        std::cout << "[Rectangle] " << std::fixed << std::setprecision(2)
                  << p_dWidth << " x " << p_dHeight << " | ";
        Shape::vDisplayInfo();
    }
};

class Triangle : public Shape {
private:
    double p_dSideA;
    double p_dSideB;
    double p_dSideC;

public:
    Triangle(const std::string& sColor, double dBorderWidth,
             double dSideA, double dSideB, double dSideC)
        : Shape(sColor, dBorderWidth), p_dSideA(dSideA), p_dSideB(dSideB), p_dSideC(dSideC) {
        bool bValidSides = (dSideA > 0.0 && dSideB > 0.0 && dSideC > 0.0) &&
                           (dSideA + dSideB > dSideC) &&
                           (dSideA + dSideC > dSideB) &&
                           (dSideB + dSideC > dSideA);
        if (!bValidSides) {
            throw std::invalid_argument("Invalid triangle side lengths");
        }
    }

    double dCalculatePerimeter() const override {
        return p_dSideA + p_dSideB + p_dSideC;
    }

    double dCalculateArea() const override {
        // Heron's formula
        double dHalfPerimeter = dCalculatePerimeter() / 2.0;
        return std::sqrt(dHalfPerimeter *
                         (dHalfPerimeter - p_dSideA) *
                         (dHalfPerimeter - p_dSideB) *
                         (dHalfPerimeter - p_dSideC));
    }

    void vDisplayInfo() const override {
        std::cout << "[Triangle]  Sides: " << std::fixed << std::setprecision(2)
                  << p_dSideA << ", " << p_dSideB << ", " << p_dSideC << " | ";
        Shape::vDisplayInfo();
    }
};

int main() {
    std::cout << "=== Geometric Shapes Hierarchy ===" << std::endl;

    std::vector<std::unique_ptr<Shape>> vecShapes;
    vecShapes.push_back(std::make_unique<Circle>("Red", 1.5, 5.0));
    vecShapes.push_back(std::make_unique<Rectangle>("Blue", 2.0, 4.0, 6.5));
    vecShapes.push_back(std::make_unique<Triangle>("Green", 1.0, 3.0, 4.0, 5.0));

    double dTotalArea = 0.0;
    for (const auto& pShape : vecShapes) {
        pShape->vDisplayInfo();
        dTotalArea += pShape->dCalculateArea();
    }

    std::cout << std::fixed << std::setprecision(2)
              << "\nCombined area of all shapes: " << dTotalArea << std::endl;

    // invalid triangle (violates triangle inequality)
    try {
        Triangle invalidTri("Yellow", 1.0, 1.0, 2.0, 10.0);
        invalidTri.vDisplayInfo();
    } catch (const std::invalid_argument& e) {
        std::cout << "Validation check passed: " << e.what() << std::endl;
    }

    return 0;
}
