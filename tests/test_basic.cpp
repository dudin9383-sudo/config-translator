#define CATCH_CONFIG_MAIN
#include <catch2/catch.hpp>
#include "Translator.h"

TEST_CASE("Numbers and strings", "[basic]") {
    Translator t;
    auto r = t.translate("a = 42.5;\nb = [[hello]];\n");
    REQUIRE(r.ok);
    REQUIRE(r.json.find("\"a\": 42.5") != std::string::npos);
    REQUIRE(r.json.find("\"b\": \"hello\"") != std::string::npos);
}