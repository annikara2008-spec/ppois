#pragma once

#include "SalesLine.hpp"
#include <string>

class InvoiceLine {
public:
    SalesLine salesLine;
    std::string description, taxCode;
    int lineNumber = 0;
    double netAmount = 0.0, taxAmount = 0.0;
    void calculateAmounts();
    double grossAmount() const;
    bool hasValidNumber() const;
    void applyTaxRate(double rate);
};
