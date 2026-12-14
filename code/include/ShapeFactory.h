// ShapeFactory.h
#pragma once
#include <memory>
#include <string>
#include <vector>
#include "IShape.h"

class ShapeFactory {
public:
    static std::unique_ptr<IShape> create(const std::string& type, const std::vector<double>& params);
};

/*
class ShapeFactory {
public:
    static std::unique_ptr<IShape> create(const std::string& type, const std::vector<double>& params) {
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
};
*/