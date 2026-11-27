#pragma once
#include <string>
#include <vector>
#include <map>
#include <variant>
#include <memory>
#include <stdexcept>

class TranslationError : public std::runtime_error {
public:
    TranslationError(const std::string& msg, int line, int col)
        : std::runtime_error(msg + " (line " + std::to_string(line) +
                             ", col " + std::to_string(col) + ")") {}
};

class Value {
public:
    enum class Type { Number, String, Array, Dict };

    Value() : type_(Type::Number), num_(0.0) {}
    explicit Value(double n) : type_(Type::Number), num_(n) {}
    explicit Value(const std::string& s) : type_(Type::String), str_(s) {}

    static Value makeArray(std::vector<Value> items);
    static Value makeDict(std::map<std::string, Value> items);

    Type type() const { return type_; }
    double asNumber() const;
    const std::string& asString() const;
    const std::vector<Value>& asArray() const;
    const std::map<std::string, Value>& asDict() const;
    std::string toJson(int indent = 0) const;

private:
    Type type_;
    double num_ = 0.0;
    std::string str_;
    std::vector<Value> arr_;
    std::map<std::string, Value> dict_;
};