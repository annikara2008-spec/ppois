#include "Payment.hpp"

#include "PaymentDeclinedException.hpp"

#include <algorithm>

bool Payment::coversInvoice() const { return amount >= invoice.amount && amount > 0; }

void Payment::authorize() {
    if (!invoice.isPayable() || !coversInvoice())
        throw PaymentDeclinedException("Оплата не прошла проверку");
    authorized = true;
}

void Payment::capture() {
    if (!authorized) throw PaymentDeclinedException("Платеж не авторизован");
    invoice.markPaid();
}

double Payment::changeDue() const { return std::max(0.0, amount - invoice.amount); }
