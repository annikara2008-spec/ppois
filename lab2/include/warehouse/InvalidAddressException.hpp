#pragma once

#include "WarehouseException.hpp"
#include <string>

class InvalidAddressException : public WarehouseException {
public:
    explicit InvalidAddressException(const std::string& message);
};
