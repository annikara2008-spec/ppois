#pragma once

#include "BookEdition.hpp"

class PurchaseLine {
public:
    BookEdition edition;
    int quantity = 0, receivedQuantity = 0;
    double unitCost = 0.0;
    bool qualityApproved = false;
    double lineTotal() const;
    int remainingQuantity() const;
    void receive(int amount);
    void rejectQuality();
};
