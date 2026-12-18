#pragma once

#include "WarehouseException.hpp"
#include <string>

class InvalidReturnException : public WarehouseException {
public:
    explicit InvalidReturnException(const std::string& message);
};
