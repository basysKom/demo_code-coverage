// Circle.h
#pragma once
#include "IShape.h"

class Circle : public IShape {
public:
    explicit Circle(double r);
    double area() const override;
    double perimeter() const override;

private:
    double radius;
};
