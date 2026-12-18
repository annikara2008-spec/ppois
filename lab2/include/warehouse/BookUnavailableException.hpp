#pragma once

#include "warehouse_common.hpp"
#include "WarehouseException.hpp"
#include "InvalidIsbnException.hpp"
#include "InvalidBarcodeException.hpp"
#include "InvalidAddressException.hpp"

class BookUnavailableException : public WarehouseException {
public:
    explicit BookUnavailableException(const std::string& message);
};
