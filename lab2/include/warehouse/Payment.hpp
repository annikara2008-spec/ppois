#pragma once

#include "Invoice.hpp"
#include <string>

class Payment {
public:
    Invoice invoice;
    double amount = 0.0;
    std::string method, paidAt, transactionId;
    bool authorized = false;
    bool coversInvoice() const;
    void authorize();
    void capture();
    double changeDue() const;
};
