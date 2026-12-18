#include "SalesOrder.hpp"

#include "StatusCodes.hpp"
#include "InvalidOrderStateException.hpp"

double SalesOrder::total() const {
    double sum = 0;
    for (const auto& line : lines) sum += line.totalWithTax();
    return sum;
}

void SalesOrder::addLine(const SalesLine& line) {
    if (status != kStatusDraft) throw InvalidOrderStateException("Заказ уже нельзя редактировать");
    line.validate();
    lines.push_back(line);
}

void SalesOrder::confirm() {
    if (lines.empty()) throw InvalidOrderStateException("Нельзя подтвердить пустой заказ");
    status = kStatusConfirmed;
}

void SalesOrder::cancel() {
    if (status == kStatusShipped || status == kStatusCancelled)
        throw InvalidOrderStateException("Заказ нельзя отменить");
    status = kStatusCancelled;
}
