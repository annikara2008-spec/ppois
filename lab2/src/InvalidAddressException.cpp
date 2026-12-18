#include "InvalidAddressException.hpp"

InvalidAddressException::InvalidAddressException(const std::string& message)
    : WarehouseException(message) {}
