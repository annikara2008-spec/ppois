#pragma once

#include "WarehouseException.hpp"
#include <string>

class SupplierInactiveException : public WarehouseException {
public:
    explicit SupplierInactiveException(const std::string& message);
};
