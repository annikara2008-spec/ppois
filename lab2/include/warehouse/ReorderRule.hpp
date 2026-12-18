#pragma once

#include "BookEdition.hpp"

class ReorderRule {
public:
    BookEdition edition;
    int minimumQuantity = 0, targetQuantity = 0, supplierLeadDays = 0;
    bool enabled = false;
    bool shouldReorder() const;
    int quantityToOrder() const;
    int expectedBuffer() const;
    void disable();
};
