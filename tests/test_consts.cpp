#include <catch2/catch.hpp>
#include "Translator.h"

TEST_CASE("Simple add", "[consts]") {
    Translator t;
    auto r = t.translate("c = eval |2.0 3.0 +|;\n");
    REQUIRE(r.ok);
    REQUIRE(r.json.find("\"c\": 5") != std::string::npos);
}

TEST_CASE("Add via names", "[consts]") {
    Translator t;
    auto r = t.translate("a = 2.0;\nb = 3.0;\nc = eval |a b +|;\n");
    REQUIRE(r.ok);
    REQUIRE(r.json.find("\"c\": 5") != std::string::npos);
}

TEST_CASE("Sub mul mod", "[consts]") {
    Translator t;
    auto r = t.translate(
        "x = eval |10.0 3.0 -|;\n"
        "y = eval |4.0 5.0 *|;\n"
        "z = eval |17.0 5.0 mod|;\n");
    REQUIRE(r.ok);
    REQUIRE(r.json.find("\"x\": 7") != std::string::npos);
    REQUIRE(r.json.find("\"y\": 20") != std::string::npos);
    REQUIRE(r.json.find("\"z\": 2") != std::string::npos);
}