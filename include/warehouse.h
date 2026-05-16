#ifndef WAREHOUSE_H
#define WAREHOUSE_H

#include "product.h"
#include <vector>
#include <string>
#include <memory>

class Warehouse {
private:
    int id;
    std::string type;
    double totalVolume;
    double occupiedVolume;
    std::string address;
    std::vector<std::shared_ptr<Product>> products;
    // УДАЛЕНО: std::string ToLower(std::string str); <-- Эта строка вызывала ошибку линковки

public:
    Warehouse(int id, const std::string& type, double totalVolume, const std::string& address);

    int getId() const { return id; }
    std::string getType() const { return type; }
    void setType(const std::string& val);

    double getTotalVolume() const { return totalVolume; }
    void setTotalVolume(double val);

    double getFreeVolume() const { return totalVolume - occupiedVolume; }
    double getOccupiedVolume() const { return occupiedVolume; }

    std::string getAddress() const { return address; }
    void setAddress(const std::string& val);

    const std::vector<std::shared_ptr<Product>>& getProducts() const { return products; }

    void EditWarehouse(const std::string& t, double vol, const std::string& addr);
    bool CanAddProduct(std::shared_ptr<Product> product, int quantity = 1) const;
    void AddProduct(std::shared_ptr<Product> product, int quantity = 1);
    bool RemoveProduct(int productId);

    std::vector<std::shared_ptr<Product>> GetExpiredProducts() const;
    std::vector<std::shared_ptr<Product>> GetShortTermProducts() const;
    std::vector<std::shared_ptr<Product>> GetLongTermProducts() const;

    double CalculateTotalValue() const;
    void DisplayInfo() const;
};

#endif // WAREHOUSE_H