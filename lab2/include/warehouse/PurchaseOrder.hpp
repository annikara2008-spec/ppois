#pragma once

#include "Supplier.hpp"
#include "PurchaseLine.hpp"
#include <string>
#include <vector>

class PurchaseOrder {
public:
    std::string number, status, orderDate;
    Supplier supplier;
    std::vector<PurchaseLine> lines;
    bool expedited = false;
    double totalCost() const;
    void addLine(const PurchaseLine& line);
    void submit();
    bool isFullyReceived() const;
};
