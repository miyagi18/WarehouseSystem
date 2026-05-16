#include <catch2/catch_test_macros.hpp>
#include "utils.h"

TEST_CASE("Utils::IsNullOrWhiteSpace") {
    SECTION("Пустая строка") { REQUIRE(Utils::IsNullOrWhiteSpace("")); }
    SECTION("Только пробелы") { REQUIRE(Utils::IsNullOrWhiteSpace("   ")); }
    SECTION("Табуляции и переносы") { REQUIRE(Utils::IsNullOrWhiteSpace("\t\n\r ")); }
    SECTION("Строка с символами") { REQUIRE_FALSE(Utils::IsNullOrWhiteSpace("a")); }
    SECTION("Пробелы и символы") { REQUIRE_FALSE(Utils::IsNullOrWhiteSpace("  a  ")); }
    SECTION("Длинная строка с пробелами") { REQUIRE_FALSE(Utils::IsNullOrWhiteSpace("test string")); }
    SECTION("Одиночный символ-пробел") { REQUIRE(Utils::IsNullOrWhiteSpace(" ")); }
}

TEST_CASE("Utils::ToLower") {
    SECTION("Строчные буквы") { REQUIRE(Utils::ToLower("abc") == "abc"); }
    SECTION("Заглавные буквы") { REQUIRE(Utils::ToLower("ABC") == "abc"); }
    SECTION("Смешанный регистр") { REQUIRE(Utils::ToLower("AbCd") == "abcd"); }
    SECTION("Цифры и символы") { REQUIRE(Utils::ToLower("123!@#") == "123!@#"); }
    SECTION("Пустая строка") { REQUIRE(Utils::ToLower("") == ""); }
    SECTION("Пробелы") { REQUIRE(Utils::ToLower("  A  ") == "  a  "); }
}