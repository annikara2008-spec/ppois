#include "ReturnRequest.hpp"

#include "StatusCodes.hpp"
#include "InvalidReturnException.hpp"

bool ReturnRequest::isWithinReturnWindow(int allowedDays) const {
    return daysSincePurchase >= 0 && daysSincePurchase <= allowedDays;
}

void ReturnRequest::approve(int allowedDays) {
    if (!receiptProvided || !isWithinReturnWindow(allowedDays))
        throw InvalidReturnException("Возврат не соответствует правилам");
    status = kStatusApproved;
}

void ReturnRequest::reject(const std::string& explanation) { status = kStatusRejectedPrefix + explanation; }

bool ReturnRequest::isOpen() const { return status == kStatusNew || status == kStatusUnderReview; }
