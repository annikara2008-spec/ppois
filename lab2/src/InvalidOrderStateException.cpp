#include "InvalidOrderStateException.hpp"

InvalidOrderStateException::InvalidOrderStateException(const std::string& message)
    : WarehouseException(message) {}
