#include "warehousemanager.h"
#include "utils.h"
#include <stdexcept>
#include <algorithm>
#include <cmath>
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>

using namespace Utils;

// === Вспомогательные методы ===
void WarehouseManager::LogMovement(std::shared_ptr<Product> product, int quantity, const std::string& from, const std::string& to) const {
    std::cout << "[ЛОГ] Товар: '" << product->getName() << "' (ID: " << product->getId() << "), "
              << "Объем: " << std::fixed << std::setprecision(2) << (product->getVolumePerUnit() * quantity) << ", "
              << "Откуда: " << from << ", Куда: " << to << "\n";
}

void WarehouseManager::MoveProductsToSpecificType(const std::vector<std::shared_ptr<Product>>& prods, const std::string& targetType, std::shared_ptr<Warehouse> sourceWarehouse) {
    std::vector<std::shared_ptr<Warehouse>> targetWarehouses;
    for (auto& w : warehouses) 
        if (w->getType() == targetType) targetWarehouses.push_back(w);

    std::sort(targetWarehouses.begin(), targetWarehouses.end(),
        [](const auto& a, const auto& b) { return a->getFreeVolume() > b->getFreeVolume(); });

    if (targetWarehouses.empty()) throw std::logic_error("Нет складов типа '" + targetType + "'");

    for (const auto& product : prods) {
        bool moved = false;
        for (auto& tw : targetWarehouses) {
            if (tw->CanAddProduct(product)) {
                if (sourceWarehouse->RemoveProduct(product->getId())) {
                    tw->AddProduct(product);
                    LogMovement(product, 1, sourceWarehouse->getAddress(), tw->getAddress());
                    moved = true;
                    break;
                }
            }
        }
        if (!moved) std::cout << "Внимание: не удалось переместить товар " << product->getId() << " на склад типа '" + targetType + "'\n";
    }
}

// === CRUD ===
std::shared_ptr<Warehouse> WarehouseManager::CreateWarehouse(const std::string& type, double vol, const std::string& addr) {
    auto w = std::make_shared<Warehouse>(nextWarehouseId++, type, vol, addr);
    warehouses.push_back(w);
    SaveToFile("warehouse_data.txt");
    return w;
}

std::shared_ptr<Warehouse> WarehouseManager::GetWarehouseById(int id) const {
    auto it = std::find_if(warehouses.begin(), warehouses.end(), [id](const auto& w) { return w->getId() == id; });
    return it != warehouses.end() ? *it : nullptr;
}

bool WarehouseManager::DeleteWarehouse(int id) {
    auto it = std::find_if(warehouses.begin(), warehouses.end(), [id](const auto& w) { return w->getId() == id; });
    if (it != warehouses.end()) { warehouses.erase(it); SaveToFile("warehouse_data.txt"); return true; }
    return false;
}

std::shared_ptr<Product> WarehouseManager::CreateProduct(int supId, const std::string& name, double vol, double price, int days) {
    auto p = std::make_shared<Product>(nextProductId++, supId, name, vol, price, days);
    allProducts.push_back(p);
    SaveToFile("warehouse_data.txt");
    return p;
}

std::shared_ptr<Product> WarehouseManager::GetProductById(int id) const {
    auto it = std::find_if(allProducts.begin(), allProducts.end(), [id](const auto& p) { return p->getId() == id; });
    return it != allProducts.end() ? *it : nullptr;
}

bool WarehouseManager::DeleteProduct(int id) {
    for (auto& w : warehouses) w->RemoveProduct(id);
    auto it = std::find_if(allProducts.begin(), allProducts.end(), [id](const auto& p) { return p->getId() == id; });
    if (it != allProducts.end()) { allProducts.erase(it); SaveToFile("warehouse_data.txt"); return true; }
    return false;
}

// === АЛГОРИТМЫ СОРТИРОВКИ И ПЕРЕМЕЩЕНИЯ (ПОЛНЫЕ) ===
void WarehouseManager::DeliverProducts(const std::vector<std::pair<std::shared_ptr<Product>, int>>& delivery) {
    if (delivery.empty()) throw std::invalid_argument("Поставка не может быть пустой");

    bool allLongTerm = std::all_of(delivery.begin(), delivery.end(), [](const auto& d) { return d.first->getDaysUntilExpiry() >= 30; });
    bool allShortTerm = std::all_of(delivery.begin(), delivery.end(), [](const auto& d) { return d.first->getDaysUntilExpiry() < 30; });

    std::string targetType = allLongTerm ? "общий" : (allShortTerm ? "холодный" : "сортировочный");

    std::vector<std::shared_ptr<Warehouse>> suitable;
    for (auto& w : warehouses) if (w->getType() == targetType) suitable.push_back(w);

    std::sort(suitable.begin(), suitable.end(), [](const auto& a, const auto& b) { return a->getFreeVolume() > b->getFreeVolume(); });

    if (suitable.empty()) throw std::logic_error("Нет подходящих складов типа '" + targetType + "'");

    for (const auto& [product, quantity] : delivery) {
        bool placed = false;
        int remaining = quantity;

        for (auto& w : suitable) {
            int canTake = static_cast<int>(std::floor(w->getFreeVolume() / product->getVolumePerUnit()));
            if (canTake > 0) {
                int take = std::min(canTake, remaining);
                w->AddProduct(product, take);
                LogMovement(product, take, "поставка", w->getAddress());
                remaining -= take;
                if (remaining == 0) { placed = true; break; }
            }
        }
        if (!placed) throw std::logic_error("Не удалось разместить товар '" + product->getName() + "' на складах типа '" + targetType + "'");
    }
    SaveToFile("warehouse_data.txt");
}

void WarehouseManager::OptimizeSortingWarehouses(std::optional<int> specificId) {
    for (auto& w : warehouses) {
        if (w->getType() == "сортировочный" && (!specificId.has_value() || w->getId() == specificId.value())) {
            MoveProductsToSpecificType(w->GetShortTermProducts(), "холодный", w);
            MoveProductsToSpecificType(w->GetLongTermProducts(), "общий", w);
        }
    }
    SaveToFile("warehouse_data.txt");
}

void WarehouseManager::MoveProductsBetweenWarehouses(const std::vector<std::shared_ptr<Product>>& prods, int fromId, int toId) {
    auto fromW = GetWarehouseById(fromId);
    auto toW = GetWarehouseById(toId);
    if (!fromW || !toW) throw std::invalid_argument("Один из складов не найден");

    for (const auto& p : prods) {
        if (!fromW->RemoveProduct(p->getId())) throw std::logic_error("Товар " + std::to_string(p->getId()) + " не найден на складе " + std::to_string(fromId));
        if (!toW->CanAddProduct(p)) throw std::logic_error("Недостаточно места на целевом складе для товара " + std::to_string(p->getId()));
        toW->AddProduct(p);
        LogMovement(p, 1, fromW->getAddress(), toW->getAddress());
    }
    SaveToFile("warehouse_data.txt");
}

void WarehouseManager::MoveExpiredProducts(std::optional<int> specificId) {
    std::shared_ptr<Warehouse> disposalW = nullptr;
    for (auto& w : warehouses) if (w->getType() == "утилизация") { disposalW = w; break; }
    if (!disposalW) throw std::logic_error("Нет складов утилизации");

    for (auto& w : warehouses) {
        if (w->getType() != "утилизация" && (!specificId.has_value() || w->getId() == specificId.value())) {
            auto expired = w->GetExpiredProducts();
            for (const auto& p : expired) {
                if (w->RemoveProduct(p->getId())) {
                    if (disposalW->CanAddProduct(p)) {
                        disposalW->AddProduct(p);
                        LogMovement(p, 1, w->getAddress(), disposalW->getAddress());
                    } else {
                        w->AddProduct(p); // Вернуть, если на утилизации нет места
                    }
                }
            }
        }
    }
    SaveToFile("warehouse_data.txt");
}

// === ТЕСТОВЫЕ ДАННЫЕ И АНАЛИТИКА ===
void WarehouseManager::CreateTestData() {
    auto cold = CreateWarehouse("холодный", 1000, "ул. Холодильная, 1");
    auto sorting = CreateWarehouse("сортировочный", 2000, "ул. Сортировочная, 2");
    auto general = CreateWarehouse("общий", 1500, "ул. Общая, 3");
    auto disposal = CreateWarehouse("утилизация", 500, "ул. Утилизационная, 4");

    auto milk = CreateProduct(1, "Молоко", 1.0, 80.0, 5);
    auto cheese = CreateProduct(1, "Сыр", 0.5, 300.0, 45);
    auto meat = CreateProduct(2, "Мясо", 2.0, 500.0, 7);
    auto rice = CreateProduct(2, "Рис", 0.8, 100.0, 365);
    auto expired = CreateProduct(3, "Просроченный йогурт", 0.3, 50.0, 0);

    cold->AddProduct(milk, 10);
    cold->AddProduct(meat, 5);
    general->AddProduct(cheese, 20);
    general->AddProduct(rice, 30);
    general->AddProduct(expired, 2);
    
    std::cout << "Тестовые данные успешно созданы!\n";
    SaveToFile("warehouse_data.txt");
}

void WarehouseManager::AnalyzeWarehouseNetwork() const {
    std::cout << "=== Анализ складской сети ===\n";
    for (const auto& w : warehouses) {
        std::cout << "\nСклад ID: " << w->getId() << " (" << w->getType() << ")\n"
                  << "Адрес: " << w->getAddress() << "\n"
                  << "Товаров: " << w->getProducts().size() << "\n"
                  << "Просроченных: " << w->GetExpiredProducts().size() << "\n"
                  << "Загруженность: " << std::fixed << std::setprecision(1) 
                  << (w->getOccupiedVolume() / w->getTotalVolume() * 100.0) << "%\n";
    }
}

double WarehouseManager::CalculateWarehouseValue(int id) const {
    auto w = GetWarehouseById(id);
    if (!w) throw std::invalid_argument("Склад не найден");
    return w->CalculateTotalValue();
}

// === ФАЙЛОВОЕ СОХРАНЕНИЕ/ЗАГРУЗКА ===
void WarehouseManager::SaveToFile(const std::string& filepath) const {
    std::ofstream file(filepath);
    if (!file.is_open()) throw std::runtime_error("Ошибка сохранения файла");

    file << "#WAREHOUSES\n";
    for (const auto& w : warehouses) {
        file << w->getId() << ";" << w->getType() << ";" << w->getTotalVolume() << ";" 
             << w->getOccupiedVolume() << ";" << w->getAddress() << "\n";
    }

    file << "#PRODUCTS\n";
    for (const auto& p : allProducts) {
        file << p->getId() << ";" << p->getSupplierId() << ";" << p->getName() << ";"
             << p->getVolumePerUnit() << ";" << p->getPricePerUnit() << ";" << p->getDaysUntilExpiry() << "\n";
    }

    file << "#LOCATIONS\n";
    for (const auto& w : warehouses) {
        for (const auto& p : w->getProducts()) {
            file << w->getId() << ";" << p->getId() << "\n";
        }
    }
    file << "#NEXT_IDS\n" << nextWarehouseId << ";" << nextProductId << "\n";
}

void WarehouseManager::LoadFromFile(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) return;

    std::string line, section;
    warehouses.clear(); allProducts.clear();
    nextWarehouseId = 1; nextProductId = 1;
    std::vector<std::pair<int, int>> locations;

    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') { section = line.substr(1); continue; }
        std::istringstream iss(line); std::string token;

        if (section == "WAREHOUSES") {
            int id; double vol, occ; std::string type, addr;
            std::getline(iss, token, ';'); id = std::stoi(token);
            std::getline(iss, type, ';');
            std::getline(iss, token, ';'); vol = std::stod(token);
            std::getline(iss, token, ';'); occ = std::stod(token);
            std::getline(iss, addr);
            auto w = std::make_shared<Warehouse>(id, type, vol, addr);
            warehouses.push_back(w);
            if (id >= nextWarehouseId) nextWarehouseId = id + 1;
        }
        else if (section == "PRODUCTS") {
            int id, sId, days; double vol, price; std::string name;
            std::getline(iss, token, ';'); id = std::stoi(token);
            std::getline(iss, token, ';'); sId = std::stoi(token);
            std::getline(iss, name, ';');
            std::getline(iss, token, ';'); vol = std::stod(token);
            std::getline(iss, token, ';'); price = std::stod(token);
            std::getline(iss, token); days = std::stoi(token);
            auto p = std::make_shared<Product>(id, sId, name, vol, price, days);
            allProducts.push_back(p);
            if (id >= nextProductId) nextProductId = id + 1;
        }
        else if (section == "LOCATIONS") {
            int wId, pId;
            std::getline(iss, token, ';'); wId = std::stoi(token);
            std::getline(iss, token); pId = std::stoi(token);
            locations.push_back({wId, pId});
        }
        else if (section == "NEXT_IDS") {
            std::getline(iss, token, ';'); nextWarehouseId = std::stoi(token);
            std::getline(iss, token); nextProductId = std::stoi(token);
        }
    }
    for (const auto& loc : locations) {
        auto w = GetWarehouseById(loc.first);
        auto p = GetProductById(loc.second);
        if (w && p) w->AddProduct(p);
    }
}