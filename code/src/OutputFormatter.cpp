// OutputFormatter.cpp
#include "OutputFormatter.h"
#include <sstream>

std::string OutputFormatter::format(const IShape& shape) {
    std::ostringstream oss;
    oss << "Area: " << shape.area() << ", Perimeter: " << shape.perimeter();
    return oss.str();
}
