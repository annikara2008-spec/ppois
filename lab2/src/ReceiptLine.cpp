#include "ReceiptLine.hpp"

bool ReceiptLine::isAcceptable() const { return quantity > 0 && !damaged; }

void ReceiptLine::markCounted() { counted = true; }

void ReceiptLine::markDamaged(const std::string& reason) { damaged = true; note = reason; }

int ReceiptLine::acceptedQuantity() const { return isAcceptable() && counted ? quantity : 0; }
