cmake_minimum_required(VERSION 3.11)
project(WarehouseSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(WarehouseSystem
    src/main.cpp
    src/utils.cpp
    src/product.cpp
    src/warehouse.cpp
    src/warehousemanager.cpp
)

target_include_directories(WarehouseSystem PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

if(MSVC)
    target_compile_options(WarehouseSystem PRIVATE /W4)
else()
    target_compile_options(WarehouseSystem PRIVATE -Wall -Wextra -pedantic)
endif()

add_subdirectory(tests)