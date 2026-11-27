#include <catch2/catch.hpp>
#include "Translator.h"

TEST_CASE("Syntax error", "[errors]") {
    Translator t;
    auto r = t.translate("a = ;");
    REQUIRE_FALSE(r.ok);
    REQUIRE_FALSE(r.error.empty());
}

TEST_CASE("Unknown identifier", "[errors]") {
    Translator t;
    auto r = t.translate("a = eval |foo 1.0 +|;");
    REQUIRE_FALSE(r.ok);
    REQUIRE(r.error.find("unknown identifier") != std::string::npos);
}

TEST_CASE("Mod by zero", "[errors]") {
    Translator t;
    auto r = t.translate("a = eval |5.0 0.0 mod|;");
    REQUIRE_FALSE(r.ok);
    REQUIRE(r.error.find("mod by zero") != std::string::npos);
}

TEST_CASE("Stack underflow", "[errors]") {
    Translator t;
    auto r = t.translate("a = eval |1.0 +|;");
    REQUIRE_FALSE(r.ok);
}