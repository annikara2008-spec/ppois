#pragma once

#include "WarehouseException.hpp"
#include <string>

class InvalidPriceException : public WarehouseException {
public:
    explicit InvalidPriceException(const std::string& message);
};
