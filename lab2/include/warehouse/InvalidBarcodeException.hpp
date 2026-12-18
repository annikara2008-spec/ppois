#pragma once

#include "WarehouseException.hpp"
#include <string>

class InvalidBarcodeException : public WarehouseException {
public:
    explicit InvalidBarcodeException(const std::string& message);
};
