#include "PurchaseOrder.hpp"

double PurchaseOrder::totalCost() const {
        double sum = 0;
        for (const auto& line : lines) sum += line.lineTotal();
        return sum;
    }

void PurchaseOrder::addLine(const PurchaseLine& line) {
        if (status != "draft") throw InvalidOrderStateException("Изменять можно только черновик заказа");
        if (line.quantity <= 0 || line.unitCost < 0) throw InvalidPriceException("Некорректная строка закупки");
        lines.push_back(line);
    }

void PurchaseOrder::submit() {
        supplier.validateForPurchase();
        if (lines.empty()) throw InvalidOrderStateException("Нельзя отправить пустой заказ");
        status = "submitted";
    }

bool PurchaseOrder::isFullyReceived() const {
        return !lines.empty() && std::all_of(lines.begin(), lines.end(),
            [](const PurchaseLine& line) { return line.remainingQuantity() == 0; });
    }
