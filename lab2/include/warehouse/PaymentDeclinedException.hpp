#pragma once

#include "WarehouseException.hpp"
#include <string>

class PaymentDeclinedException : public WarehouseException {
public:
    explicit PaymentDeclinedException(const std::string& message);
};
