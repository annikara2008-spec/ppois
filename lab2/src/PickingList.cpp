#include "PickingList.hpp"

#include "StatusCodes.hpp"
#include "InvalidOrderStateException.hpp"

#include <algorithm>

int PickingList::remainingItems() const {
    return static_cast<int>(std::count_if(items.begin(), items.end(),
        [](const PickingItem& item) { return !item.isReady(); }));
}

void PickingList::addItem(const PickingItem& item) {
    if (status == kStatusCompleted) throw InvalidOrderStateException("Подбор уже завершен");
    items.push_back(item);
}

bool PickingList::complete() {
    if (items.empty() || remainingItems() != 0) return false;
    status = kStatusCompleted;
    return true;
}

void PickingList::escalate() { ++priority; }
