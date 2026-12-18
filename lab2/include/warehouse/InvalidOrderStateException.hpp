#pragma once

#include "WarehouseException.hpp"
#include <string>

class InvalidOrderStateException : public WarehouseException {
public:
    explicit InvalidOrderStateException(const std::string& message);
};
