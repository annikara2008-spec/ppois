#pragma once

#include "WarehouseException.hpp"
#include <string>

class InvalidIsbnException : public WarehouseException {
public:
    explicit InvalidIsbnException(const std::string& message);
};
