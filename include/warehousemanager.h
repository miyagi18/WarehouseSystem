#ifndef WAREHOUSEMANAGER_H
#define WAREHOUSEMANAGER_H

#include "warehouse.h"
#include <vector>
#include <memory>
#include <optional>
#include <string>

class WarehouseManager {
private:
    std::vector<std::shared_ptr<Warehouse>> warehouses;
    std::vector<std::shared_ptr<Product>> allProducts;
    int nextWarehouseId = 1;
    int nextProductId = 1;

    // Внутренние алгоритмы сортировки и логирования
    void MoveProductsToSpecificType(const std::vector<std::shared_ptr<Product>>& prods, const std::string& targetType, std::shared_ptr<Warehouse> sourceWarehouse);
    void LogMovement(std::shared_ptr<Product> product, int quantity, const std::string& from, const std::string& to) const;

public:
    const std::vector<std::shared_ptr<Warehouse>>& getWarehouses() const { return warehouses; }
    const std::vector<std::shared_ptr<Product>>& getAllProducts() const { return allProducts; }

    std::shared_ptr<Warehouse> CreateWarehouse(const std::string& type, double vol, const std::string& addr);
    std::shared_ptr<Warehouse> GetWarehouseById(int id) const;
    bool DeleteWarehouse(int id);

    std::shared_ptr<Product> CreateProduct(int supId, const std::string& name, double vol, double price, int days);
    std::shared_ptr<Product> GetProductById(int id) const;
    bool DeleteProduct(int id);

    // Полные алгоритмы из вашего исходника
    void DeliverProducts(const std::vector<std::pair<std::shared_ptr<Product>, int>>& delivery);
    void OptimizeSortingWarehouses(std::optional<int> specificId = std::nullopt);
    void MoveProductsBetweenWarehouses(const std::vector<std::shared_ptr<Product>>& prods, int fromId, int toId);
    void MoveExpiredProducts(std::optional<int> specificId = std::nullopt);

    void CreateTestData();
    void AnalyzeWarehouseNetwork() const;
    double CalculateWarehouseValue(int id) const;

    // Сохранение/загрузка (требование ТЗ)
    void SaveToFile(const std::string& filepath) const;
    void LoadFromFile(const std::string& filepath);
};

#endif // WAREHOUSEMANAGER_H