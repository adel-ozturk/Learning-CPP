#include "geometry.h"

namespace {
constexpr double PI = 3.14159265358979323846;
}

double dCircleArea(double dRadius) {
    return PI * dRadius * dRadius;
}

double dCirclePerimeter(double dRadius) {
    return 2.0 * PI * dRadius;
}

double dRectangleArea(double dLength, double dWidth) {
    return dLength * dWidth;
}

double dRectanglePerimeter(double dLength, double dWidth) {
    return 2.0 * (dLength + dWidth);
}
