#include "InvalidIsbnException.hpp"

InvalidIsbnException::InvalidIsbnException(const std::string& message)
    : WarehouseException(message) {}
