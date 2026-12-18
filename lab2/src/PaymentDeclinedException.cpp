#include "PaymentDeclinedException.hpp"

PaymentDeclinedException::PaymentDeclinedException(const std::string& message)
    : WarehouseException(message) {}
