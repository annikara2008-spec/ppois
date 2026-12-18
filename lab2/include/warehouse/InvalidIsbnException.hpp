#pragma once

#include "warehouse_common.hpp"
#include "WarehouseException.hpp"

class InvalidIsbnException : public WarehouseException {
public:
    explicit InvalidIsbnException(const std::string& message);
};
