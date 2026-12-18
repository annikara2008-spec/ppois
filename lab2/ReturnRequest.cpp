#include "ReturnRequest.hpp"

bool ReturnRequest::isWithinReturnWindow(int allowedDays) const {
        return daysSincePurchase >= 0 && daysSincePurchase <= allowedDays;
    }

void ReturnRequest::approve(int allowedDays) {
        if (!receiptProvided || !isWithinReturnWindow(allowedDays))
            throw InvalidReturnException("Возврат не соответствует правилам");
        status = "approved";
    }

void ReturnRequest::reject(const std::string& explanation) { status = "rejected: " + explanation; }

bool ReturnRequest::isOpen() const { return status == "new" || status == "under_review"; }
