#include "InvalidPriceException.hpp"

InvalidPriceException::InvalidPriceException(const std::string& message)
    : WarehouseException(message) {}
