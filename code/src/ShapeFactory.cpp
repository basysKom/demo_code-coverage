// ShapeFactory.cpp
#include "ShapeFactory.h"
#include "Circle.h"
#include "Rectangle.h"
#include "Triangle.h"

std::unique_ptr<IShape> ShapeFactory::create(const std::string& type, const std::vector<double>& params) {
    if (type == "circle" && params.size() == 1) {
        return std::make_unique<Circle>(params[0]);
    }
    if (type == "rectangle" && params.size() == 2) {
        return std::make_unique<Rectangle>(params[0], params[1]);
    }
    if (type == "triangle" && params.size() == 3) {
        return std::make_unique<Triangle>(params[0], params[1], params[2]);
    }
    return nullptr; // invalid input
}
