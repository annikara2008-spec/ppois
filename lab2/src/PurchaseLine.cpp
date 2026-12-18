#include "PurchaseLine.hpp"

#include "InsufficientStockException.hpp"

#include <algorithm>

double PurchaseLine::lineTotal() const { return quantity * unitCost; }

int PurchaseLine::remainingQuantity() const { return std::max(0, quantity - receivedQuantity); }

void PurchaseLine::receive(int amount) {
    if (amount <= 0 || amount > remainingQuantity())
        throw InsufficientStockException("Неверное количество в приемке");
    receivedQuantity += amount;
    edition.receive(amount);
}

void PurchaseLine::rejectQuality() { qualityApproved = false; }
