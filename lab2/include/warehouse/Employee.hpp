#pragma once

#include <string>

class Employee {
public:
    std::string name, role, employeeNumber;
    double hourlyRate = 0.0;
    bool active = false;
    int completedTasks = 0;
    bool canWork() const;
    double payForHours(double hours) const;
    void recordTask();
    void deactivate();
};
