#pragma once

#include "WarehouseException.hpp"
#include <string>

class EmployeeUnavailableException : public WarehouseException {
public:
    explicit EmployeeUnavailableException(const std::string& message);
};
