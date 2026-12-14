// Triangle.cpp
#include "Triangle.h"
#include <cmath>

Triangle::Triangle(double a, double b, double c)
    : sideA(a), sideB(b), sideC(c) {}

double Triangle::area() const {
    double s = (sideA + sideB + sideC) / 2.0;
    return std::sqrt(s * (s - sideA) * (s - sideB) * (s - sideC));
}

double Triangle::perimeter() const {
    return sideA + sideB + sideC;
}
