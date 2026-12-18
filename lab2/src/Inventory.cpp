#include "Inventory.hpp"

int Inventory::availableCopies() const {
        return static_cast<int>(std::count_if(copies.begin(), copies.end(),
            [](const BookCopy& copy) { return copy.isAvailable(); }));
    }

void Inventory::addCopy(const BookCopy& copy) {
        if (copy.status == "sold") throw BookUnavailableException("Проданный экземпляр нельзя добавить в остатки");
        copies.push_back(copy);
    }

bool Inventory::isBelowThreshold() const { return availableCopies() < lowStockThreshold; }

void Inventory::startCount() {
        if (countInProgress) throw WarehouseException("Инвентаризация уже начата");
        countInProgress = true;
    }

void Inventory::finishCount(const std::string& date) {
        if (!countInProgress || date.empty()) throw WarehouseException("Нельзя завершить инвентаризацию");
        lastCountedAt = date;
        countInProgress = false;
    }
