#include "InvoiceLine.hpp"

#include "InvalidPriceException.hpp"

void InvoiceLine::calculateAmounts() {
    netAmount = salesLine.subtotal() - salesLine.discountAmount();
    taxAmount = netAmount * salesLine.taxRate;
}

double InvoiceLine::grossAmount() const { return netAmount + taxAmount; }

bool InvoiceLine::hasValidNumber() const { return lineNumber > 0; }

void InvoiceLine::applyTaxRate(double rate) {
    if (rate < 0) throw InvalidPriceException("Ставка налога не может быть отрицательной");
    salesLine.taxRate = rate;
    calculateAmounts();
}
