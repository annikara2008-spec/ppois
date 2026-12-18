#pragma once

#include "warehouse_common.hpp"
#include "WarehouseException.hpp"
#include "InvalidIsbnException.hpp"

class InvalidBarcodeException : public WarehouseException {
public:
    explicit InvalidBarcodeException(const std::string& message);
};
