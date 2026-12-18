#include "WorkShift.hpp"

#include "EmployeeUnavailableException.hpp"

namespace {

constexpr int kHoursPerDay = 24;
constexpr int kLastHourOfDay = kHoursPerDay - 1;

bool isValidHour(int hour) { return hour >= 0 && hour <= kLastHourOfDay; }

// Конец смены на 48-часовой шкале: ночная смена заканчивается на следующие сутки.
int unwrappedEnd(int startHour, int endHour) {
    return endHour < startHour ? endHour + kHoursPerDay : endHour;
}

} // namespace

int WorkShift::durationHours() const { return unwrappedEnd(startHour, endHour) - startHour; }

bool WorkShift::overlaps(const WorkShift& other) const {
    const bool sameEmployee = employee.employeeNumber == other.employee.employeeNumber;
    if (!sameEmployee || date != other.date) return false;
    const int thisEnd = unwrappedEnd(startHour, endHour);
    const int otherEnd = unwrappedEnd(other.startHour, other.endHour);
    for (int dayOffset = -kHoursPerDay; dayOffset <= kHoursPerDay; dayOffset += kHoursPerDay) {
        const int shiftedStart = other.startHour + dayOffset;
        const int shiftedEnd = otherEnd + dayOffset;
        if (startHour < shiftedEnd && shiftedStart < thisEnd) return true;
    }
    return false;
}

void WorkShift::validate() const {
    const bool hoursValid = isValidHour(startHour) && isValidHour(endHour) && startHour != endHour;
    if (!employee.canWork() || !hoursValid) throw EmployeeUnavailableException("Некорректная рабочая смена");
}

double WorkShift::laborCost() const { return employee.hourlyRate * durationHours(); }
