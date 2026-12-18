#include "PurchaseOrder.hpp"

#include "StatusCodes.hpp"
#include "InvalidOrderStateException.hpp"
#include "InvalidPriceException.hpp"

#include <algorithm>

double PurchaseOrder::totalCost() const {
    double sum = 0;
    for (const auto& line : lines) sum += line.lineTotal();
    return sum;
}

void PurchaseOrder::addLine(const PurchaseLine& line) {
    if (status != kStatusDraft)
        throw InvalidOrderStateException("Изменять можно только черновик заказа");
    if (line.quantity <= 0 || line.unitCost < 0)
        throw InvalidPriceException("Некорректная строка закупки");
    lines.push_back(line);
}

void PurchaseOrder::submit() {
    supplier.validateForPurchase();
    if (lines.empty()) throw InvalidOrderStateException("Нельзя отправить пустой заказ");
    status = kStatusSubmitted;
}

bool PurchaseOrder::isFullyReceived() const {
    return !lines.empty() && std::all_of(lines.begin(), lines.end(),
        [](const PurchaseLine& line) { return line.remainingQuantity() == 0; });
}
