// OutputFormatter.h
#pragma once
#include "IShape.h"
#include <string>

class OutputFormatter {
public:
    static std::string format(const IShape& shape);
};
