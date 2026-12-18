#include "ReorderRule.hpp"

#include <algorithm>

bool ReorderRule::shouldReorder() const { return enabled && edition.stock < minimumQuantity; }

int ReorderRule::quantityToOrder() const { return std::max(0, targetQuantity - edition.stock); }

int ReorderRule::expectedBuffer() const {
    const int pendingQuantity = shouldReorder() ? quantityToOrder() : 0;
    return supplierLeadDays + pendingQuantity;
}

void ReorderRule::disable() { enabled = false; }
