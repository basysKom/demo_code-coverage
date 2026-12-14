// Circle.cpp
#include "Circle.h"
#include <numbers> 

Circle::Circle(double r) : radius(r) {}

double Circle::area() const {
    return std::numbers::pi * radius * radius;
}

double Circle::perimeter() const {
    return 2 * std::numbers::pi * radius;
}
