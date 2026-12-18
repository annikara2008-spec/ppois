#include "InsufficientStockException.hpp"

InsufficientStockException::InsufficientStockException(const std::string& message)
    : WarehouseException(message) {}
