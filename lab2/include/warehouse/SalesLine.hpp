#pragma once

#include "BookCopy.hpp"

class SalesLine {
public:
    BookCopy copy;
    int quantity = 0;
    double unitPrice = 0.0, discountRate = 0.0, taxRate = 0.0;
    double subtotal() const;
    double discountAmount() const;
    double totalWithTax() const;
    void validate() const;
};
