#pragma once

#include "BookCopy.hpp"
#include <string>

class StockMovement {
public:
    BookCopy copy;
    std::string movementType, source, destination, timestamp;
    int quantity = 0;
    bool isBalanced() const;
    void transfer(const std::string& newLocation);
    void markAsReceipt();
    void markAsSale();
};
