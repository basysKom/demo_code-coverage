// InputParser.cpp
#include "InputParser.h"
#include <sstream>

bool InputParser::parse(const std::string& input, std::string& type, std::vector<double>& params) {
    std::istringstream iss(input);
    iss >> type;

    double value;
    while (iss >> value) {
        params.push_back(value);
    }

    return !type.empty();
}
