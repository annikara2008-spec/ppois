#pragma once

#include "Employee.hpp"
#include <string>

class WorkShift {
public:
    Employee employee;
    std::string date, area, status;
    int startHour = 0, endHour = 0;
    int durationHours() const;
    bool overlaps(const WorkShift& other) const;
    void validate() const;
    double laborCost() const;
};
