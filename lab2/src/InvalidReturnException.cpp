#include "InvalidReturnException.hpp"

InvalidReturnException::InvalidReturnException(const std::string& message)
    : WarehouseException(message) {}
