#include "SalesLine.hpp"

#include "InvalidPriceException.hpp"

namespace {

constexpr double kMaximumDiscountRate = 1.0;

} // namespace

double SalesLine::subtotal() const { return quantity * unitPrice; }

double SalesLine::discountAmount() const { return subtotal() * discountRate; }

double SalesLine::totalWithTax() const {
    const double netAmount = subtotal() - discountAmount();
    return netAmount * (1 + taxRate);
}

void SalesLine::validate() const {
    const bool ratesValid = discountRate >= 0 && discountRate <= kMaximumDiscountRate && taxRate >= 0;
    if (quantity <= 0 || unitPrice < 0 || !ratesValid)
        throw InvalidPriceException("Некорректные параметры продажи");
}
