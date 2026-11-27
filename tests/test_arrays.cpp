#include <catch2/catch.hpp>
#include "Translator.h"

TEST_CASE("Empty array", "[arrays]") {
    Translator t;
    auto r = t.translate("arr = list();\n");
    REQUIRE(r.ok);
    REQUIRE(r.json.find("\"arr\": []") != std::string::npos);
}

TEST_CASE("Numeric array", "[arrays]") {
    Translator t;
    auto r = t.translate("arr = list(1.0, 2.0, 3.0);\n");
    REQUIRE(r.ok);
    REQUIRE(r.json.find("\"arr\": [") != std::string::npos);
}

TEST_CASE("Nested array", "[arrays]") {
    Translator t;
    auto r = t.translate("arr = list(list(1.0), list(2.0, 3.0));\n");
    REQUIRE(r.ok);
}