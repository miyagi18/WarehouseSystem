cmake_minimum_required(VERSION 3.11)
project(WarehouseTests LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Загрузка Catch2 v3
include(FetchContent)
FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.4.0
)
FetchContent_MakeAvailable(Catch2)

# 2. Создаём тестовый исполняемый файл
# ВАЖНО: Добавляем исходники основной логики из папки ../src/
add_executable(WarehouseTests
    test_main.cpp
    test_utils.cpp
    test_product.cpp
    test_warehouse.cpp
    test_manager.cpp
    scenario_delivery.cpp
    scenario_optimization.cpp
    ../src/product.cpp
    ../src/warehouse.cpp
    ../src/warehousemanager.cpp
    ../src/utils.cpp
)

# 3. Подключаем Catch2 и заголовочные файлы проекта
target_link_libraries(WarehouseTests PRIVATE Catch2::Catch2WithMain)
target_include_directories(WarehouseTests PRIVATE ${CMAKE_SOURCE_DIR}/include)

# 4. Интеграция с CTest
include(CTest)
include(Catch)
catch_discover_tests(WarehouseTests)