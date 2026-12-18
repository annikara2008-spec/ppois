#pragma once

#include "BookCopy.hpp"
#include <string>
#include <vector>

class Inventory {
public:
    std::vector<BookCopy> copies;
    int lowStockThreshold = 0;
    std::string warehouseName, lastCountedAt;
    bool countInProgress = false;
    int availableCopies() const;
    void addCopy(const BookCopy& copy);
    bool isBelowThreshold() const;
    void startCount();
    void finishCount(const std::string& date);
};
