#pragma once

#include "Customer.hpp"
#include <string>

class ReturnRequest {
public:
    Customer customer;
    std::string number, reason, status;
    int daysSincePurchase = 0;
    bool receiptProvided = false;
    bool isWithinReturnWindow(int allowedDays) const;
    void approve(int allowedDays);
    void reject(const std::string& explanation);
    bool isOpen() const;
};
