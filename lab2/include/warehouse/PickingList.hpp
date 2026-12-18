#pragma once

#include "SalesOrder.hpp"
#include "PickingItem.hpp"
#include <string>
#include <vector>

class PickingList {
public:
    SalesOrder order;
    std::vector<PickingItem> items;
    std::string pickerName, status;
    int priority = 0;
    int remainingItems() const;
    void addItem(const PickingItem& item);
    bool complete();
    void escalate();
};
