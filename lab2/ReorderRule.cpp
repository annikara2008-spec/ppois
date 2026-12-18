#include "ReorderRule.hpp"

bool ReorderRule::shouldReorder() const { return enabled && edition.stock < minimumQuantity; }

int ReorderRule::quantityToOrder() const { return std::max(0, targetQuantity - edition.stock); }

int ReorderRule::expectedBuffer() const { return supplierLeadDays + (shouldReorder() ? quantityToOrder() : 0); }

void ReorderRule::disable() { enabled = false; }
