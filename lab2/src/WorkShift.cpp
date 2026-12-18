#include "WorkShift.hpp"

int WorkShift::durationHours() const { return endHour >= startHour ? endHour - startHour : 24 - startHour + endHour; }

bool WorkShift::overlaps(const WorkShift& other) const {
        if (employee.employeeNumber != other.employee.employeeNumber || date != other.date) return false;
        const int day = 24 * 60;
        const int thisStart = startHour * 60;
        const int thisEnd = (endHour <= startHour ? endHour + 24 : endHour) * 60;
        const int otherStart = other.startHour * 60;
        const int otherEnd = (other.endHour <= other.startHour ? other.endHour + 24 : other.endHour) * 60;
        for (int offset = -day; offset <= day; offset += day)
            if (thisStart < otherEnd + offset && otherStart + offset < thisEnd) return true;
        return false;
    }

void WorkShift::validate() const {
        if (!employee.canWork() || startHour < 0 || startHour > 23 || endHour < 0 || endHour > 23 ||
            startHour == endHour) throw EmployeeUnavailableException("Некорректная рабочая смена");
    }

double WorkShift::laborCost() const { return employee.hourlyRate * durationHours(); }
