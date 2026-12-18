#include "SalesLine.hpp"

double SalesLine::subtotal() const { return quantity * unitPrice; }

double SalesLine::discountAmount() const { return subtotal() * discountRate; }

double SalesLine::totalWithTax() const { return (subtotal() - discountAmount()) * (1 + taxRate); }

void SalesLine::validate() const {
        if (quantity <= 0 || unitPrice < 0 || discountRate < 0 || discountRate > 1 || taxRate < 0)
            throw InvalidPriceException("Некорректные параметры продажи");
    }
