#include "Invoice.hpp"

#include "StatusCodes.hpp"
#include "InvalidOrderStateException.hpp"

void Invoice::calculate() { amount = order.total(); }

bool Invoice::isPayable() const { return status != kStatusPaid && amount > 0; }

void Invoice::markPaid() {
    if (!isPayable()) throw InvalidOrderStateException("Счет нельзя отметить оплаченным");
    status = kStatusPaid;
    overdue = false;
}

void Invoice::markOverdue() { if (status != kStatusPaid) overdue = true; }
