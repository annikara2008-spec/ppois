#include "CapacityExceededException.hpp"

CapacityExceededException::CapacityExceededException(const std::string& message)
    : WarehouseException(message) {}
