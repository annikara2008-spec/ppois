#pragma once

#include "warehouse_common.hpp"

class WarehouseException : public std::runtime_error {
public:
    explicit WarehouseException(const std::string& message);
};
