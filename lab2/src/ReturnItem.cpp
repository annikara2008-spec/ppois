#include "ReturnItem.hpp"

#include "StatusCodes.hpp"
#include "InvalidReturnException.hpp"

bool ReturnItem::isResalable() const { return condition == kConditionNew || condition == kConditionGood; }

void ReturnItem::inspect(const std::string& result) {
    condition = result;
    accepted = isResalable();
}

void ReturnItem::calculateRefund(double paidAmount) {
    if (!accepted || paidAmount < 0) throw InvalidReturnException("Экземпляр не принят к возврату");
    refundAmount = paidAmount;
}

void ReturnItem::restock() {
    if (!accepted) throw InvalidReturnException("Нельзя вернуть в запас непринятый экземпляр");
    copy.status = kCopyAvailable;
}
