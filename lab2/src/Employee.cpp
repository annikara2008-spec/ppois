#include "Employee.hpp"

#include "EmployeeUnavailableException.hpp"

bool Employee::canWork() const { return active && !name.empty() && hourlyRate > 0; }

double Employee::payForHours(double hours) const {
    if (!canWork() || hours < 0)
        throw EmployeeUnavailableException("Сотрудник или часы указаны неверно");
    return hourlyRate * hours;
}

void Employee::recordTask() { if (canWork()) ++completedTasks; }

void Employee::deactivate() { active = false; }
