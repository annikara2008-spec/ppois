#include "BookUnavailableException.hpp"

BookUnavailableException::BookUnavailableException(const std::string& message)
    : WarehouseException(message) {}
