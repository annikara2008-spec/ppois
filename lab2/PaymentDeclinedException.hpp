#pragma once

#include "warehouse_common.hpp"
#include "WarehouseException.hpp"
#include "InvalidIsbnException.hpp"
#include "InvalidBarcodeException.hpp"
#include "InvalidAddressException.hpp"
#include "BookUnavailableException.hpp"
#include "CapacityExceededException.hpp"
#include "InvalidOrderStateException.hpp"
#include "InsufficientStockException.hpp"

class PaymentDeclinedException : public WarehouseException {
public:
    explicit PaymentDeclinedException(const std::string& message);
};
