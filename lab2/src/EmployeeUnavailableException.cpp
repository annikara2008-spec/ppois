#include "EmployeeUnavailableException.hpp"

EmployeeUnavailableException::EmployeeUnavailableException(const std::string& message)
    : WarehouseException(message) {}
