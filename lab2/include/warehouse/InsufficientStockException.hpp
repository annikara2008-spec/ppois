#pragma once

#include "WarehouseException.hpp"
#include <string>

class InsufficientStockException : public WarehouseException {
public:
    explicit InsufficientStockException(const std::string& message);
};
