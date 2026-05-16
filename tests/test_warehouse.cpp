#include <catch2/catch_test_macros.hpp>
#include <stdexcept>
#include "warehouse.h"

TEST_CASE("Warehouse::setType") {
    Warehouse w(1, "общий", 100, "Addr");
    SECTION("Корректный тип") { w.setType("холодный"); REQUIRE(w.getType() == "холодный"); }
    SECTION("Неверный тип") { REQUIRE_THROWS_AS(w.setType("подвальный"), std::invalid_argument); }
    SECTION("Пустой тип") { REQUIRE_THROWS_AS(w.setType(""), std::invalid_argument); }
    SECTION("Пробелы в типе") { REQUIRE_THROWS_AS(w.setType("  общий "), std::invalid_argument); }
   
}

TEST_CASE("Warehouse::setTotalVolume") {
    Warehouse w(1, "общий", 100, "Addr");
    SECTION("Положительный объём") { w.setTotalVolume(200); REQUIRE(w.getTotalVolume() == 200); }
    SECTION("Ноль") { REQUIRE_THROWS_AS(w.setTotalVolume(0), std::invalid_argument); }
    SECTION("Отрицательный") { REQUIRE_THROWS_AS(w.setTotalVolume(-50), std::invalid_argument); }
    SECTION("Дробный объём") { w.setTotalVolume(150.5); REQUIRE(w.getTotalVolume() == 150.5); }
    SECTION("Увеличение объёма") { w.setTotalVolume(500); REQUIRE(w.getFreeVolume() > 0); }
    SECTION("Минимальный положительный") { w.setTotalVolume(0.1); REQUIRE(w.getTotalVolume() > 0); }
    SECTION("Большой объём") { w.setTotalVolume(100000); REQUIRE(w.getTotalVolume() == 100000); }
}

TEST_CASE("Warehouse::setAddress") {
    Warehouse w(1, "общий", 100, "Addr");
    SECTION("Корректный адрес") { w.setAddress("ул. Ленина, 5"); REQUIRE(w.getAddress() == "ул. Ленина, 5"); }
    SECTION("Пустой адрес") { REQUIRE_THROWS_AS(w.setAddress(""), std::invalid_argument); }
    SECTION("Только пробелы") { REQUIRE_THROWS_AS(w.setAddress("   "), std::invalid_argument); }
    SECTION("Адрес с цифрами") { w.setAddress("пр. Мира 12/3"); REQUIRE(w.getAddress() == "пр. Мира 12/3"); }
    SECTION("Длинный адрес") { std::string addr(300, 'A'); w.setAddress(addr); REQUIRE(w.getAddress() == addr); }
    SECTION("Спецсимволы") { w.setAddress("склад №5 (блок Б)"); REQUIRE(w.getAddress() == "склад №5 (блок Б)"); }
    SECTION("Перезапись адреса") { w.setAddress("Новый адрес"); REQUIRE(w.getAddress() == "Новый адрес"); }
}

TEST_CASE("Warehouse::AddProduct & RemoveProduct") {
    auto p = std::make_shared<Product>(1, 1, "Milk", 1.0, 10.0, 30);
    Warehouse w(1, "общий", 10.0, "Addr");

    SECTION("Добавление в пустой склад") { w.AddProduct(p); REQUIRE(w.getProducts().size() == 1); }
    SECTION("Добавление нескольких единиц") { w.AddProduct(p, 5); REQUIRE(w.getProducts().size() == 5); }
    SECTION("Переполнение склада") { REQUIRE_THROWS_AS(w.AddProduct(p, 11), std::logic_error); }
    SECTION("Удаление существующего товара") { w.AddProduct(p); REQUIRE(w.RemoveProduct(1)); REQUIRE(w.getProducts().empty()); }
    SECTION("Удаление несуществующего") { REQUIRE_FALSE(w.RemoveProduct(99)); }
    SECTION("Удаление уменьшает occupiedVolume") { w.AddProduct(p, 3); w.RemoveProduct(1); REQUIRE(w.getOccupiedVolume() == 2.0); }
    SECTION("Добавление после удаления") { w.AddProduct(p, 2); w.RemoveProduct(1); w.AddProduct(p, 1); REQUIRE(w.getOccupiedVolume() == 2.0); }
}

TEST_CASE("Warehouse::GetExpiredProducts & GetShortTermProducts") {
    auto exp = std::make_shared<Product>(1, 1, "Exp", 1.0, 10.0, 0);
    auto shortT = std::make_shared<Product>(2, 1, "Short", 1.0, 10.0, 15);
    auto longT = std::make_shared<Product>(3, 1, "Long", 1.0, 10.0, 100);
    Warehouse w(1, "общий", 100.0, "Addr");

    SECTION("Пустой склад") { REQUIRE(w.GetExpiredProducts().empty()); REQUIRE(w.GetShortTermProducts().empty()); }
    SECTION("Только просроченные") { w.AddProduct(exp); REQUIRE(w.GetExpiredProducts().size() == 1); }
    SECTION("Только короткий срок") { w.AddProduct(shortT); REQUIRE(w.GetShortTermProducts().size() == 1); }
    SECTION("Смешанные товары") { w.AddProduct(exp); w.AddProduct(shortT); w.AddProduct(longT); 
        REQUIRE(w.GetExpiredProducts().size() == 1);
        REQUIRE(w.GetShortTermProducts().size() == 1);
        REQUIRE(w.GetLongTermProducts().size() == 1); }
    SECTION("Удаление просрочки обновляет списки") { w.AddProduct(exp); w.RemoveProduct(1); REQUIRE(w.GetExpiredProducts().empty()); }
    SECTION("Несколько просроченных") { w.AddProduct(exp); w.AddProduct(std::make_shared<Product>(4,1,"Exp2",1,10,-5)); REQUIRE(w.GetExpiredProducts().size() == 2); }
    SECTION("Граница 30 дней не считается коротким") { auto border = std::make_shared<Product>(5,1,"Border",1,10,30); w.AddProduct(border); REQUIRE(w.GetShortTermProducts().empty()); }
}

TEST_CASE("Warehouse::CalculateTotalValue") {
    auto p1 = std::make_shared<Product>(1, 1, "A", 1.0, 10.0, 30);
    auto p2 = std::make_shared<Product>(2, 1, "B", 1.0, 20.0, 30);
    Warehouse w(1, "общий", 100.0, "Addr");

    SECTION("Пустой склад = 0") { REQUIRE(w.CalculateTotalValue() == 0); }
    SECTION("Один товар") { w.AddProduct(p1); REQUIRE(w.CalculateTotalValue() == 10.0); }
    SECTION("Два разных товара") { w.AddProduct(p1); w.AddProduct(p2); REQUIRE(w.CalculateTotalValue() == 30.0); }
    SECTION("Одинаковые товары") { w.AddProduct(p1, 3); REQUIRE(w.CalculateTotalValue() == 30.0); }
    SECTION("Удаление уменьшает стоимость") { w.AddProduct(p1); w.AddProduct(p2); w.RemoveProduct(1); REQUIRE(w.CalculateTotalValue() == 20.0); }
    SECTION("Нулевая цена товара") { auto zero = std::make_shared<Product>(3,1,"Z",1,0,30); w.AddProduct(zero); REQUIRE(w.CalculateTotalValue() == 0); }
    SECTION("Дробные цены") { auto d = std::make_shared<Product>(4,1,"D",1,15.5,30); w.AddProduct(d); REQUIRE(w.CalculateTotalValue() == 15.5); }
}