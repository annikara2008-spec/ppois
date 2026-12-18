#include "InvalidBarcodeException.hpp"

InvalidBarcodeException::InvalidBarcodeException(const std::string& message)
    : WarehouseException(message) {}
