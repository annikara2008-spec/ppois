#pragma once

#include "Inventory.hpp"
#include <string>

class WarehouseReport {
public:
    Inventory inventory;
    std::string createdAt, warehouseName;
    int totalTitles = 0, lowStockTitles = 0;
    bool finalized = false;
    void refreshCounts();
    double stockValue() const;
    void finalize();
    std::string status() const;
};
