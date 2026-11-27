#include "Value.h"
#include <sstream>
#include <iomanip>

Value Value::makeArray(std::vector<Value> items) {
    Value v;
    v.type_ = Type::Array;
    v.arr_ = std::move(items);
    return v;
}

Value Value::makeDict(std::map<std::string, Value> items) {
    Value v;
    v.type_ = Type::Dict;
    v.dict_ = std::move(items);
    return v;
}

double Value::asNumber() const {
    if (type_ != Type::Number) throw std::logic_error("not a number");
    return num_;
}

const std::string& Value::asString() const {
    if (type_ != Type::String) throw std::logic_error("not a string");
    return str_;
}

const std::vector<Value>& Value::asArray() const {
    if (type_ != Type::Array) throw std::logic_error("not an array");
    return arr_;
}

const std::map<std::string, Value>& Value::asDict() const {
    if (type_ != Type::Dict) throw std::logic_error("not a dict");
    return dict_;
}

static std::string escapeJson(const std::string& s) {
    std::string out;
    for (char c : s) {
        switch (c) {
            case '"':  out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n";  break;
            case '\r': out += "\\r";  break;
            case '\t': out += "\\t";  break;
            default:   out += c;
        }
    }
    return out;
}

static std::string numberToString(double n) {
    std::ostringstream os;
    if (n == static_cast<long long>(n)) {
        os << static_cast<long long>(n);
    } else {
        os << std::setprecision(15) << n;
    }
    return os.str();
}

std::string Value::toJson(int indent) const {
    std::string pad(indent * 2, ' ');
    std::string padIn((indent + 1) * 2, ' ');
    switch (type_) {
        case Type::Number: return numberToString(num_);
        case Type::String: return "\"" + escapeJson(str_) + "\"";
        case Type::Array: {
            if (arr_.empty()) return "[]";
            std::string out = "[\n";
            for (size_t i = 0; i < arr_.size(); ++i) {
                out += padIn + arr_[i].toJson(indent + 1);
                if (i + 1 < arr_.size()) out += ",";
                out += "\n";
            }
            out += pad + "]";
            return out;
        }
        case Type::Dict: {
            if (dict_.empty()) return "{}";
            std::string out = "{\n";
            size_t i = 0;
            for (const auto& [k, v] : dict_) {
                out += padIn + "\"" + escapeJson(k) + "\": " + v.toJson(indent + 1);
                if (++i < dict_.size()) out += ",";
                out += "\n";
            }
            out += pad + "}";
            return out;
        }
    }
    return "null";
}