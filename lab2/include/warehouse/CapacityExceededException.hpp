#pragma once

#include "WarehouseException.hpp"
#include <string>

class CapacityExceededException : public WarehouseException {
public:
    explicit CapacityExceededException(const std::string& message);
};
