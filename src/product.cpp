#include "product.h"
#include "utils.h"
#include <stdexcept>
#include <iostream>
#include <iomanip>

using namespace Utils;

Product::Product(int id, int supplierId, const std::string& name, double volumePerUnit, double pricePerUnit, int daysUntilExpiry)
    : id(id), supplierId(supplierId), daysUntilExpiry(daysUntilExpiry) {
    setName(name);              // Проверка на пустое название
    setVolumePerUnit(volumePerUnit); // Проверка на > 0
    setPricePerUnit(pricePerUnit);   // Проверка на >= 0
}

void Product::setName(const std::string& val) {
    if (IsNullOrWhiteSpace(val)) throw std::invalid_argument("Название товара не может быть пустым");
    name = val;
}

void Product::setVolumePerUnit(double val) {
    if (val <= 0) throw std::invalid_argument("Объем единицы товара должен быть положительным");
    volumePerUnit = val;
}

void Product::setPricePerUnit(double val) {
    if (val < 0) throw std::invalid_argument("Цена не может быть отрицательной");
    pricePerUnit = val;
}

void Product::EditProduct(int sId, const std::string& n, double vol, double price, int days) {
    setSupplierId(sId);
    setName(n);
    setVolumePerUnit(vol);
    setPricePerUnit(price);
    setDaysUntilExpiry(days);
}

void Product::DisplayInfo() const {
    std::cout << "Товар ID: " << id << "\n"
        << "  Название: " << name << "\n"
        << "  ID поставщика: " << supplierId << "\n"
        << "  Объем за единицу: " << volumePerUnit << "\n"
        << "  Цена за единицу: " << std::fixed << std::setprecision(2) << pricePerUnit << " руб.\n"
        << "  Дней до истечения срока: " << daysUntilExpiry << "\n";
}