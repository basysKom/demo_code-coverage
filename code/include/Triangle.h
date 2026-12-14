// Triangle.h
#pragma once
#include "IShape.h"

class Triangle : public IShape {
public:
    Triangle(double a, double b, double c);
    double area() const override;
    double perimeter() const override;

private:
    double sideA;
    double sideB;
    double sideC;
};
