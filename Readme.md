# Система управления складом (Inventory Management)

Консольное приложение на C++ для автоматизации складского учёта, распределения товаров по типам складов и контроля сроков годности.

## Структура
- `include/` — заголовочные файлы
- `src/` — реализация бизнес-логики и точка входа
- `tests/` — тесты
- `CMakeLists.txt` — конфигурация системы сборки

## Сборка и запуск (Out-of-source build)
```bash
# 1. Генерация файлов сборки
cmake -S . -B build

# 2. Компиляция
cmake --build build

# 3. Запуск
cd build
.\Debug\WarehouseSystem.exe  # Windows: WarehouseSystem.exe