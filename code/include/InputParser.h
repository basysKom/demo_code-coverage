// InputParser.h
#pragma once
#include <string>
#include <vector>

class InputParser {
public:
    static bool parse(const std::string& input, std::string& type, std::vector<double>& params);
};
