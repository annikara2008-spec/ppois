#include "StockMovement.hpp"

bool StockMovement::isBalanced() const { return quantity > 0 && source != destination; }

void StockMovement::transfer(const std::string& newLocation) {
        if (!isBalanced() || newLocation.empty()) throw WarehouseException("Некорректное перемещение запаса");
        source = copy.location;
        destination = newLocation;
        copy.location = newLocation;
        movementType = "transfer";
    }

void StockMovement::markAsReceipt() { movementType = "receipt"; }

void StockMovement::markAsSale() { movementType = "sale"; }
