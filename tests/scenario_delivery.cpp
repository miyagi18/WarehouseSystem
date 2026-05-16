#include <iostream>
#include <iomanip>
#include "warehousemanager.h"

void run_delivery_scenario() {
    std::cout << "СЦЕНАРИЙ 1: Полный цикл поставки\n";
    WarehouseManager mgr;
    
    try {
        auto cold = mgr.CreateWarehouse("холодный", 20.0, "ул. Морозная");
        auto gen = mgr.CreateWarehouse("общий", 50.0, "ул. Центральная");
        
        auto milk = mgr.CreateProduct(1, "Молоко", 1.0, 80.0, 7);
        auto rice = mgr.CreateProduct(2, "Рис", 0.5, 100.0, 365);
        auto cheese = mgr.CreateProduct(3, "Сыр", 0.8, 300.0, 25);
        
        mgr.DeliverProducts({{milk, 10}, {cheese, 5}});
        mgr.DeliverProducts({{rice, 20}});
        
        std::cout << "Холодный склад: занято " << cold->getOccupiedVolume() << " / " << cold->getTotalVolume() << "\n";
        std::cout << "Общий склад: занято " << gen->getOccupiedVolume() << " / " << gen->getTotalVolume() << "\n";
        std::cout << "Сценарий пройден успешно!\n";
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << "\n";
    }
}