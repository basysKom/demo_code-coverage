// Rectangle.h
#pragma once
#include "IShape.h"

class Rectangle : public IShape {
public:
    Rectangle(double w, double h);
    double area() const override;
    double perimeter() const override;

private:
    double width;
    double height;
};
