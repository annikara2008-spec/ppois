#include "PickingItem.hpp"

#include "BookUnavailableException.hpp"

void PickingItem::markPicked() {
    if (damaged) throw BookUnavailableException("Поврежденный экземпляр нельзя отобрать");
    picked = true;
    ++attempts;
}

void PickingItem::reportDamage(const std::string& reason) {
    damaged = true;
    pickerNote = reason;
    picked = false;
}

bool PickingItem::isReady() const { return picked && !damaged; }

void PickingItem::reset() {
    picked = false;
    ++attempts;
}
