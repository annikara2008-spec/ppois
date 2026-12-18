#include "AuditRecord.hpp"

bool AuditRecord::isComplete() const {
    return !action.empty() && !target.empty() && !timestamp.empty();
}

std::string AuditRecord::summary() const { return actor.name + ": " + action + " -> " + target; }

void AuditRecord::markCritical() { critical = true; }

bool AuditRecord::belongsTo(const std::string& employeeId) const {
    return actor.employeeNumber == employeeId;
}
