#pragma once
#include "Value.h"
#include <string>
#include <map>

class Translator {
public:
    struct Result {
        bool ok = false;
        std::string json;
        std::string error;
    };

    Result translate(const std::string& source);

private:
    std::map<std::string, Value> constants_;

    Value evalPostfix(const std::vector<std::string>& tokens,
                      int line, int col);
    double applyBinary(double a, double b, const std::string& op,
                       int line, int col);
};