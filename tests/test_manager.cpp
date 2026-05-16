#include <catch2/catch_test_macros.hpp>
#include <stdexcept>
#include "warehousemanager.h"

TEST_CASE("WarehouseManager::CreateWarehouse & GetById") {
    WarehouseManager mgr;
    SECTION("Создание первого склада") {
        auto w = mgr.CreateWarehouse("общий", 100, "Addr");
        REQUIRE(w->getId() == 1);
        REQUIRE(mgr.GetWarehouseById(1) == w);
    }
    SECTION("Создание второго склада") {
        mgr.CreateWarehouse("общий", 100, "DummyAddr"); 
        
        auto w2 = mgr.CreateWarehouse("холодный", 200, "Addr2");
        REQUIRE(w2->getId() == 2);
        REQUIRE(w2->getType() == "холодный");
    }
    SECTION("Получение несуществующего") { REQUIRE(mgr.GetWarehouseById(99) == nullptr); }
    SECTION("Неверный тип при создании") { REQUIRE_THROWS_AS(mgr.CreateWarehouse("подвал", 100, "A"), std::invalid_argument); }
    SECTION("Нулевой объем") { REQUIRE_THROWS_AS(mgr.CreateWarehouse("общий", 0, "A"), std::invalid_argument); }
    SECTION("Пустой адрес") { REQUIRE_THROWS_AS(mgr.CreateWarehouse("общий", 100, ""), std::invalid_argument); }
}

TEST_CASE("WarehouseManager::CreateProduct & GetById") {
    WarehouseManager mgr;
    SECTION("Создание первого товара") {
        auto p = mgr.CreateProduct(1, "Milk", 1.0, 10.0, 30);
        REQUIRE(p->getId() == 1);
        REQUIRE(mgr.GetProductById(1) == p);
    }
    SECTION("Пустое название") { REQUIRE_THROWS_AS(mgr.CreateProduct(1, "", 1, 10, 30), std::invalid_argument); }
    SECTION("Отрицательный объем") { REQUIRE_THROWS_AS(mgr.CreateProduct(1, "A", -1, 10, 30), std::invalid_argument); }
    SECTION("Отрицательная цена") { REQUIRE_THROWS_AS(mgr.CreateProduct(1, "A", 1, -10, 30), std::invalid_argument); }
    SECTION("Получение несуществующего товара") { REQUIRE(mgr.GetProductById(50) == nullptr); }
    SECTION("Корректное создание с разными данными") {
        auto p = mgr.CreateProduct(5, "Cheese", 0.5, 300.0, 45);
        REQUIRE(p->getSupplierId() == 5);
        REQUIRE(p->getVolumePerUnit() == 0.5);
    }
    SECTION("Срок годности 0") {
        auto p = mgr.CreateProduct(1, "Exp", 1, 10, 0);
        REQUIRE(p->IsExpired());
    }
}

TEST_CASE("WarehouseManager::DeliverProducts") {
    WarehouseManager mgr;
    auto wh = mgr.CreateWarehouse("общий", 10.0, "Addr");
    auto p = mgr.CreateProduct(1, "Item", 1.0, 10.0, 40);

    SECTION("Успешная поставка") {
        mgr.DeliverProducts({{p, 5}});
        REQUIRE(wh->getOccupiedVolume() == 5.0);
    }
    SECTION("Пустая поставка") { REQUIRE_THROWS_AS(mgr.DeliverProducts({}), std::invalid_argument); }
    SECTION("Переполнение при поставке") { REQUIRE_THROWS_AS(mgr.DeliverProducts({{p, 11}}), std::logic_error); }
    SECTION("Несколько товаров в поставке") {
        auto p2 = mgr.CreateProduct(2, "Item2", 1.0, 10.0, 40);
        mgr.DeliverProducts({{p, 2}, {p2, 3}});
        REQUIRE(wh->getOccupiedVolume() == 5.0);
    }
    SECTION("Нет подходящих складов") {
        WarehouseManager mgr2;
        mgr2.CreateWarehouse("утилизация", 100, "Addr");
        REQUIRE_THROWS_AS(mgr2.DeliverProducts({{p, 1}}), std::logic_error);
    }
    SECTION("Поставка короткосрочного на холодный") {
        auto whC = mgr.CreateWarehouse("холодный", 10.0, "ColdAddr");
        auto pS = mgr.CreateProduct(3, "Short", 1.0, 10.0, 10);
        mgr.DeliverProducts({{pS, 2}});
        REQUIRE(whC->getOccupiedVolume() == 2.0);
    }
    SECTION("Поставка смешанного типа на сортировочный") {
        auto whS = mgr.CreateWarehouse("сортировочный", 10.0, "SortAddr");
        auto pMix1 = mgr.CreateProduct(4, "A", 1.0, 10.0, 10);
        auto pMix2 = mgr.CreateProduct(5, "B", 1.0, 10.0, 40);
        mgr.DeliverProducts({{pMix1, 1}, {pMix2, 1}});
        REQUIRE(whS->getOccupiedVolume() == 2.0);
    }
}

TEST_CASE("WarehouseManager::MoveProductsBetweenWarehouses") {
    WarehouseManager mgr;
    auto w1 = mgr.CreateWarehouse("общий", 10.0, "A");
    auto w2 = mgr.CreateWarehouse("холодный", 10.0, "B");
    auto p = mgr.CreateProduct(1, "Item", 1.0, 10.0, 30);
    w1->AddProduct(p);

    SECTION("Успешное перемещение") {
        mgr.MoveProductsBetweenWarehouses({p}, 1, 2);
        REQUIRE(w1->getProducts().empty());
        REQUIRE(w2->getProducts().size() == 1);
    }
    SECTION("Несуществующий склад-источник") { REQUIRE_THROWS_AS(mgr.MoveProductsBetweenWarehouses({p}, 99, 2), std::invalid_argument); }
    SECTION("Несуществующий склад-назначение") { REQUIRE_THROWS_AS(mgr.MoveProductsBetweenWarehouses({p}, 1, 99), std::invalid_argument); }
    SECTION("Товар не найден на источнике") {
        auto p2 = mgr.CreateProduct(2, "Item2", 1.0, 10.0, 30);
        REQUIRE_THROWS_AS(mgr.MoveProductsBetweenWarehouses({p2}, 1, 2), std::logic_error);
    }
    SECTION("Переполнение целевого склада") {
        auto wSmall = mgr.CreateWarehouse("общий", 5.0, "C"); 
        auto pBig = mgr.CreateProduct(3, "Big", 6.0, 10.0, 30); 
        w1->AddProduct(pBig); 
        REQUIRE_THROWS_AS(mgr.MoveProductsBetweenWarehouses({pBig}, 1, 3), std::logic_error);
    }
    SECTION("Перемещение сохраняет объемы") {
        mgr.MoveProductsBetweenWarehouses({p}, 1, 2);
        REQUIRE(w1->getFreeVolume() == 10.0);
        REQUIRE(w2->getOccupiedVolume() == 1.0);
    }
    SECTION("Обратное перемещение") {
        mgr.MoveProductsBetweenWarehouses({p}, 1, 2);
        mgr.MoveProductsBetweenWarehouses({p}, 2, 1);
        REQUIRE(w1->getProducts().size() == 1);
    }
}

TEST_CASE("WarehouseManager::OptimizeSortingWarehouses") {
    WarehouseManager mgr;
    auto sortW = mgr.CreateWarehouse("сортировочный", 100, "Sort");
    auto coldW = mgr.CreateWarehouse("холодный", 100, "Cold");
    auto genW = mgr.CreateWarehouse("общий", 100, "Gen");

    auto shortP = mgr.CreateProduct(1, "Short", 1.0, 10.0, 15);
    auto longP = mgr.CreateProduct(2, "Long", 1.0, 10.0, 60);
    sortW->AddProduct(shortP);
    sortW->AddProduct(longP);

    SECTION("Оптимизация всех складов") {
        mgr.OptimizeSortingWarehouses();
        REQUIRE(coldW->getProducts().size() == 1);
        REQUIRE(genW->getProducts().size() == 1);
        REQUIRE(sortW->getProducts().empty());
    }
    SECTION("Оптимизация конкретного склада") {
        mgr.OptimizeSortingWarehouses(1);
        REQUIRE(coldW->getProducts().size() == 1);
        REQUIRE(genW->getProducts().size() == 1);
    }
    

    SECTION("Частичное перемещение (нехватка места)") {
        WarehouseManager mgr4; 
        auto sortW = mgr4.CreateWarehouse("сортировочный", 100, "Sort");
        auto coldSmall = mgr4.CreateWarehouse("холодный", 1.5, "Cold2");
        auto genSmall = mgr4.CreateWarehouse("общий", 0.5, "Gen2"); 
        auto p1 = mgr4.CreateProduct(3, "A", 1.0, 10.0, 10);
        auto p2 = mgr4.CreateProduct(4, "B", 1.0, 10.0, 10);
        sortW->AddProduct(p1);
        sortW->AddProduct(p2);
        
        mgr4.OptimizeSortingWarehouses();
        REQUIRE(coldSmall->getProducts().size() == 1); 
        REQUIRE(sortW->getProducts().size() == 1);     
    }
    SECTION("Оптимизация не затрагивает другие типы") {
        auto other = mgr.CreateWarehouse("общий", 100, "Other");
        auto p = mgr.CreateProduct(5, "C", 1, 10, 10);
        other->AddProduct(p);
        mgr.OptimizeSortingWarehouses();
        REQUIRE(other->getProducts().size() == 1);
    }
    SECTION("Несуществующий ID склада") {
        REQUIRE_NOTHROW(mgr.OptimizeSortingWarehouses(999));
    }
}

TEST_CASE("WarehouseManager::MoveExpiredProducts") {
    WarehouseManager mgr;
    auto genW = mgr.CreateWarehouse("общий", 100, "Gen");
    auto dispW = mgr.CreateWarehouse("утилизация", 100, "Disp");
    auto expP = mgr.CreateProduct(1, "Exp", 1.0, 10.0, 0);
    auto goodP = mgr.CreateProduct(2, "Good", 1.0, 10.0, 30);
    genW->AddProduct(expP);
    genW->AddProduct(goodP);

    SECTION("Перемещение всех просроченных") {
        mgr.MoveExpiredProducts();
        REQUIRE(genW->GetExpiredProducts().empty());
        REQUIRE(dispW->getProducts().size() == 1);
        REQUIRE(genW->getProducts().size() == 1);
    }
    SECTION("Перемещение с конкретным ID") {
        mgr.MoveExpiredProducts(1);
        REQUIRE(dispW->getProducts().size() == 1);
    }
    SECTION("Нет склада утилизации") {
        WarehouseManager mgr2;
        mgr2.CreateWarehouse("общий", 100, "G");
        REQUIRE_THROWS_AS(mgr2.MoveExpiredProducts(), std::logic_error);
    }
    SECTION("Склад утилизации переполнен") {
        WarehouseManager mgr2;
        auto genW2 = mgr2.CreateWarehouse("общий", 100, "Gen2");
        auto dispSmall = mgr2.CreateWarehouse("утилизация", 0.5, "Disp2");
        auto exp2 = mgr2.CreateProduct(1, "Exp", 1.0, 10.0, 0);
        auto exp3 = mgr2.CreateProduct(2, "Exp2", 1.0, 10.0, -5);
        genW2->AddProduct(exp2);
        genW2->AddProduct(exp3);
        REQUIRE_NOTHROW(mgr2.MoveExpiredProducts());
        REQUIRE(dispSmall->getProducts().empty());   
        REQUIRE(genW2->GetExpiredProducts().size() == 2); 
    }
    SECTION("Несколько складов с просрочкой") {
        auto gen2 = mgr.CreateWarehouse("общий", 100, "Gen2");
        auto exp3 = mgr.CreateProduct(4, "Exp3", 1.0, 10.0, -2);
        gen2->AddProduct(exp3);
        mgr.MoveExpiredProducts();
        REQUIRE(dispW->getProducts().size() == 2);
    }
    SECTION("Нет просроченных товаров") {
        genW->RemoveProduct(1);
        REQUIRE_NOTHROW(mgr.MoveExpiredProducts());
        REQUIRE(dispW->getProducts().empty());
    }
    SECTION("Оптимизация конкретного склада игнорирует другие") {
        auto gen2 = mgr.CreateWarehouse("общий", 100, "Gen2");
        auto exp4 = mgr.CreateProduct(5, "Exp4", 1, 10, 0);
        gen2->AddProduct(exp4);
        mgr.MoveExpiredProducts(1);
        REQUIRE(dispW->getProducts().size() == 1);
        REQUIRE(gen2->GetExpiredProducts().size() == 1);
    }
}