#pragma once

#include "Employee.hpp"
#include <string>

class AuditRecord {
public:
    Employee actor;
    std::string action, target, timestamp, details;
    bool critical = false;
    bool isComplete() const;
    std::string summary() const;
    void markCritical();
    bool belongsTo(const std::string& employeeId) const;
};
