#pragma once

#include "warehouse_common.hpp"
#include "WarehouseException.hpp"
#include "InvalidIsbnException.hpp"
#include "InvalidBarcodeException.hpp"
#include "InvalidAddressException.hpp"
#include "BookUnavailableException.hpp"

class CapacityExceededException : public WarehouseException {
public:
    explicit CapacityExceededException(const std::string& message);
};
