#pragma once

#include "warehouse_common.hpp"
#include "WarehouseException.hpp"
#include "InvalidIsbnException.hpp"
#include "InvalidBarcodeException.hpp"

class InvalidAddressException : public WarehouseException {
public:
    explicit InvalidAddressException(const std::string& message);
};
