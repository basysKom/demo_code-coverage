// main.cpp
#include <iostream>
#include "InputParser.h"
#include "ShapeFactory.h"
#include "OutputFormatter.h"

int main() {
    std::cout << "Enter shape and parameters (e.g., 'circle 5' or 'rectangle 4 6'):\n";

    std::string line;
    std::getline(std::cin, line);

    std::string type;
    std::vector<double> params;
    if (!InputParser::parse(line, type, params)) {
        std::cerr << "Invalid input.\n";
        return 1;
    }

    auto shape = ShapeFactory::create(type, params);
    if (!shape) {
        std::cerr << "Could not create shape. Check parameters.\n";
        return 1;
    }

    std::cout << OutputFormatter::format(*shape) << std::endl;
    return 0;
}
