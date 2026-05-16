#include <catch2/catch_test_macros.hpp>
#include <stdexcept>
#include "product.h"

TEST_CASE("Product::setName") {
    Product p(1, 1, "Base", 1.0, 10.0, 30);
    SECTION("Корректное название") { p.setName("Новый"); REQUIRE(p.getName() == "Новый"); }
    SECTION("Пустая строка") { REQUIRE_THROWS_AS(p.setName(""), std::invalid_argument); }
    SECTION("Только пробелы") { REQUIRE_THROWS_AS(p.setName("   "), std::invalid_argument); }
    SECTION("Название с пробелами внутри") { p.setName("Молоко 3.2%"); REQUIRE(p.getName() == "Молоко 3.2%"); }
    SECTION("Длинное название") { std::string longName(255, 'A'); p.setName(longName); REQUIRE(p.getName() == longName); }
    SECTION("Русские символы") { p.setName("Сыр Российский"); REQUIRE(p.getName() == "Сыр Российский"); }
    SECTION("Спецсимволы") { p.setName("Товар №1"); REQUIRE(p.getName() == "Товар №1"); }
}

TEST_CASE("Product::setVolumePerUnit") {
    Product p(1, 1, "Base", 1.0, 10.0, 30);
    SECTION("Положительный объём") { p.setVolumePerUnit(2.5); REQUIRE(p.getVolumePerUnit() == 2.5); }
    SECTION("Ноль") { REQUIRE_THROWS_AS(p.setVolumePerUnit(0), std::invalid_argument); }
    SECTION("Отрицательный объём") { REQUIRE_THROWS_AS(p.setVolumePerUnit(-1.0), std::invalid_argument); }
    SECTION("Дробное число") { p.setVolumePerUnit(0.01); REQUIRE(p.getVolumePerUnit() == 0.01); }
    SECTION("Большое число") { p.setVolumePerUnit(10000.5); REQUIRE(p.getVolumePerUnit() == 10000.5); }
    SECTION("Минимальное положительное") { p.setVolumePerUnit(1e-9); REQUIRE(p.getVolumePerUnit() > 0); }
    SECTION("Целое число") { p.setVolumePerUnit(5); REQUIRE(p.getVolumePerUnit() == 5.0); }
}

TEST_CASE("Product::setPricePerUnit") {
    Product p(1, 1, "Base", 1.0, 10.0, 30);
    SECTION("Положительная цена") { p.setPricePerUnit(100.0); REQUIRE(p.getPricePerUnit() == 100.0); }
    SECTION("Нулевая цена") { p.setPricePerUnit(0); REQUIRE(p.getPricePerUnit() == 0); }
    SECTION("Отрицательная цена") { REQUIRE_THROWS_AS(p.setPricePerUnit(-10), std::invalid_argument); }
    SECTION("Дробная цена") { p.setPricePerUnit(99.99); REQUIRE(p.getPricePerUnit() == 99.99); }
    SECTION("Большая цена") { p.setPricePerUnit(1000000); REQUIRE(p.getPricePerUnit() == 1000000); }
    SECTION("Цена с копейками") { p.setPricePerUnit(0.01); REQUIRE(p.getPricePerUnit() == 0.01); }
    SECTION("Изменение существующей") { p.setPricePerUnit(50.0); REQUIRE(p.getPricePerUnit() == 50.0); }
}

TEST_CASE("Product::IsExpired & IsShortTerm") {
    SECTION("Просрочен (0 дней)") { Product p(1,1,"A",1,1,0); REQUIRE(p.IsExpired()); REQUIRE_FALSE(p.IsShortTerm()); }
    SECTION("Просрочен (-5 дней)") { Product p(1,1,"A",1,1,-5); REQUIRE(p.IsExpired()); REQUIRE_FALSE(p.IsShortTerm()); }
    SECTION("Короткий срок (1 день)") { Product p(1,1,"A",1,1,1); REQUIRE_FALSE(p.IsExpired()); REQUIRE(p.IsShortTerm()); }
    SECTION("Короткий срок (29 дней)") { Product p(1,1,"A",1,1,29); REQUIRE_FALSE(p.IsExpired()); REQUIRE(p.IsShortTerm()); }
    SECTION("Длительный срок (30 дней)") { Product p(1,1,"A",1,1,30); REQUIRE_FALSE(p.IsExpired()); REQUIRE_FALSE(p.IsShortTerm()); }
    SECTION("Длительный срок (365 дней)") { Product p(1,1,"A",1,1,365); REQUIRE_FALSE(p.IsExpired()); REQUIRE_FALSE(p.IsShortTerm()); }
}

TEST_CASE("Product::EditProduct") {
    Product p(1, 1, "Old", 1.0, 10.0, 30);
    SECTION("Полное редактирование") {
        p.EditProduct(2, "New", 2.0, 20.0, 60);
        REQUIRE(p.getSupplierId() == 2); REQUIRE(p.getName() == "New");
        REQUIRE(p.getVolumePerUnit() == 2.0); REQUIRE(p.getPricePerUnit() == 20.0);
        REQUIRE(p.getDaysUntilExpiry() == 60);
    }
    SECTION("Сохранение поставщика") { p.EditProduct(1, "New", 1.0, 10.0, 30); REQUIRE(p.getSupplierId() == 1); }
    SECTION("Изменение срока на просрочку") { p.EditProduct(1, "A", 1.0, 10.0, -1); REQUIRE(p.IsExpired()); }
    SECTION("Изменение срока на короткий") { p.EditProduct(1, "A", 1.0, 10.0, 15); REQUIRE(p.IsShortTerm()); }
    SECTION("Нулевой объём (ошибка)") { REQUIRE_THROWS_AS(p.EditProduct(1,"A",0,10,30), std::invalid_argument); }
    SECTION("Отрицательная цена (ошибка)") { REQUIRE_THROWS_AS(p.EditProduct(1,"A",1,-1,30), std::invalid_argument); }
    SECTION("Пустое название (ошибка)") { REQUIRE_THROWS_AS(p.EditProduct(1,"",1,10,30), std::invalid_argument); }
}