#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <iomanip>
#include <fstream>
#include "warehousemanager.h"
#include "utils.h"

using namespace Utils;

static WarehouseManager manager;

// ==================== УТИЛИТЫ ИНТЕРФЕЙСА ====================

void ShowWarehouseDetails() {
    ClearConsole();
    std::cout << "=== ДЕТАЛИ СКЛАДА ===\nВведите ID склада: ";
    int id;
    if (!TryParseInt(ReadLine(), id)) { std::cout << "Неверный ID!\n"; return; }

    auto w = manager.GetWarehouseById(id);
    if (!w) {
        std::cout << "Склад не найден!\n";
    } else {
        // Вызываем метод DisplayInfo() из класса Warehouse, который показывает всё:
        // ID, Тип, Адрес, Объемы, Список товаров
        w->DisplayInfo(); 
        
        // Дополнительно выводим стоимость (если метод есть в WarehouseManager)
        try {
            std::cout << "\n💰 Общая стоимость товаров на складе: " 
                      << std::fixed << std::setprecision(2) 
                      << manager.CalculateWarehouseValue(id) << " руб.\n";
        } catch (...) {}
    }
}

void ShowAllWarehouses() {
    ClearConsole();
    std::cout << "=== ВСЕ СКЛАДЫ ===\n\n";
    if (manager.getWarehouses().empty()) { std::cout << "Склады отсутствуют.\n"; return; }

    for (const auto& w : manager.getWarehouses()) {
        std::cout << "ID: " << w->getId() << ", Тип: " << w->getType() << ", Адрес: " << w->getAddress() << "\n"
            << "  Объем: " << std::fixed << std::setprecision(2) << w->getTotalVolume()
            << " (занято: " << w->getOccupiedVolume() << ", свободно: " << w->getFreeVolume() << ")\n"
            << "  Товаров: " << w->getProducts().size() << "\n\n";
    }
}

void ShowAllProducts() {
    ClearConsole();
    std::cout << "=== ВСЕ ТОВАРЫ ===\n\n";
    if (manager.getAllProducts().empty()) { std::cout << "Товары отсутствуют.\n"; return; }

    for (const auto& p : manager.getAllProducts()) {
        std::cout << "ID: " << p->getId() << ", Название: " << p->getName() << ", Поставщик: " << p->getSupplierId() << "\n"
            << "  Объем: " << p->getVolumePerUnit() << ", Цена: " << p->getPricePerUnit() << " руб., Срок: " << p->getDaysUntilExpiry() << " дн.\n"
            << "  Статус: " << (p->IsExpired() ? "ПРОСРОЧЕН" : (p->IsShortTerm() ? "Короткий срок" : "Длительный срок")) << "\n\n";
    }
}

// ==================== УПРАВЛЕНИЕ СКЛАДАМИ ====================

void CreateWarehouse() {
    ClearConsole();
    std::cout << "=== СОЗДАНИЕ НОВОГО СКЛАДА ===\n";
    try {
        std::cout << "Тип склада (холодный/сортировочный/общий/утилизация): ";
        std::string type = ReadLine();

        std::cout << "Объем склада: ";
        double volume;
        if (!TryParseDouble(ReadLine(), volume) || volume <= 0) {
            std::cout << "Ошибка: объем должен быть положительным числом!\n"; return;
        }

        std::cout << "Адрес склада: ";
        std::string address = ReadLine();

        manager.CreateWarehouse(type, volume, address);
        std::cout << "\nСклад успешно создан!\n";
    }
    catch (const std::exception& ex) { std::cout << "Ошибка: " << ex.what() << "\n"; }
}

void EditWarehouse() {
    ClearConsole();
    std::cout << "=== РЕДАКТИРОВАНИЕ СКЛАДА ===\n";
    std::cout << "Введите ID склада для редактирования: ";
    int id;
    if (!TryParseInt(ReadLine(), id)) { std::cout << "Неверный ID!\n"; return; }

    auto w = manager.GetWarehouseById(id);
    if (!w) { std::cout << "Склад не найден!\n"; return; }

    try {
        std::cout << "\nТекущие данные склада ID: " << w->getId() << "\n"
            << "Тип: " << w->getType() << "\nОбъем: " << w->getTotalVolume() << "\nАдрес: " << w->getAddress() << "\n";

        std::cout << "\nНовый тип (оставьте пустым, чтобы не менять): "; std::string newType = ReadLine();
        std::cout << "Новый объем (оставьте 0, чтобы не менять): ";
        double newVolume; if (!TryParseDouble(ReadLine(), newVolume)) newVolume = 0;
        std::cout << "Новый адрес (оставьте пустым, чтобы не менять): "; std::string newAddress = ReadLine();

        w->EditWarehouse(newType, newVolume, newAddress);
        std::cout << "Склад успешно обновлен!\n";
    }
    catch (const std::exception& ex) { std::cout << "Ошибка: " << ex.what() << "\n"; }
}

void ManageWarehouses() {
    while (true) {
        ClearConsole();
        std::cout << "=== УПРАВЛЕНИЕ СКЛАДАМИ ===\n\n"
            << "1. Создать новый склад\n"
            << "2. Просмотреть все склады\n"
            << "3. Просмотреть детали склада (Список товаров)\n" // <--- ПУНКТ 3
            << "4. Редактировать склад\n"
            << "0. Назад\n\nВыберите действие: ";
        int choice;
        if (TryParseInt(ReadLine(), choice)) {
            switch (choice) {
            case 1: CreateWarehouse(); break;
            case 2: ShowAllWarehouses(); break;
            case 3: ShowWarehouseDetails(); break; // <--- ВЫЗОВ ФУНКЦИИ ДЕТАЛЕЙ
            case 4: EditWarehouse(); break;
            case 0: return;
            default: std::cout << "Неверный пункт!\n"; break;
            }
        }
        WaitForKey();
    }
}

// ==================== УПРАВЛЕНИЕ ТОВАРАМИ ====================

void CreateProduct() {
    ClearConsole();
    std::cout << "=== СОЗДАНИЕ НОВОГО ТОВАРА ===\n";
    try {
        std::cout << "ID поставщика: "; int sId; if (!TryParseInt(ReadLine(), sId)) return;
        std::cout << "Название товара: "; std::string name = ReadLine();
        std::cout << "Объем одной единицы: "; double vol; if (!TryParseDouble(ReadLine(), vol)) return;
        std::cout << "Цена за единицу: "; double price; if (!TryParseDouble(ReadLine(), price)) return;
        std::cout << "Количество дней до окончания срока годности: "; int days; if (!TryParseInt(ReadLine(), days)) return;

        manager.CreateProduct(sId, name, vol, price, days);
        std::cout << "\nТовар успешно создан!\n";
    }
    catch (const std::exception& ex) { std::cout << "Ошибка: " << ex.what() << "\n"; }
}

void EditProduct() {
    ClearConsole();
    std::cout << "=== РЕДАКТИРОВАНИЕ ТОВАРА ===\nВведите ID товара: ";
    int id; if (!TryParseInt(ReadLine(), id)) return;

    auto p = manager.GetProductById(id);
    if (!p) { std::cout << "Товар не найден!\n"; return; }

    try {
        std::cout << "\nТекущие данные товара ID: " << p->getId() << "\nНазвание: " << p->getName()
            << "\nID поставщика: " << p->getSupplierId() << "\nОбъем: " << p->getVolumePerUnit()
            << "\nЦена: " << p->getPricePerUnit() << "\nСрок годности: " << p->getDaysUntilExpiry() << " дн.\n";

        std::cout << "\nНовый ID поставщика (0 - не менять): "; int nSId; if (!TryParseInt(ReadLine(), nSId)) nSId = 0;
        std::cout << "Новое название (пусто - не менять): "; std::string nName = ReadLine();
        std::cout << "Новый объем (0 - не менять): "; double nVol; if (!TryParseDouble(ReadLine(), nVol)) nVol = 0;
        std::cout << "Новая цена (-1 - не менять): "; double nPrice; if (!TryParseDouble(ReadLine(), nPrice)) nPrice = -1;
        std::cout << "Новый срок годности (-1 - не менять): "; int nDays; if (!TryParseInt(ReadLine(), nDays)) nDays = -1;

        p->EditProduct(
            nSId == 0 ? p->getSupplierId() : nSId,
            IsNullOrWhiteSpace(nName) ? p->getName() : nName,
            nVol == 0 ? p->getVolumePerUnit() : nVol,
            nPrice == -1 ? p->getPricePerUnit() : nPrice,
            nDays == -1 ? p->getDaysUntilExpiry() : nDays
        );
        std::cout << "Товар успешно обновлен!\n";
    }
    catch (const std::exception& ex) { std::cout << "Ошибка: " << ex.what() << "\n"; }
}

void DeleteProduct() {
    ClearConsole();
    std::cout << "=== УДАЛЕНИЕ ТОВАРА ===\nВведите ID товара для удаления: ";
    int id; if (!TryParseInt(ReadLine(), id)) return;

    auto p = manager.GetProductById(id);
    if (!p) { std::cout << "Товар не найден!\n"; return; }

    std::cout << "Вы уверены, что хотите удалить товар '" << p->getName() << "' (ID: " << p->getId() << ")? (да/нет): ";
    std::string confirm = ToLower(ReadLine());

    if (confirm == "да" || confirm == "y") {
        manager.DeleteProduct(id);
        std::cout << "Товар удален!\n";
    }
}

void ManageProducts() {
    while (true) {
        ClearConsole();
        std::cout << "=== УПРАВЛЕНИЕ ТОВАРАМИ ===\n\n"
            << "1. Создать новый товар\n"
            << "2. Просмотреть все товары\n"
            << "3. Редактировать товар\n"
            << "4. Удалить товар\n"
            << "0. Назад\n\nВыберите действие: ";
        int choice;
        if (TryParseInt(ReadLine(), choice)) {
            switch (choice) {
            case 1: CreateProduct(); break;
            case 2: ShowAllProducts(); break;
            case 3: EditProduct(); break;
            case 4: DeleteProduct(); break;
            case 0: return;
            default: std::cout << "Неверный пункт!\n"; break;
            }
        }
        WaitForKey();
    }
}

// ==================== ПОСТАВКИ ====================

void CreateDelivery() {
    ClearConsole();
    std::cout << "=== СОЗДАНИЕ НОВОЙ ПОСТАВКИ ===\n";
    if (manager.getAllProducts().empty()) { std::cout << "Сначала создайте товары!\n"; return; }

    std::vector<std::pair<std::shared_ptr<Product>, int>> delivery;
    bool addingMore = true;

    while (addingMore) {
        std::cout << "\nДоступные товары:\n";
        ShowAllProducts();

        std::cout << "Введите ID товара для добавления: ";
        int pId; if (!TryParseInt(ReadLine(), pId)) continue;

        auto p = manager.GetProductById(pId);
        if (!p) { std::cout << "Товар не найден!\n"; continue; }

        std::cout << "Введите количество: ";
        int q; if (!TryParseInt(ReadLine(), q) || q <= 0) continue;

        delivery.push_back({ p, q });
        std::cout << "Добавлено: " << p->getName() << " x" << q << "\n";

        std::cout << "\nДобавить еще товар? (да/нет): ";
        std::string resp = ToLower(ReadLine());
        addingMore = (resp == "да" || resp == "y");
    }

    if (delivery.empty()) { std::cout << "Поставка пуста!\n"; return; }

    try {
        std::cout << "\nОбработка поставки (автоматическое распределение)...\n";
        manager.DeliverProducts(delivery);
        std::cout << "Поставка успешно обработана!\n";
    }
    catch (const std::exception& ex) { std::cout << "Ошибка: " << ex.what() << "\n"; }
}

void ManageDeliveries() {
    while (true) {
        ClearConsole();
        std::cout << "=== ОПЕРАЦИИ С ПОСТАВКАМИ ===\n\n"
            << "1. Создать новую поставку (с автораспределением)\n"
            << "2. Просмотреть все товары\n"
            << "0. Назад\n\nВыберите действие: ";
        int choice;
        if (TryParseInt(ReadLine(), choice)) {
            switch (choice) {
            case 1: CreateDelivery(); break;
            case 2: ShowAllProducts(); WaitForKey(); break;
            case 0: return;
            default: std::cout << "Неверный пункт!\n"; break;
            }
        }
        WaitForKey();
    }
}

// ==================== ВНУТРЕННИЕ ПЕРЕМЕЩЕНИЯ ====================

void OptimizeSorting() {
    ClearConsole();
    std::cout << "=== ОПТИМИЗАЦИЯ СОРТИРОВОЧНЫХ СКЛАДОВ ===\n";
    std::cout << "Оптимизировать все склады или конкретный? (все/конкретный): ";
    std::string choice = ToLower(ReadLine());

    try {
        if (choice == "конкретный") {
            std::cout << "Введите ID: "; int id;
            if (TryParseInt(ReadLine(), id)) { manager.OptimizeSortingWarehouses(id); std::cout << "Оптимизация выполнена!\n"; }
            else std::cout << "Неверный ID!\n";
        }
        else {
            manager.OptimizeSortingWarehouses();
            std::cout << "Оптимизация всех выполнена!\n";
        }
    }
    catch (const std::exception& ex) { std::cout << "Ошибка: " << ex.what() << "\n"; }
}

void MoveBetweenWarehouses() {
    ClearConsole();
    std::cout << "=== ПЕРЕМЕЩЕНИЕ ТОВАРОВ МЕЖДУ СКЛАДАМИ ===\n";
    std::cout << "ID склада-источника: "; int fId; if (!TryParseInt(ReadLine(), fId)) return;
    auto fW = manager.GetWarehouseById(fId); if (!fW) { std::cout << "Не найден!\n"; return; }

    std::cout << "ID склада-назначения: "; int tId; if (!TryParseInt(ReadLine(), tId)) return;
    auto tW = manager.GetWarehouseById(tId); if (!tW) { std::cout << "Не найден!\n"; return; }

    std::cout << "\nТовары на складе " << fId << ":\n";
    if (fW->getProducts().empty()) { std::cout << "Пусто!\n"; return; }
    for (const auto& p : fW->getProducts()) std::cout << "ID: " << p->getId() << ", Название: " << p->getName() << "\n";

    std::vector<std::shared_ptr<Product>> toMove;
    bool addingMore = true;

    while (addingMore) {
        std::cout << "\nID товара для перемещения: "; int pId; if (!TryParseInt(ReadLine(), pId)) continue;
        auto it = std::find_if(fW->getProducts().begin(), fW->getProducts().end(), [pId](auto& p) { return p->getId() == pId; });
        if (it == fW->getProducts().end()) { std::cout << "Товар не найден на источнике!\n"; continue; }

        toMove.push_back(*it);
        std::cout << "Добавлен: " << (*it)->getName() << "\n";
        std::cout << "Еще? (да/нет): "; addingMore = (ToLower(ReadLine()) == "да" || ToLower(ReadLine()) == "y");
    }

    try {
        manager.MoveProductsBetweenWarehouses(toMove, fId, tId);
        std::cout << "Успешно перемещены!\n";
    }
    catch (const std::exception& ex) { std::cout << "Ошибка: " << ex.what() << "\n"; }
}

void MoveExpired() {
    ClearConsole();
    std::cout << "=== ПЕРЕМЕЩЕНИЕ ПРОСРОЧЕННЫХ ТОВАРОВ ===\n";
    try {
        std::cout << "Проверить все склады или конкретный? (все/конкретный): ";
        std::string choice = ToLower(ReadLine());
        
        if (choice == "конкретный") {
            std::cout << "Введите ID: "; int id;
            if (TryParseInt(ReadLine(), id)) { manager.MoveExpiredProducts(id); std::cout << "Выполнено!\n"; }
        }
        else {
            manager.MoveExpiredProducts();
            std::cout << "Выполнено для всех!\n";
        }
    }
    catch (const std::exception& ex) { std::cout << "Ошибка: " << ex.what() << "\n"; }
}

void ManageInternalMovements() {
    while (true) {
        ClearConsole();
        std::cout << "=== ВНУТРЕННИЕ ПЕРЕМЕЩЕНИЯ ===\n\n"
            << "1. Оптимизировать сортировочные склады\n"
            << "2. Переместить товары между складами\n"
            << "3. Переместить просроченные товары на утилизацию\n"
            << "4. Показать все склады\n"
            << "0. Назад\n\nВыберите: ";
        int choice;
        if (TryParseInt(ReadLine(), choice)) {
            switch (choice) {
            case 1: OptimizeSorting(); break;
            case 2: MoveBetweenWarehouses(); break;
            case 3: MoveExpired(); break;
            case 4: ShowAllWarehouses(); WaitForKey(); break;
            case 0: return;
            default: std::cout << "Неверный пункт!\n"; break;
            }
        }
        WaitForKey();
    }
}

// ==================== АНАЛИТИКА ====================

void ShowWarehouseValues() {
    ClearConsole();
    std::cout << "=== СТОИМОСТЬ ТОВАРОВ НА СКЛАДАХ ===\n\n";
    for (const auto& w : manager.getWarehouses()) {
        std::cout << "Склад ID: " << w->getId() << " (" << w->getType() << ")\n"
            << "  Адрес: " << w->getAddress() << "\n  Товаров: " << w->getProducts().size() << "\n"
            << "  Общая стоимость: " << std::fixed << std::setprecision(2) << manager.CalculateWarehouseValue(w->getId()) << " руб.\n\n";
    }
}

void ShowWarehouseStatistics() {
    ClearConsole();
    std::cout << "=== СТАТИСТИКА ПО СКЛАДАМ ===\n\n";
    for (const auto& w : manager.getWarehouses()) {
        std::cout << "Склад ID: " << w->getId() << " (" << w->getType() << ")\n"
            << "  Всего товаров: " << w->getProducts().size() << "\n"
            << "  Просроченных: " << w->GetExpiredProducts().size() << "\n"
            << "  С коротким сроком (<30 дн.): " << w->GetShortTermProducts().size() << "\n"
            << "  С длительным сроком: " << w->GetLongTermProducts().size() << "\n"
            << "  Загруженность: " << std::fixed << std::setprecision(1) << (w->getOccupiedVolume() / w->getTotalVolume() * 100.0) << "%\n\n";
    }
}

void ShowAnalysis() {
    while (true) {
        ClearConsole();
        std::cout << "=== АНАЛИЗ И ОТЧЕТЫ ===\n\n"
            << "1. Анализ складской сети\n"
            << "2. Стоимость товаров на складах\n"
            << "3. Статистика по складам\n"
            << "0. Назад\n\nВыберите: ";
        int choice;
        if (TryParseInt(ReadLine(), choice)) {
            switch (choice) {
            case 1: manager.AnalyzeWarehouseNetwork(); WaitForKey(); break;
            case 2: ShowWarehouseValues(); WaitForKey(); break;
            case 3: ShowWarehouseStatistics(); WaitForKey(); break;
            case 0: return;
            default: std::cout << "Неверный пункт!\n"; break;
            }
        }
        WaitForKey();
    }
}

// ==================== ГЛАВНОЕ МЕНЮ ====================

void ShowMainMenu() {
    while (true) {
        ClearConsole();
        std::cout << "=== ГЛАВНОЕ МЕНЮ ===\n"
            << "1. Управление складами\n"
            << "2. Управление товарами\n"
            << "3. Операции с поставками\n"
            << "4. Внутренние перемещения\n"
            << "5. Анализ и отчеты\n"
            << "6. Тестовые данные (автозаполнение)\n"
            << "0. Выход\n\nВыберите пункт меню: ";

        int choice;
        if (TryParseInt(ReadLine(), choice)) {
            switch (choice) {
            case 1: ManageWarehouses(); break;
            case 2: ManageProducts(); break;
            case 3: ManageDeliveries(); break;
            case 4: ManageInternalMovements(); break;
            case 5: ShowAnalysis(); break;
            case 6: manager.CreateTestData(); WaitForKey(); break;
            case 0: 
                manager.SaveToFile("warehouse_data.txt");
                std::cout << "Данные сохранены. До свидания!\n";
                return;
            default: std::cout << "Неверный пункт меню!\n"; WaitForKey(); break;
            }
        }
        else {
            std::cout << "Введите число!\n"; WaitForKey();
        }
    }
}

int main() {
#ifdef _WIN32
    std::system("chcp 65001 > nul");
#endif
    std::cout << "=== Система складского учета ===\n\n";
    
    // Загрузка данных при старте
    try { manager.LoadFromFile("warehouse_data.txt"); } 
    catch (...) { std::cout << "[ИНФО] Файл данных не найден. Запуск в пустом режиме.\n"; }
    
    ShowMainMenu();
    return 0;
}