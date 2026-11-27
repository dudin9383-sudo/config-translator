#include <catch2/catch.hpp>
#include "Translator.h"

TEST_CASE("Empty dict", "[dicts]") {
    Translator t;
    auto r = t.translate("d = {};\n");
    REQUIRE(r.ok);
    REQUIRE(r.json.find("\"d\": {}") != std::string::npos);
}

TEST_CASE("Simple dict", "[dicts]") {
    Translator t;
    auto r = t.translate("d = { a => 1.0, b => [[x]] };\n");
    REQUIRE(r.ok);
    REQUIRE(r.json.find("\"a\": 1") != std::string::npos);
    REQUIRE(r.json.find("\"b\": \"x\"") != std::string::npos);
}

TEST_CASE("Nested dict", "[dicts]") {
    Translator t;
    auto r = t.translate("d = { outer => { inner => 5.0 } };\n");
    REQUIRE(r.ok);
}