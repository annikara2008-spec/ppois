#pragma once

#include "BookCopy.hpp"
#include <string>

class ReturnItem {
public:
    BookCopy copy;
    std::string reason, condition;
    double refundAmount = 0.0;
    bool accepted = false;
    bool isResalable() const;
    void inspect(const std::string& result);
    void calculateRefund(double paidAmount);
    void restock();
};
