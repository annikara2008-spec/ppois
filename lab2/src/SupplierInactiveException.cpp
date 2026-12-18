#include "SupplierInactiveException.hpp"

SupplierInactiveException::SupplierInactiveException(const std::string& message)
    : WarehouseException(message) {}
