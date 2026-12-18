#pragma once

#include "WarehouseException.hpp"
#include <string>

class BookUnavailableException : public WarehouseException {
public:
    explicit BookUnavailableException(const std::string& message);
};
