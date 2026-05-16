#include <iostream>
#include "warehousemanager.h"

void run_optimization_scenario() {
    std::cout << "СЦЕНАРИЙ 2: Оптимизация и утилизация\n";
    WarehouseManager mgr;
    
    try {
        auto sort = mgr.CreateWarehouse("сортировочный", 100.0, "Сортировочная");
        auto cold = mgr.CreateWarehouse("холодный", 50.0, "Холодильная");
        auto gen = mgr.CreateWarehouse("общий", 50.0, "Общая");
        auto disp = mgr.CreateWarehouse("утилизация", 20.0, "Утиль");
        
        auto shortP = mgr.CreateProduct(1, "Йогурт", 1.0, 50.0, 15);
        auto longP = mgr.CreateProduct(2, "Крупа", 1.0, 80.0, 180);
        auto expP = mgr.CreateProduct(3, "Кефир", 1.0, 40.0, 0);
        
        sort->AddProduct(shortP);
        sort->AddProduct(longP);
        gen->AddProduct(expP);
        
        std::cout << "До оптимизации: сортировочный товаров=" << sort->getProducts().size() << "\n";
        mgr.OptimizeSortingWarehouses();
        std::cout << "После оптимизации: холодный=" << cold->getProducts().size() 
                  << ", общий=" << gen->getProducts().size() << "\n";
                  
        mgr.MoveExpiredProducts();
        std::cout << "После утилизации: утилизация=" << disp->getProducts().size() << "\n";
        std::cout << "Сценарий пройден успешно!\n";
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << "\n";
    }
}