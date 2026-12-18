#include "Invoice.hpp"

void Invoice::calculate() { amount = order.total(); }

bool Invoice::isPayable() const { return status != "paid" && amount > 0; }

void Invoice::markPaid() {
        if (!isPayable()) throw InvalidOrderStateException("Счет нельзя отметить оплаченным");
        status = "paid";
        overdue = false;
    }

void Invoice::markOverdue() { if (status != "paid") overdue = true; }
