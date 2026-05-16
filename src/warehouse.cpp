#include "warehouse.h"
#include "utils.h"
#include <stdexcept>
#include <algorithm>
#include <iostream>
#include <iomanip>

using namespace Utils;

Warehouse::Warehouse(int id, const std::string& type, double totalVolume, const std::string& address)
    : id(id), occupiedVolume(0) {
    setType(type);
    setTotalVolume(totalVolume);
    setAddress(address);
}

void Warehouse::setType(const std::string& val) {
    // ИСПРАВЛЕНИЕ: Вызываем Utils::ToLower, который понимает кириллицу
    std::string lowerVal = ToLower(val); 
    if (lowerVal != "холодный" && lowerVal != "сортировочный" && lowerVal != "общий" && lowerVal != "утилизация")
        throw std::invalid_argument("Тип склада должен быть: холодный, сортировочный, общий или утилизация");
    type = lowerVal;
}

void Warehouse::setTotalVolume(double val) {
    if (val <= 0) throw std::invalid_argument("Объем склада должен быть положительным");
    totalVolume = val;
}

void Warehouse::setAddress(const std::string& val) {
    if (IsNullOrWhiteSpace(val)) throw std::invalid_argument("Адрес не может быть пустым");
    address = val;
}

void Warehouse::EditWarehouse(const std::string& t, double vol, const std::string& addr) {
    if (!t.empty()) setType(t);
    if (vol > 0) setTotalVolume(vol);
    if (!addr.empty()) setAddress(addr);
}

bool Warehouse::CanAddProduct(std::shared_ptr<Product> product, int quantity) const {
    return (product->getVolumePerUnit() * quantity) <= getFreeVolume();
}

void Warehouse::AddProduct(std::shared_ptr<Product> product, int quantity) {
    if (!CanAddProduct(product, quantity))
        throw std::logic_error("Недостаточно места на складе");

    for (int i = 0; i < quantity; i++) {
        products.push_back(product);
    }
    occupiedVolume += product->getVolumePerUnit() * quantity;
}

bool Warehouse::RemoveProduct(int productId) {
    auto it = std::find_if(products.begin(), products.end(),
        [productId](const std::shared_ptr<Product>& p) { return p->getId() == productId; });

    if (it != products.end()) {
        occupiedVolume -= (*it)->getVolumePerUnit();
        products.erase(it);
        return true;
    }
    return false;
}

std::vector<std::shared_ptr<Product>> Warehouse::GetExpiredProducts() const {
    std::vector<std::shared_ptr<Product>> res;
    for (const auto& p : products) if (p->IsExpired()) res.push_back(p);
    return res;
}

std::vector<std::shared_ptr<Product>> Warehouse::GetShortTermProducts() const {
    std::vector<std::shared_ptr<Product>> res;
    for (const auto& p : products) if (p->IsShortTerm()) res.push_back(p);
    return res;
}

std::vector<std::shared_ptr<Product>> Warehouse::GetLongTermProducts() const {
    std::vector<std::shared_ptr<Product>> res;
    for (const auto& p : products) if (!p->IsShortTerm() && !p->IsExpired()) res.push_back(p);
    return res;
}

double Warehouse::CalculateTotalValue() const {
    double sum = 0;
    for (const auto& p : products) sum += p->getPricePerUnit();
    return sum;
}

void Warehouse::DisplayInfo() const {
    std::cout << "=== Склад ID: " << id << " ===\n"
        << "Тип: " << type << "\n"
        << "Адрес: " << address << "\n"
        << "Общий объем: " << totalVolume << "\n"
        << "Занято: " << std::fixed << std::setprecision(2) << occupiedVolume << "\n"
        << "Свободно: " << std::fixed << std::setprecision(2) << getFreeVolume() << "\n"
        << "Количество товаров: " << products.size() << "\n";
}