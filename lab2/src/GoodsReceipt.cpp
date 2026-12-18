#include "GoodsReceipt.hpp"

#include "StatusCodes.hpp"
#include "InvalidOrderStateException.hpp"

int GoodsReceipt::acceptedCopies() const {
    int total = 0;
    for (const auto& line : lines) total += line.acceptedQuantity();
    return total;
}

void GoodsReceipt::addLine(const ReceiptLine& line) {
    if (status == kStatusClosed) throw InvalidOrderStateException("Приемка уже закрыта");
    lines.push_back(line);
}

void GoodsReceipt::inspect() {
    for (auto& line : lines) line.markCounted();
    inspected = true;
}

void GoodsReceipt::close() {
    if (!inspected) throw InvalidOrderStateException("Перед закрытием проведите проверку");
    status = kStatusClosed;
}
